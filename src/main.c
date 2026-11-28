#include "astar.h"
#include "dijkstra.h"
#include "distance_matrix.h"
#include "graph.h"
#include "points.h"
#include "tsp.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

static void usage(void) {
  printf("usage : lro <commande> ...\n");
  printf("  path <graphe.csv> <source> <cible> [--astar <nodes.csv>]\n");
  printf("                                       plus court chemin\n");
  printf("  tsp <dossier_graphe> --points N [--seed S]\n");
  printf("                                       tournee NN + 2-opt\n");
  printf("  cvrp                                 (phase 6)\n");
}

/* strtol et pas atoi : atoi renvoie 0 pour "abc" et 4 pour "4x", sans erreur. */
static int parse_node(const char *text, int *out) {
  char *end;
  errno = 0;
  long value = strtol(text, &end, 10);
  if (errno != 0 || end == text || *end != '\0' || value < INT_MIN ||
      value > INT_MAX)
    return 0;
  *out = (int)value;
  return 1;
}

/* lro path <graphe.csv> <source> <cible> [--astar <nodes.csv>] */
static int cmd_path(int argc, char **argv) {
  if (argc != 5 && argc != 7) {
    usage();
    return 1;
  }

  const char *nodes_path = NULL;
  if (argc == 7) {
    if (strcmp(argv[5], "--astar") != 0) {
      usage();
      return 1;
    }
    nodes_path = argv[6];
  }

  int source;
  int target;
  if (!parse_node(argv[3], &source) || !parse_node(argv[4], &target)) {
    fprintf(stderr, "erreur : source et cible doivent etre des entiers\n");
    return 1;
  }

  Graph *graph = graph_load_csv(argv[2]);
  if (graph == NULL) {
    fprintf(stderr, "erreur : impossible de charger '%s'\n", argv[2]);
    return 1;
  }

  if (source < 0 || source >= graph->node_count || target < 0 ||
      target >= graph->node_count) {
    fprintf(stderr, "erreur : un noeud est hors bornes (attendu : 0 a %d)\n",
            graph->node_count - 1);
    graph_free(graph);
    return 1;
  }

  if (nodes_path != NULL && !graph_load_nodes_csv(graph, nodes_path)) {
    fprintf(stderr, "erreur : impossible de charger '%s'\n", nodes_path);
    graph_free(graph);
    return 1;
  }

  DijkstraResult *result = (nodes_path != NULL)
                               ? astar(graph, source, target)
                               : dijkstra_query(graph, source, target);
  if (result == NULL) {
    fprintf(stderr, "erreur : le calcul a echoue\n");
    graph_free(graph);
    return 1;
  }

  int code = 0;
  int length = 0;
  int *path = dijkstra_path(result, target, &length);
  if (path == NULL) {
    printf("pas de chemin de %d vers %d\n", source, target);
    code = 1;
  } else {
    printf("distance = %.2f\n", result->distances[target]);
    printf("settled = %d\n", result->settled_count);
    printf("chemin = ");
    for (int i = 0; i < length; i++) {
      if (i > 0)
        printf(" -> ");
      printf("%d", path[i]);
    }
    printf("\n");
  }

  free(path);
  dijkstra_result_free(result);
  graph_free(graph);
  return code;
}

/* Centre de l'extraction OSM (place Bellecour) : le dépôt est le nœud le
 * plus proche. */
#define DEPOT_LAT 45.7578
#define DEPOT_LON 4.832

static void print_tour(const DistanceMatrix *matrix, const int *tour) {
  printf("tournee =");
  for (int i = 0; i < matrix->size; i++)
    printf(" %d", matrix->nodes[tour[i]]);
  printf(" %d\n", matrix->nodes[tour[0]]);
}

/* lro tsp <dossier_graphe> --points N [--seed S] */
static int cmd_tsp(int argc, char **argv) {
  if (argc != 5 && argc != 7) {
    usage();
    return 1;
  }
  int client_count;
  int seed = 42;
  if (strcmp(argv[3], "--points") != 0 || !parse_node(argv[4], &client_count) ||
      client_count < 1) {
    fprintf(stderr, "erreur : --points attend un entier >= 1\n");
    return 1;
  }
  if (argc == 7 && (strcmp(argv[5], "--seed") != 0 ||
                    !parse_node(argv[6], &seed) || seed < 0)) {
    fprintf(stderr, "erreur : --seed attend un entier >= 0\n");
    return 1;
  }

  char edges_path[1024];
  char nodes_path[1024];
  if (snprintf(edges_path, sizeof edges_path, "%s/edges.csv", argv[2]) >=
          (int)sizeof edges_path ||
      snprintf(nodes_path, sizeof nodes_path, "%s/nodes.csv", argv[2]) >=
          (int)sizeof nodes_path) {
    fprintf(stderr, "erreur : chemin trop long\n");
    return 1;
  }

  Graph *graph = graph_load_csv(edges_path);
  if (graph == NULL || !graph_load_nodes_csv(graph, nodes_path)) {
    fprintf(stderr, "erreur : impossible de charger '%s'\n", argv[2]);
    graph_free(graph);
    return 1;
  }

  int status = 1;
  int *points = NULL;
  DistanceMatrix *matrix = NULL;
  int *tour = NULL;

  int depot = nearest_node(graph, DEPOT_LAT, DEPOT_LON);
  points = pick_points(graph->node_count, depot, client_count, (uint64_t)seed);
  if (points == NULL) {
    fprintf(stderr, "erreur : --points doit etre < %d\n", graph->node_count);
    goto done;
  }
  matrix = distance_matrix_compute(graph, points, client_count + 1);
  tour = (matrix != NULL) ? tsp_nearest_neighbor(matrix->data, matrix->size)
                          : NULL;
  if (tour == NULL) {
    fprintf(stderr, "erreur : calcul impossible (memoire)\n");
    goto done;
  }

  int n = matrix->size;
  double nn = tsp_tour_length(matrix->data, n, tour);
  printf("points = %d (depot %d + %d clients), graine = %d\n", n, depot,
         client_count, seed);
  printf("plus proche voisin = %.2f m\n", nn);
  int exchanges = tsp_two_opt(matrix->data, n, tour);
  double improved = tsp_tour_length(matrix->data, n, tour);
  printf("2-opt = %.2f m (%d echanges)\n", improved, exchanges);
  if (n <= TSP_HELD_KARP_MAX) {
    double optimum = tsp_held_karp(matrix->data, n);
    if (optimum > 0.0)
      printf("optimum (Held-Karp) = %.2f m, ecart = %.2f %%\n", optimum,
             100.0 * (improved - optimum) / optimum);
  }
  print_tour(matrix, tour);
  status = 0;

done:
  free(tour);
  distance_matrix_free(matrix);
  free(points);
  graph_free(graph);
  return status;
}

static int cmd_cvrp(void) {
  fprintf(stderr, "lro cvrp : pas encore implemente (phase 6)\n");
  return 2;
}

int main(int argc, char **argv) {
  if (argc < 2) {
    usage();
    return 1;
  }
  if (strcmp(argv[1], "path") == 0)
    return cmd_path(argc, argv);
  if (strcmp(argv[1], "tsp") == 0)
    return cmd_tsp(argc, argv);
  if (strcmp(argv[1], "cvrp") == 0)
    return cmd_cvrp();

  fprintf(stderr, "commande inconnue : %s\n", argv[1]);
  usage();
  return 1;
}