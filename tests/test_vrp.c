#include "distance_matrix.h"
#include "rng.h"
#include "vrp.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static int check_count = 0;
static int error_count = 0;

static void expect_true(const char *label, int condition) {
  check_count++;
  if (!condition) {
    error_count++;
    printf("  [FAIL] %s\n", label);
  } else {
    printf("  [ok]   %s\n", label);
  }
}

/* Matrice dont les distances sont à remplir par le test. */
static DistanceMatrix *new_matrix(int size) {
  DistanceMatrix *matrix = malloc(sizeof(DistanceMatrix));
  matrix->size = size;
  matrix->nodes = malloc(sizeof(int) * (size_t)size);
  matrix->data = calloc((size_t)size * (size_t)size, sizeof(double));
  for (int i = 0; i < size; i++)
    matrix->nodes[i] = i;
  return matrix;
}

static DistanceMatrix *matrix_from_points(const double *xs, const double *ys,
                                          int size) {
  DistanceMatrix *matrix = new_matrix(size);
  for (int i = 0; i < size; i++)
    for (int j = 0; j < size; j++)
      matrix->data[i * size + j] = hypot(xs[i] - xs[j], ys[i] - ys[j]);
  return matrix;
}

/* Solution écrite à la main : `flat` contient les clients de toutes les
 * tournées, l'une derrière l'autre, `counts` leur nombre par tournée. */
static VrpSolution *solution_from(const int *flat, const int *counts,
                                  int route_count, const int *demand) {
  VrpSolution *solution = calloc(1, sizeof(VrpSolution));
  solution->routes = calloc((size_t)route_count, sizeof(Route));
  solution->route_count = route_count;

  int offset = 0;
  for (int r = 0; r < route_count; r++) {
    Route *route = &solution->routes[r];
    route->count = counts[r];
    route->allocated = (counts[r] > 0) ? counts[r] : 1;
    route->clients = malloc(sizeof(int) * (size_t)route->allocated);
    for (int k = 0; k < counts[r]; k++) {
      route->clients[k] = flat[offset + k];
      route->load += demand[flat[offset + k]];
    }
    offset += counts[r];
  }
  return solution;
}

/* Dépôt en (0, 0), deux clients à droite, deux à gauche, sur une droite. */
static const double TOY_X[] = {0.0, 1.0, 2.0, -1.0, -2.0};
static const double TOY_Y[] = {0.0, 0.0, 0.0, 0.0, 0.0};
static const int TOY_DEMAND[] = {0, 1, 1, 1, 1};

/* --- tests --- */

/* Vérifie la taille, les bornes, le dépôt à 0 et la reproductibilité. */
static void test_demands(void) {
  printf("test_demands\n");
  int *demand = vrp_make_demands(50, 42);
  expect_true("demandes non NULL", demand != NULL);
  if (demand == NULL)
    return;

  int in_range = 1;
  for (int client = 1; client <= 50; client++)
    if (demand[client] < 1 || demand[client] > VRP_MAX_DEMAND)
      in_range = 0;
  expect_true("demand[0] == 0", demand[0] == 0);
  expect_true("demandes dans [1, 10]", in_range);

  int *again = vrp_make_demands(50, 42);
  int same = (again != NULL);
  for (int client = 0; same && client <= 50; client++)
    if (again[client] != demand[client])
      same = 0;
  expect_true("meme graine -> memes demandes", same);

  int *other = vrp_make_demands(50, 43);
  int different = 0;
  for (int client = 1; other != NULL && client <= 50; client++)
    if (other[client] != demand[client])
      different = 1;
  expect_true("graine differente -> autres demandes", different);

  expect_true("N = 0 -> NULL", vrp_make_demands(0, 42) == NULL);
  free(other);
  free(again);
  free(demand);
}

/* Vérifie la distance totale sur deux solutions dont on connaît la longueur. */
static void test_total_distance(void) {
  printf("test_total_distance\n");
  DistanceMatrix *matrix = matrix_from_points(TOY_X, TOY_Y, 5);

  /* 0 -> 4 -> 1 -> 3 -> 2 -> 0 : 2 + 3 + 2 + 3 + 2 */
  int one_route[] = {4, 1, 3, 2};
  int one_count[] = {4};
  VrpSolution *single = solution_from(one_route, one_count, 1, TOY_DEMAND);
  expect_true("une tournee : 12",
              fabs(vrp_total_distance(matrix, single) - 12.0) < 1e-9);

  /* (0 -> 1 -> 2 -> 0) + (0 -> 3 -> 4 -> 0) : 4 + 4 */
  int two_routes[] = {1, 2, 3, 4};
  int two_counts[] = {2, 2};
  VrpSolution *pair = solution_from(two_routes, two_counts, 2, TOY_DEMAND);
  expect_true("deux tournees : 8",
              fabs(vrp_total_distance(matrix, pair) - 8.0) < 1e-9);

  expect_true("matrice NULL -> NAN", isnan(vrp_total_distance(NULL, pair)));
  expect_true("solution NULL -> NAN",
              isnan(vrp_total_distance(matrix, NULL)));

  vrp_solution_free(pair);
  vrp_solution_free(single);
  distance_matrix_free(matrix);
}

/* Vérifie que vrp_check accepte une bonne solution et refuse chaque défaut. */
static void test_check(void) {
  printf("test_check\n");
  DistanceMatrix *matrix = matrix_from_points(TOY_X, TOY_Y, 5);

  int good[] = {1, 2, 3, 4};
  int good_counts[] = {2, 2};
  VrpSolution *solution = solution_from(good, good_counts, 2, TOY_DEMAND);
  expect_true("solution valide", vrp_check(matrix, TOY_DEMAND, 2, solution));
  expect_true("capacite depassee -> 0",
              !vrp_check(matrix, TOY_DEMAND, 1, solution));
  solution->routes[0].load = 5;
  expect_true("charge fausse -> 0", !vrp_check(matrix, TOY_DEMAND, 2, solution));
  vrp_solution_free(solution);

  int duplicate[] = {1, 2, 2, 3, 4};
  int duplicate_counts[] = {2, 3};
  solution = solution_from(duplicate, duplicate_counts, 2, TOY_DEMAND);
  expect_true("client servi deux fois -> 0",
              !vrp_check(matrix, TOY_DEMAND, 10, solution));
  vrp_solution_free(solution);

  int missing[] = {1, 2, 3};
  int missing_counts[] = {3};
  solution = solution_from(missing, missing_counts, 1, TOY_DEMAND);
  expect_true("client oublie -> 0",
              !vrp_check(matrix, TOY_DEMAND, 10, solution));
  vrp_solution_free(solution);

  int with_empty[] = {1, 2, 3, 4};
  int empty_counts[] = {4, 0};
  solution = solution_from(with_empty, empty_counts, 2, TOY_DEMAND);
  expect_true("tournee vide -> 0",
              !vrp_check(matrix, TOY_DEMAND, 10, solution));
  vrp_solution_free(solution);

  expect_true("solution NULL -> 0",
              !vrp_check(matrix, TOY_DEMAND, 10, NULL));
  vrp_solution_free(NULL);
  distance_matrix_free(matrix);
}

int main(void) {
  test_demands();
  test_total_distance();
  test_check();

  printf("=> %d checks, %d erreurs\n", check_count, error_count);
  return error_count == 0 ? 0 : 1;
}