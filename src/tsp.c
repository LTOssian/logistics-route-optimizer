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

static void reverse_segment(int *tour, int from, int to) {
  while (from < to) {
    int tmp = tour[from];
    tour[from] = tour[to];
    tour[to] = tmp;
    from++;
    to--;
  }
}

int tsp_two_opt(const double *d, int n, int *tour) {
  if (d == NULL || tour == NULL || n < 1)
    return -1;
  if (n < 4)
    return 0;

  double length = tsp_tour_length(d, n, tour);
  int exchanges = 0;
  int improved = 1;

  while (improved) {
    improved = 0;
    for (int i = 0; i < n - 2; i++) {
      int last = (i == 0) ? n - 2 : n - 1;
      for (int j = i + 2; j <= last; j++) {
        int a = tour[i];
        int b = tour[i + 1];
        int c = tour[j];
        int e = tour[(j + 1) % n];
        double gain = d[a * n + b] + d[c * n + e] - d[a * n + c] - d[b * n + e];
        if (gain > TSP_EPSILON * length) {
          reverse_segment(tour, i + 1, j);
          length -= gain;
          exchanges++;
          improved = 1;
        }
      }
    }
  }
  return exchanges;
}