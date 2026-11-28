#include "rng.h"
#include "tsp.h"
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

/* Carré de côté 10 : 0=(0,0) 1=(10,10) 2=(10,0) 3=(0,10).
 * Côtés à 10, diagonales arrondies à 14. */
static const double SQUARE[16] = {
     0, 14, 10, 10,
    14,  0, 10, 10,
    10, 10,  0, 14,
    10, 10, 14,  0};

/* La tournée qui se croise vaut 48, 2-opt la ramène à 40 = l'optimum. */
static void test_square(void) {
  printf("test_square\n");
  int crossed[] = {0, 1, 2, 3};
  expect_true("tournee croisee = 48",
              tsp_tour_length(SQUARE, 4, crossed) == 48.0);
  int exchanges = tsp_two_opt(SQUARE, 4, crossed);
  expect_true("2-opt fait au moins un echange", exchanges >= 1);
  expect_true("apres 2-opt : 40", tsp_tour_length(SQUARE, 4, crossed) == 40.0);
  expect_true("tournee toujours valide", tsp_tour_is_valid(4, crossed));
  expect_true("Held-Karp = 40", tsp_held_karp(SQUARE, 4) == 40.0);
}

/* Matrice symétrique de points tirés au hasard dans un carré de 1 km. */
static double *random_matrix(int n, Rng *rng) {
  double *x = malloc(sizeof(double) * (size_t)n);
  double *y = malloc(sizeof(double) * (size_t)n);
  double *d = malloc(sizeof(double) * (size_t)n * (size_t)n);
  if (x == NULL || y == NULL || d == NULL) {
    free(x);
    free(y);
    free(d);
    return NULL;
  }
  for (int i = 0; i < n; i++) {
    x[i] = 1000.0 * rng_double(rng);
    y[i] = 1000.0 * rng_double(rng);
  }
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
      d[i * n + j] = hypot(x[i] - x[j], y[i] - y[j]);
  free(x);
  free(y);
  return d;
}

/* Les quatre propriétés de l'issue, sur 50 matrices aléatoires de 2 à 12
 * points (graine fixe : un échec est reproductible). */
static void test_random(void) {
  printf("test_random\n");
  Rng rng;
  rng_seed(&rng, 42);
  int valid = 1, length_ok = 1, above_optimum = 1, two_opt_better = 1;

  for (int run = 0; run < 50; run++) {
    int n = 2 + run % 11;
    double *d = random_matrix(n, &rng);
    int *tour = tsp_nearest_neighbor(d, n);
    if (d == NULL || tour == NULL) {
      valid = 0;
      free(d);
      free(tour);
      continue;
    }

    double nn = tsp_tour_length(d, n, tour);
    tsp_two_opt(d, n, tour);
    double improved = tsp_tour_length(d, n, tour);
    double optimum = tsp_held_karp(d, n);

    if (!tsp_tour_is_valid(n, tour))
      valid = 0;
    // la longueur suivie par 2-opt doit égaler la longueur recalculée
    double recomputed = 0.0;
    for (int i = 0; i < n; i++)
      recomputed += d[tour[i] * n + tour[(i + 1) % n]];
    if (fabs(recomputed - improved) > 1e-9 * fmax(1.0, improved))
      length_ok = 0;
    if (improved < optimum - 1e-9 * fmax(1.0, optimum))
      above_optimum = 0;
    if (improved > nn + 1e-9 * fmax(1.0, nn))
      two_opt_better = 0;

    free(tour);
    free(d);
  }

  expect_true("chaque point visite exactement une fois", valid);
  expect_true("longueur recalculee = longueur annoncee", length_ok);
  expect_true("NN + 2-opt >= Held-Karp", above_optimum);
  expect_true("2-opt <= NN", two_opt_better);
}

int main(void) {
  test_square();
  test_random();

  printf("=> %d checks, %d erreurs\n", check_count, error_count);
  return error_count == 0 ? 0 : 1;
}