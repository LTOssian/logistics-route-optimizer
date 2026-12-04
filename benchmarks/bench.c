/* Benchmarks B1 à B4 (protocole : presentation/annexe_benchmarks.md).
 *
 * Chaque temps est la médiane de REPEATS mesures, avec CLOCK_MONOTONIC.
 * Tous les tirages passent par src/rng avec la graine SEED, donc relancer
 * le programme donne les mêmes distances et les mêmes longueurs.
 * Les résultats sont écrits en CSV dans benchmarks/results/ ; les noms de
 * colonnes restent en ASCII (ce sont des identifiants, lus par plot.py). */
#define _POSIX_C_SOURCE 199309L

#include "astar.h"
#include "cvrplib.h"
#include "dijkstra.h"
#include "distance_matrix.h"
#include "graph.h"
#include "points.h"
#include "rng.h"
#include "tsp.h"
#include "tsplib.h"
#include "vrp.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define REPEATS 5
#define SEED 42
#define PAIRS 100
#define BERLIN52_OPTIMUM 7542.0 /* voir data/tsplib/README.md */
#define A_N32_K5_OPTIMUM 784.0  /* voir data/cvrplib/README.md */
#define RESULTS "benchmarks/results/"
/* Un appel de TSP ou de CVRP dure parfois moins d'une microseconde, alors que
 * l'horloge avance par pas d'environ 40 ns sous Docker sur Mac : chaque
 * répétition enchaîne les appels pendant au moins MIN_MS, puis divise. */
#define MIN_MS 1.0

static const int RADII[] = {500, 1000, 2000, 4000};
#define RADIUS_COUNT 4
#define COUNT(array) ((int)(sizeof(array) / sizeof((array)[0])))

static double now_ms(void) {
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
}

static int compare_double(const void *a, const void *b) {
  double x = *(const double *)a;
  double y = *(const double *)b;
  return (x > y) - (x < y);
}

static double median(double *values, int count) {
  qsort(values, (size_t)count, sizeof(double), compare_double);
  return values[count / 2];
}

/* Même distance à 1e-9 près ; deux infinis sont égaux (cible inatteignable).
 * Sans ce cas, inf - inf donnerait NaN et la comparaison passerait. */
static int same_distance(double a, double b) {
  if (isinf(a) || isinf(b))
    return isinf(a) && isinf(b);
  return fabs(a - b) <= 1e-9 * fmax(1.0, fabs(a));
}

static void fail(const char *message) {
  fprintf(stderr, "erreur : %s\n", message);
  exit(1);
}

static FILE *open_csv(const char *name, const char *header) {
  char path[256];
  snprintf(path, sizeof path, RESULTS "%s", name);
  FILE *file = fopen(path, "w");
  if (file == NULL)
    fail("impossible d'écrire dans benchmarks/results/");
  fprintf(file, "%s\n", header);
  return file;
}

static Graph *load_lyon(int radius) {
  char edges[128];
  char nodes[128];
  snprintf(edges, sizeof edges, "data/osm/lyon_%d/edges.csv", radius);
  snprintf(nodes, sizeof nodes, "data/osm/lyon_%d/nodes.csv", radius);
  Graph *graph = graph_load_csv(edges);
  if (graph == NULL || !graph_load_nodes_csv(graph, nodes))
    fail("impossible de charger les données de Lyon");
  return graph;
}

/* Matrice dépôt + n clients sur lyon_<radius>, mêmes points que lro tsp/cvrp. */
static DistanceMatrix *lyon_matrix(const Graph *graph, int clients,
                                   uint64_t seed) {
  int depot = nearest_node(graph, DEPOT_LAT, DEPOT_LON);
  int *points = pick_points(graph->node_count, depot, clients, seed);
  DistanceMatrix *matrix =
      (points != NULL) ? distance_matrix_compute(graph, points, clients + 1)
                       : NULL;
  free(points);
  if (matrix == NULL)
    fail("calcul de la matrice impossible");
  return matrix;
}

/* B1 : plus court chemin */

enum { ALGO_NAIVE, ALGO_HEAP, ALGO_QUERY, ALGO_ASTAR, ALGO_COUNT };
static const char *ALGO_NAMES[] = {"dijkstra_v1", "dijkstra_tas",
                                   "dijkstra_query", "astar"};

static DijkstraResult *run_algo(int algo, const Graph *graph, int s, int t) {
  switch (algo) {
  case ALGO_NAIVE:
    return dijkstra_naive(graph, s);
  case ALGO_HEAP:
    return dijkstra(graph, s);
  case ALGO_QUERY:
    return dijkstra_query(graph, s, t);
  default:
    return astar(graph, s, t);
  }
}

static void bench_shortest_path(void) {
  FILE *csv = open_csv("b1_plus_court_chemin.csv",
                       "R,noeuds,aretes,algo,temps_ms_par_requete,"
                       "settled_moyen");
  for (int g = 0; g < RADIUS_COUNT; g++) {
    Graph *graph = load_lyon(RADII[g]);
    int sources[PAIRS];
    int targets[PAIRS];
    Rng rng;
    rng_seed(&rng, SEED);
    for (int p = 0; p < PAIRS; p++) {
      sources[p] = rng_int(&rng, graph->node_count);
      targets[p] = rng_int(&rng, graph->node_count);
    }

    /* référence : les quatre versions doivent trouver la même distance */
    double reference[PAIRS];
    for (int algo = 0; algo < ALGO_COUNT; algo++) {
      double times[REPEATS];
      long settled = 0;
      for (int r = 0; r < REPEATS; r++) {
        double start = now_ms();
        for (int p = 0; p < PAIRS; p++) {
          DijkstraResult *result =
              run_algo(algo, graph, sources[p], targets[p]);
          if (result == NULL)
            fail("plus court chemin impossible");
          double d = result->distances[targets[p]];
          if (algo == 0 && r == 0)
            reference[p] = d;
          else if (!same_distance(d, reference[p]))
            fail("deux algorithmes donnent des distances différentes");
          if (r == 0)
            settled += result->settled_count;
          dijkstra_result_free(result);
        }
        times[r] = now_ms() - start;
      }
      fprintf(csv, "%d,%d,%d,%s,%.6f,%.1f\n", RADII[g], graph->node_count,
              graph->edge_count, ALGO_NAMES[algo],
              median(times, REPEATS) / PAIRS, (double)settled / PAIRS);
    }
    printf("B1 R = %d m : ok\n", RADII[g]);
    graph_free(graph);
  }
  fclose(csv);
}

/* B2 : matrice de distances */

static void bench_matrix(void) {
  static const int SIZES[] = {10, 20, 50, 100, 200, 400};
  FILE *csv = open_csv("b2_matrice.csv", "R,clients,temps_ms");
  Graph *graph = load_lyon(4000);
  int depot = nearest_node(graph, DEPOT_LAT, DEPOT_LON);
  /* échauffement : la première matrice après le chargement est plus lente */
  distance_matrix_free(lyon_matrix(graph, SIZES[0], SEED));
  for (int k = 0; k < COUNT(SIZES); k++) {
    int *points = pick_points(graph->node_count, depot, SIZES[k], SEED);
    if (points == NULL)
      fail("tirage des points impossible");
    double times[REPEATS];
    for (int r = 0; r < REPEATS; r++) {
      double start = now_ms();
      DistanceMatrix *matrix =
          distance_matrix_compute(graph, points, SIZES[k] + 1);
      times[r] = now_ms() - start;
      if (matrix == NULL)
        fail("calcul de la matrice impossible");
      distance_matrix_free(matrix);
    }
    fprintf(csv, "4000,%d,%.3f\n", SIZES[k], median(times, REPEATS));
    free(points);
  }
  printf("B2 : ok\n");
  graph_free(graph);
  fclose(csv);
}

/* B3 : TSP */

/* Mesure NN puis 2-opt sur une matrice, et écrit une ligne par méthode.
 * Temps en microsecondes. optimum <= 0 : pas de référence, pas d'écart. */
static void tsp_rows(FILE *csv, const char *instance, const double *d, int n,
                     double optimum) {
  int *tour = tsp_nearest_neighbor(d, n); /* sert aussi d'échauffement */
  int *work = malloc(sizeof(int) * (size_t)n);
  if (tour == NULL || work == NULL)
    fail("plus proche voisin impossible");

  double nn_times[REPEATS];
  double opt_times[REPEATS];
  for (int r = 0; r < REPEATS; r++) {
    int calls = 0;
    double start = now_ms();
    do {
      free(tsp_nearest_neighbor(d, n));
      calls++;
    } while (now_ms() - start < MIN_MS);
    nn_times[r] = (now_ms() - start) / calls;

    /* 2-opt modifie la tournée : chaque appel repart de la tournée NN, et
     * la copie n'est pas chronométrée */
    double spent = 0.0;
    calls = 0;
    do {
      memcpy(work, tour, sizeof(int) * (size_t)n);
      double t0 = now_ms();
      tsp_two_opt(d, n, work);
      spent += now_ms() - t0;
      calls++;
    } while (spent < MIN_MS);
    opt_times[r] = spent / calls;
  }
  double nn_length = tsp_tour_length(d, n, tour);
  double opt_length = tsp_tour_length(d, n, work);
  if (!tsp_tour_is_valid(n, work))
    fail("tournée 2-opt invalide");

  double nn_us = 1000.0 * median(nn_times, REPEATS);
  double opt_us = 1000.0 * median(opt_times, REPEATS);
  const char *names[2] = {"nn", "nn_2opt"};
  double lengths[2] = {nn_length, opt_length};
  double times[2] = {nn_us, nn_us + opt_us}; /* 2-opt part de la tournée NN */
  for (int m = 0; m < 2; m++) {
    fprintf(csv, "%s,%d,%s,%.2f,", instance, n - 1, names[m], lengths[m]);
    if (optimum > 0.0)
      fprintf(csv, "%.2f", 100.0 * (lengths[m] - optimum) / optimum);
    fprintf(csv, ",%.3f\n", times[m]);
  }
  free(work);
  free(tour);
}

static void bench_tsp(void) {
  FILE *csv = open_csv("b3_tsp.csv",
                       "instance,clients,methode,longueur,ecart_pct,temps_us");

  DistanceMatrix *berlin = tsplib_load_euc2d("data/tsplib/berlin52.tsp");
  if (berlin == NULL)
    fail("berlin52 introuvable");
  /* berlin52 n'a pas de dépôt : le point 0 joue ce rôle */
  tsp_rows(csv, "berlin52", berlin->data, berlin->size, BERLIN52_OPTIMUM);
  distance_matrix_free(berlin);

  /* petites instances de Lyon : référence exacte par Held-Karp */
  Graph *graph = load_lyon(2000);
  for (int seed = SEED; seed < SEED + 10; seed++) {
    DistanceMatrix *m = lyon_matrix(graph, TSP_HELD_KARP_MAX - 1, seed);
    double times[REPEATS];
    double optimum = 0.0;
    for (int r = 0; r < REPEATS; r++) {
      double start = now_ms();
      optimum = tsp_held_karp(m->data, m->size);
      times[r] = now_ms() - start;
    }
    char name[32];
    snprintf(name, sizeof name, "lyon_2000_graine_%d", seed);
    tsp_rows(csv, name, m->data, m->size, optimum);
    fprintf(csv, "%s,%d,held_karp,%.2f,0.00,%.3f\n", name, m->size - 1,
            optimum, 1000.0 * median(times, REPEATS));
    distance_matrix_free(m);
  }
  graph_free(graph);

  /* grandes instances : pas d'optimum connu, on compare NN et 2-opt */
  graph = load_lyon(4000);
  static const int SIZES[] = {20, 50, 100, 200};
  for (int k = 0; k < COUNT(SIZES); k++) {
    DistanceMatrix *m = lyon_matrix(graph, SIZES[k], SEED);
    tsp_rows(csv, "lyon_4000", m->data, m->size, 0.0);
    distance_matrix_free(m);
  }
  graph_free(graph);
  printf("B3 : ok\n");
  fclose(csv);
}

/* B4 : CVRP */

/* Mesure C&W puis Or-opt, temps en microsecondes. */
static void cvrp_rows(FILE *csv, const char *instance,
                      const DistanceMatrix *matrix, const int *demand,
                      int capacity, double optimum) {
  VrpSolution *solution = vrp_clarke_wright(matrix, demand, capacity);
  if (solution == NULL) /* sert aussi d'échauffement */
    fail("Clarke & Wright impossible");
  double cw_distance = vrp_total_distance(matrix, solution);
  int cw_vehicles = solution->route_count;

  double cw_times[REPEATS];
  double or_times[REPEATS];
  for (int r = 0; r < REPEATS; r++) {
    int calls = 0;
    double start = now_ms();
    do {
      vrp_solution_free(vrp_clarke_wright(matrix, demand, capacity));
      calls++;
    } while (now_ms() - start < MIN_MS);
    cw_times[r] = (now_ms() - start) / calls;

    /* Or-opt modifie la solution : chaque appel repart d'une solution C&W
     * neuve, construite hors chronométrage */
    double spent = 0.0;
    calls = 0;
    do {
      vrp_solution_free(solution);
      solution = vrp_clarke_wright(matrix, demand, capacity);
      if (solution == NULL)
        fail("Clarke & Wright impossible");
      double t0 = now_ms();
      if (!vrp_or_opt(matrix, demand, capacity, solution))
        fail("Or-opt impossible");
      spent += now_ms() - t0;
      calls++;
    } while (spent < MIN_MS);
    or_times[r] = spent / calls;
  }
  if (!vrp_check(matrix, demand, capacity, solution))
    fail("solution CVRP invalide");

  double cw_us = 1000.0 * median(cw_times, REPEATS);
  double or_us = 1000.0 * median(or_times, REPEATS);
  const char *names[2] = {"clarke_wright", "cw_oropt"};
  double distances[2] = {cw_distance, vrp_total_distance(matrix, solution)};
  int vehicles[2] = {cw_vehicles, solution->route_count};
  double times[2] = {cw_us, cw_us + or_us};
  for (int m = 0; m < 2; m++) {
    fprintf(csv, "%s,%d,%d,%s,%.2f,%d,", instance, matrix->size - 1, capacity,
            names[m], distances[m], vehicles[m]);
    if (optimum > 0.0)
      fprintf(csv, "%.2f", 100.0 * (distances[m] - optimum) / optimum);
    fprintf(csv, ",%.3f\n", times[m]);
  }
  vrp_solution_free(solution);
}

static void bench_cvrp(void) {
  FILE *csv = open_csv("b4_cvrp.csv", "instance,clients,capacite,methode,"
                                      "distance,vehicules,ecart_pct,temps_us");

  CvrpInstance *instance = cvrplib_load("data/cvrplib/A-n32-k5.vrp");
  if (instance == NULL)
    fail("A-n32-k5 introuvable");
  cvrp_rows(csv, "A-n32-k5", instance->matrix, instance->demand,
            instance->capacity, A_N32_K5_OPTIMUM);
  cvrplib_free(instance);

  Graph *graph = load_lyon(4000);
  static const int SIZES[] = {20, 50, 100, 200};
  for (int k = 0; k < COUNT(SIZES); k++) {
    DistanceMatrix *m = lyon_matrix(graph, SIZES[k], SEED);
    /* graine + 1, comme lro cvrp : demandes indépendantes des points */
    int *demand = vrp_make_demands(SIZES[k], SEED + 1);
    if (demand == NULL)
      fail("mémoire");
    cvrp_rows(csv, "lyon_4000", m, demand, VRP_DEFAULT_CAPACITY, 0.0);
    free(demand);
    distance_matrix_free(m);
  }
  graph_free(graph);
  printf("B4 : ok\n");
  fclose(csv);
}

int main(void) {
  bench_shortest_path();
  bench_matrix();
  bench_tsp();
  bench_cvrp();
  printf("résultats dans " RESULTS "\n");
  return 0;
}
