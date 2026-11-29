#include "vrp.h"

#include "rng.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

static double dist(const DistanceMatrix *matrix, int i, int j) {
  return matrix->data[i * matrix->size + j];
}

int *vrp_make_demands(int client_count, uint64_t seed) {
  if (client_count < 1)
    return NULL;

  int *demand = malloc(sizeof(int) * (size_t)(client_count + 1));
  if (demand == NULL)
    return NULL;

  Rng rng;
  rng_seed(&rng, seed);

  demand[0] = 0;
  for (int client = 1; client <= client_count; client++)
    demand[client] = 1 + rng_int(&rng, VRP_MAX_DEMAND);
  return demand;
}

double vrp_total_distance(const DistanceMatrix *matrix,
                          const VrpSolution *solution) {
  if (matrix == NULL || solution == NULL)
    return NAN;

  double total = 0.0;
  for (int r = 0; r < solution->route_count; r++) {
    const Route *route = &solution->routes[r];
    int previous = 0;
    for (int k = 0; k < route->count; k++) {
      total += dist(matrix, previous, route->clients[k]);
      previous = route->clients[k];
    }
    total += dist(matrix, previous, 0);
  }
  return total;
}

/* seen sert à repérer un client servi deux fois, d'une tournée à l'autre */
static int route_is_valid(const Route *route, const int *demand, int capacity,
                          int size, int *seen) {
  if (route->count < 1 || route->clients == NULL)
    return 0;

  int load = 0;
  for (int k = 0; k < route->count; k++) {
    int client = route->clients[k];
    if (client < 1 || client >= size || seen[client])
      return 0;
    seen[client] = 1;
    load += demand[client];
  }
  return load <= capacity && load == route->load;
}

int vrp_check(const DistanceMatrix *matrix, const int *demand, int capacity,
              const VrpSolution *solution) {
  if (matrix == NULL || demand == NULL || solution == NULL)
    return 0;
  if (solution->route_count > 0 && solution->routes == NULL)
    return 0;

  int *seen = calloc((size_t)matrix->size, sizeof(int));
  if (seen == NULL)
    return 0;

  int valid = 1;
  for (int r = 0; valid && r < solution->route_count; r++)
    valid = route_is_valid(&solution->routes[r], demand, capacity,
                           matrix->size, seen);
  for (int client = 1; valid && client < matrix->size; client++)
    valid = seen[client];

  free(seen);
  return valid;
}

void vrp_solution_free(VrpSolution *solution) {
  if (solution == NULL)
    return;

  for (int r = 0; r < solution->route_count; r++)
    free(solution->routes[r].clients);
  free(solution->routes);
  free(solution);
}