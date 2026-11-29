#include "cvrplib.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { SECTION_NONE, SECTION_COORDS, SECTION_DEMANDS };

static DistanceMatrix *build_matrix(const double *x, const double *y,
                                    int size) {
  DistanceMatrix *matrix = malloc(sizeof(DistanceMatrix));
  if (matrix == NULL)
    return NULL;

  matrix->size = size;
  matrix->nodes = malloc(sizeof(int) * (size_t)size);
  matrix->data = malloc(sizeof(double) * (size_t)size * (size_t)size);
  if (matrix->nodes == NULL || matrix->data == NULL) {
    distance_matrix_free(matrix);
    return NULL;
  }

  for (int i = 0; i < size; i++) {
    matrix->nodes[i] = i;
    for (int j = 0; j < size; j++)
      matrix->data[i * size + j] = floor(hypot(x[i] - x[j], y[i] - y[j]) + 0.5);
  }
  return matrix;
}

CvrpInstance *cvrplib_load(const char *path) {
  if (path == NULL)
    return NULL;

  FILE *file = fopen(path, "r");
  if (file == NULL)
    return NULL;

  CvrpInstance *instance = NULL;
  double *x = NULL;
  double *y = NULL;
  int *demand = NULL;
  int *seen = NULL; /* bit 1 : coordonnées lues, bit 2 : demande lue */
  int dimension = 0;
  int capacity = 0;
  int euclidean = 0;
  int coords_read = 0;
  int demands_read = 0;
  int section = SECTION_NONE;
  char line[256];

  while (fgets(line, sizeof line, file) != NULL) {
    if (strncmp(line, "NODE_COORD_SECTION", 18) == 0 ||
        strncmp(line, "DEMAND_SECTION", 14) == 0) {
      section = (line[0] == 'N') ? SECTION_COORDS : SECTION_DEMANDS;
      if (dimension < 1)
        goto fail;
      if (x == NULL) {
        x = calloc((size_t)dimension, sizeof(double));
        y = calloc((size_t)dimension, sizeof(double));
        demand = calloc((size_t)dimension, sizeof(int));
        seen = calloc((size_t)dimension, sizeof(int));
        if (x == NULL || y == NULL || demand == NULL || seen == NULL)
          goto fail;
      }
      continue;
    }
    if (strncmp(line, "DEPOT_SECTION", 13) == 0 ||
        strncmp(line, "EOF", 3) == 0) {
      section = SECTION_NONE;
      continue;
    }

    if (section == SECTION_NONE) {
      const char *colon = strchr(line, ':');
      if (colon == NULL)
        continue;
      if (strncmp(line, "DIMENSION", 9) == 0) {
        /* après une section, les tableaux sont déjà alloués à l'ancienne taille */
        if (x != NULL)
          goto fail;
        sscanf(colon + 1, "%d", &dimension);
      }
      else if (strncmp(line, "CAPACITY", 8) == 0)
        sscanf(colon + 1, "%d", &capacity);
      else if (strncmp(line, "EDGE_WEIGHT_TYPE", 16) == 0) {
        char type[32];
        euclidean = (sscanf(colon + 1, " %31s", type) == 1 &&
                     strcmp(type, "EUC_2D") == 0);
      }
    } else if (section == SECTION_COORDS) {
      int id;
      double px;
      double py;
      if (sscanf(line, "%d %lf %lf", &id, &px, &py) != 3)
        continue;
      /* un id en double cacherait un nœud manquant au comptage */
      if (id < 1 || id > dimension || (seen[id - 1] & 1))
        goto fail;
      seen[id - 1] |= 1;
      x[id - 1] = px;
      y[id - 1] = py;
      coords_read++;
    } else {
      int id;
      int value;
      if (sscanf(line, "%d %d", &id, &value) != 2)
        continue;
      if (id < 1 || id > dimension || value < 0 || (seen[id - 1] & 2))
        goto fail;
      seen[id - 1] |= 2;
      demand[id - 1] = value;
      demands_read++;
    }
  }
  fclose(file);
  file = NULL;

  if (dimension < 2 || capacity < 1 || !euclidean)
    goto fail;
  if (coords_read != dimension || demands_read != dimension)
    goto fail;
  if (demand[0] != 0)
    goto fail;

  instance = malloc(sizeof(CvrpInstance));
  if (instance == NULL)
    goto fail;
  instance->matrix = build_matrix(x, y, dimension);
  if (instance->matrix == NULL) {
    free(instance);
    instance = NULL;
    goto fail;
  }
  instance->demand = demand;
  instance->capacity = capacity;
  free(x);
  free(y);
  free(seen);
  return instance;

fail:
  if (file != NULL)
    fclose(file);
  free(x);
  free(y);
  free(demand);
  free(seen);
  return NULL;
}

void cvrplib_free(CvrpInstance *instance) {
  if (instance == NULL)
    return;

  distance_matrix_free(instance->matrix);
  free(instance->demand);
  free(instance);
}
