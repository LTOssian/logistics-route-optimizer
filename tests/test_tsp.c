#include "rng.h"
#include "tsp.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "tsplib.h"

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

/* Le même carré, lu depuis un fichier TSPLIB : le lecteur doit retrouver
 * les distances arrondies (diagonale 14,14 -> 14) et l'optimum 40. */
static void test_tsplib_square(void) {
  printf("test_tsplib_square\n");
  DistanceMatrix *m = tsplib_load_euc2d("tests/fixtures/square4.tsp");
  expect_true("square4.tsp charge", m != NULL);
  if (m == NULL)
    return;
  expect_true("4 points", m->size == 4);
  expect_true("diagonale arrondie a 14", m->data[0 * 4 + 1] == 14.0);
  expect_true("cote = 10", m->data[0 * 4 + 2] == 10.0);
  expect_true("Held-Karp = 40", tsp_held_karp(m->data, 4) == 40.0);
  distance_matrix_free(m);
}

/* berlin52 (TSPLIB) : 52 points, optimum publié 7542 (page TSP-BEST de
 * TSPLIB). Trop gros pour Held-Karp : on vérifie qu'on reste au-dessus de
 * l'optimum, et on affiche l'écart. */
#define BERLIN52_OPTIMUM 7542.0

static void test_berlin52(void) {
  printf("test_berlin52\n");
  DistanceMatrix *m = tsplib_load_euc2d("data/tsplib/berlin52.tsp");
  expect_true("berlin52.tsp charge", m != NULL);
  if (m == NULL)
    return;
  expect_true("52 points", m->size == 52);
  // points 1 (565, 575) et 2 (25, 185) : racine(540² + 390²) = 666,1 -> 666
  expect_true("d(1, 2) = 666", m->data[0 * 52 + 1] == 666.0);

  int *tour = tsp_nearest_neighbor(m->data, 52);
  expect_true("NN non NULL", tour != NULL);
  if (tour != NULL) {
    double nn = tsp_tour_length(m->data, 52, tour);
    tsp_two_opt(m->data, 52, tour);
    double improved = tsp_tour_length(m->data, 52, tour);
    printf("  NN = %.0f (ecart %.2f %%), NN + 2-opt = %.0f (ecart %.2f %%)\n",
           nn, 100.0 * (nn - BERLIN52_OPTIMUM) / BERLIN52_OPTIMUM, improved,
           100.0 * (improved - BERLIN52_OPTIMUM) / BERLIN52_OPTIMUM);
    expect_true("tournee valide", tsp_tour_is_valid(52, tour));
    expect_true("NN + 2-opt >= optimum publie", improved >= BERLIN52_OPTIMUM);
    expect_true("2-opt <= NN", improved <= nn);
    free(tour);
  }
  distance_matrix_free(m);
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

/* Toutes les distances égales : les gains sont nuls, 2-opt doit s'arrêter
 * tout de suite au lieu de boucler. */
static void test_equal_distances(void) {
  printf("test_equal_distances\n");
  int n = 10;
  double d[100];
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
      d[i * n + j] = (i == j) ? 0.0 : 1.0;

  int *tour = tsp_nearest_neighbor(d, n);
  expect_true("NN non NULL", tour != NULL);
  if (tour == NULL)
    return;
  expect_true("2-opt termine sans echange", tsp_two_opt(d, n, tour) == 0);
  expect_true("longueur = 10", tsp_tour_length(d, n, tour) == 10.0);
  expect_true("Held-Karp = 10", tsp_held_karp(d, n) == 10.0);
  free(tour);
}

/* Mêmes entrées, même tournée : pas d'aléatoire caché. */
static void test_deterministic(void) {
  printf("test_deterministic\n");
  Rng rng;
  rng_seed(&rng, 7);
  double *d = random_matrix(12, &rng);
  int *a = tsp_nearest_neighbor(d, 12);
  int *b = tsp_nearest_neighbor(d, 12);
  int same = (d != NULL && a != NULL && b != NULL);
  if (same) {
    tsp_two_opt(d, 12, a);
    tsp_two_opt(d, 12, b);
    for (int i = 0; i < 12; i++)
      if (a[i] != b[i])
        same = 0;
  }
  expect_true("deux appels -> meme tournee", same);
  free(a);
  free(b);
  free(d);
}

static void test_invalid(void) {
  printf("test_invalid\n");
  double one = 0.0;
  int tour1[] = {0};
  expect_true("NN sur NULL -> NULL", tsp_nearest_neighbor(NULL, 3) == NULL);
  expect_true("NN n = 0 -> NULL", tsp_nearest_neighbor(&one, 0) == NULL);
  expect_true("1 point : longueur 0", tsp_tour_length(&one, 1, tour1) == 0.0);
  expect_true("1 point : Held-Karp 0", tsp_held_karp(&one, 1) == 0.0);
  expect_true("Held-Karp n = 16 -> -1", tsp_held_karp(&one, 16) == -1.0);
  expect_true("2-opt sur NULL -> -1", tsp_two_opt(NULL, 3, tour1) == -1);
  int bad[] = {0, 2, 2};
  expect_true("tournee avec doublon refusee", !tsp_tour_is_valid(3, bad));
  int not_depot[] = {1, 0, 2};
  expect_true("tournee hors depot refusee", !tsp_tour_is_valid(3, not_depot));
  expect_true("fichier absent -> NULL", tsplib_load_euc2d("absent.tsp") == NULL);
}

int main(void) {
  test_square();
  test_tsplib_square();
  test_berlin52();
  test_random();
  test_equal_distances();
  test_deterministic();
  test_invalid();

  printf("=> %d checks, %d erreurs\n", check_count, error_count);
  return error_count == 0 ? 0 : 1;
}
