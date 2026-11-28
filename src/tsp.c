#include "tsp.h"
#include <stdlib.h>

double tsp_tour_length(const double *d, int n, const int *tour) {
  if (d == NULL || tour == NULL || n < 1)
    return -1.0;

  double length = 0.0;
  for (int i = 0; i < n; i++) {
    int from = tour[i];
    int to = tour[(i + 1) % n];
    length += d[from * n + to];
  }
  return length;
}

int tsp_tour_is_valid(int n, const int *tour) {
  if (tour == NULL || n < 1 || tour[0] != 0)
    return 0;

  int *seen = calloc((size_t)n, sizeof(int));
  if (seen == NULL)
    return 0;

  int ok = 1;
  for (int i = 0; i < n && ok; i++) {
    if (tour[i] < 0 || tour[i] >= n || seen[tour[i]])
      ok = 0;
    else
      seen[tour[i]] = 1;
  }
  free(seen);
  return ok;
}

int *tsp_nearest_neighbor(const double *d, int n) {
  if (d == NULL || n < 1)
    return NULL;

  int *tour = malloc(sizeof(int) * (size_t)n);
  int *visited = calloc((size_t)n, sizeof(int));
  if (tour == NULL || visited == NULL) {
    free(tour);
    free(visited);
    return NULL;
  }

  tour[0] = 0;
  visited[0] = 1;
  for (int step = 1; step < n; step++) {
    int current = tour[step - 1];
    int best = -1;
    for (int candidate = 0; candidate < n; candidate++) {
      if (visited[candidate])
        continue;
      if (best == -1 || d[current * n + candidate] < d[current * n + best])
        best = candidate;
    }
    tour[step] = best;
    visited[best] = 1;
  }

  free(visited);
  return tour;
}