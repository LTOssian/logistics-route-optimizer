#include "tsplib.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

DistanceMatrix *tsplib_load_euc2d(const char *path) {
  if (path == NULL)
    return NULL;

  FILE *file = fopen(path, "r");
  if (file == NULL)
    return NULL;

  char line[256];
  int size = -1;
  int is_euc2d = 0;
  int in_coords = 0;

  while (fgets(line, sizeof line, file) != NULL) {
    if (strncmp(line, "DIMENSION", 9) == 0) {
      char *colon = strchr(line, ':');
      if (colon == NULL || sscanf(colon + 1, "%d", &size) != 1)
        break;
    } else if (strncmp(line, "EDGE_WEIGHT_TYPE", 16) == 0) {
      is_euc2d = strstr(line, "EUC_2D") != NULL;
    } else if (strncmp(line, "NODE_COORD_SECTION", 18) == 0) {
      in_coords = 1;
      break;
    }
  }

  if (!in_coords || !is_euc2d || size < 1 ||
      size > DISTANCE_MATRIX_MAX_SIZE) {
    fclose(file);
    return NULL;
  }

  DistanceMatrix *matrix = malloc(sizeof(DistanceMatrix));
  double *x = malloc(sizeof(double) * (size_t)size);
  double *y = malloc(sizeof(double) * (size_t)size);
  if (matrix != NULL) {
    matrix->size = size;
    matrix->nodes = malloc(sizeof(int) * (size_t)size);
    matrix->data = malloc(sizeof(double) * (size_t)size * (size_t)size);
  }
  if (matrix == NULL || x == NULL || y == NULL || matrix->nodes == NULL ||
      matrix->data == NULL)
    goto fail;

  for (int i = 0; i < size; i++) {
    int id;
    if (fscanf(file, "%d %lf %lf", &id, &x[i], &y[i]) != 3 || id != i + 1)
      goto fail;
    matrix->nodes[i] = i;
  }

  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      double dx = x[i] - x[j];
      double dy = y[i] - y[j];
      // nint de TSPLIB : arrondi à l'entier le plus proche
      matrix->data[i * size + j] = floor(sqrt(dx * dx + dy * dy) + 0.5);
    }
  }

  free(x);
  free(y);
  fclose(file);
  return matrix;

fail:
  free(x);
  free(y);
  fclose(file);
  distance_matrix_free(matrix);
  return NULL;
}
