#include "tsp.h"
#include <stdio.h>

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

int main(void) {
  test_square();

  printf("=> %d checks, %d erreurs\n", check_count, error_count);
  return error_count == 0 ? 0 : 1;
}