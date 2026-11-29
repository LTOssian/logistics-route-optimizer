/* clock_gettime n'est déclarée en -std=c11 qu'avec cette macro */
#define _POSIX_C_SOURCE 199309L

#include "astar.h"
#include "dijkstra.h"
#include "distance_matrix.h"
#include "graph.h"
#include "points.h"
#include "tsp.h"
#include "vrp.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Temps écoulé en millisecondes (une seule mesure : c'est un ordre de grandeur
 * pour la démo ; les mesures rigoureuses sont dans benchmarks/). */
static double now_ms(void) {
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
}

static void usage(void) {
  printf("usage : lro <commande> ...\n");
  printf("  path <graphe.csv> <source> <cible> [--astar <nodes.csv>]\n");
  printf("                                       plus court chemin\n");
  printf("  tsp <dossier_graphe> --points N [--seed S]\n");
  printf("                                       tournée NN + 2-opt\n");
  printf("  cvrp <dossier_graphe> --points N [--capacity Q] [--seed S]\n");
  printf("                                       tournées de véhicules\n");
  printf("  ... --export <fichier.csv>           (en dernier) nœuds à tracer\n");
  printf("                                       avec scripts/plot_route.py\n");
}

/* strtol et pas atoi : atoi renvoie 0 pour "abc" et 4 pour "4x", sans erreur. */
static int parse_int(const char *text, int *out) {
  char *end;
  errno = 0;
  long value = strtol(text, &end, 10);
  if (errno != 0 || end == text || *end != '\0' || value < INT_MIN ||
      value > INT_MAX)
    return 0;
  *out = (int)value;
  return 1;
}

/* --export <fichier> est toujours la dernière option : on la retire de argv
 * avant l'analyse habituelle de chaque commande. Renvoie le chemin ou NULL. */
static const char *take_export(int *argc, char **argv) {
  if (*argc >= 4 && strcmp(argv[*argc - 2], "--export") == 0) {
    *argc -= 2;
    return argv[*argc + 1];
  }
  return NULL;
}

/* Fichier lu par scripts/plot_route.py : une ligne par nœud à tracer. */
static FILE *export_open(const char *path) {
  FILE *file = fopen(path, "w");
  if (file == NULL)
    fprintf(stderr, "erreur : impossible d'écrire '%s'\n", path);
  else
    fprintf(file, "couche,ordre,noeud\n");
  return file;
}

static void export_nodes(FILE *file, const char *layer, const int *nodes,
                         int count) {
  for (int i = 0; i < count; i++)
    fprintf(file, "%s,%d,%d\n", layer, i, nodes[i]);
}

/* fclose signale aussi les erreurs d'écriture (disque plein, par exemple) */
static int export_close(FILE *file, const char *path) {
  if (ferror(file) | fclose(file)) {
    fprintf(stderr, "erreur : écriture de '%s' incomplète\n", path);
    return 0;
  }
  return 1;
}

/* lro path <graphe.csv> <source> <cible> [--astar <nodes.csv>] */
static int cmd_path(int argc, char **argv) {
  const char *export_path = take_export(&argc, argv);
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
  if (!parse_int(argv[3], &source) || !parse_int(argv[4], &target)) {
    fprintf(stderr, "erreur : source et cible doivent être des entiers\n");
    return 1;
  }

  Graph *graph = graph_load_csv(argv[2]);
  if (graph == NULL) {
    fprintf(stderr, "erreur : impossible de charger '%s'\n", argv[2]);
    return 1;
  }

  if (source < 0 || source >= graph->node_count || target < 0 ||
      target >= graph->node_count) {
    fprintf(stderr, "erreur : un nœud est hors bornes (attendu : 0 à %d)\n",
            graph->node_count - 1);
    graph_free(graph);
    return 1;
  }

  if (nodes_path != NULL && !graph_load_nodes_csv(graph, nodes_path)) {
    fprintf(stderr, "erreur : impossible de charger '%s'\n", nodes_path);
    graph_free(graph);
    return 1;
  }

  double start = now_ms();
  DijkstraResult *result = (nodes_path != NULL)
                               ? astar(graph, source, target)
                               : dijkstra_query(graph, source, target);
  double elapsed = now_ms() - start;
  if (result == NULL) {
    fprintf(stderr, "erreur : le calcul a échoué\n");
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
    printf("distance = %.2f m\n", result->distances[target]);
    printf("nœuds traités = %d\n", result->settled_count);
    printf("temps = %.3f ms\n", elapsed);
    /* un chemin en ville compte des dizaines de nœuds : au-delà de 12, on
     * montre le début et la fin, pour que la cible reste visible à l'écran */
    printf("chemin (%d nœuds) = ", length);
    for (int i = 0; i < length; i++) {
      if (length > 12 && i == 5) {
        printf(" -> ...");
        i = length - 6;
        continue;
      }
      if (i > 0)
        printf(" -> ");
      printf("%d", path[i]);
    }
    printf("\n");

    /* « traites » : les nœuds comptés par « nœuds traités », la zone
     * explorée par l'algorithme */
    FILE *file = (export_path != NULL) ? export_open(export_path) : NULL;
    if (export_path != NULL && file == NULL)
      code = 1;
    if (file != NULL) {
      for (int node = 0, k = 0; node < graph->node_count; node++)
        if (result->closed[node])
          fprintf(file, "traites,%d,%d\n", k++, node);
      export_nodes(file, "chemin", path, length);
      if (!export_close(file, export_path))
        code = 1;
    }
  }

  free(path);
  dijkstra_result_free(result);
  graph_free(graph);
  return code;
}

static void print_tour(const DistanceMatrix *matrix, const int *tour) {
  printf("tournée =");
  for (int i = 0; i < matrix->size; i++)
    printf(" %d", matrix->nodes[tour[i]]);
  printf(" %d\n", matrix->nodes[tour[0]]);
}

/* Charge <dossier>/edges.csv et <dossier>/nodes.csv. Renvoie NULL et affiche
 * l'erreur en cas d'échec. */
static Graph *load_graph_folder(const char *folder) {
  char edges_path[1024];
  char nodes_path[1024];
  if (snprintf(edges_path, sizeof edges_path, "%s/edges.csv", folder) >=
          (int)sizeof edges_path ||
      snprintf(nodes_path, sizeof nodes_path, "%s/nodes.csv", folder) >=
          (int)sizeof nodes_path) {
    fprintf(stderr, "erreur : chemin trop long\n");
    return NULL;
  }

  Graph *graph = graph_load_csv(edges_path);
  if (graph == NULL || !graph_load_nodes_csv(graph, nodes_path)) {
    fprintf(stderr, "erreur : impossible de charger '%s'\n", folder);
    graph_free(graph);
    return NULL;
  }
  return graph;
}

/* lro tsp <dossier_graphe> --points N [--seed S] */
static int cmd_tsp(int argc, char **argv) {
  const char *export_path = take_export(&argc, argv);
  if (argc != 5 && argc != 7) {
    usage();
    return 1;
  }
  int client_count;
  int seed = 42;
  if (strcmp(argv[3], "--points") != 0 || !parse_int(argv[4], &client_count) ||
      client_count < 1) {
    fprintf(stderr, "erreur : --points attend un entier >= 1\n");
    return 1;
  }
  if (argc == 7 && (strcmp(argv[5], "--seed") != 0 ||
                    !parse_int(argv[6], &seed) || seed < 0)) {
    fprintf(stderr, "erreur : --seed attend un entier >= 0\n");
    return 1;
  }

  Graph *graph = load_graph_folder(argv[2]);
  if (graph == NULL)
    return 1;

  int status = 1;
  int *points = NULL;
  DistanceMatrix *matrix = NULL;
  int *tour = NULL;
  int *nn_nodes = NULL;

  int depot = nearest_node(graph, DEPOT_LAT, DEPOT_LON);
  points = pick_points(graph->node_count, depot, client_count, (uint64_t)seed);
  if (points == NULL) {
    fprintf(stderr, "erreur : --points doit être < %d\n", graph->node_count);
    goto done;
  }
  double start = now_ms();
  matrix = distance_matrix_compute(graph, points, client_count + 1);
  double matrix_ms = now_ms() - start;
  start = now_ms();
  tour = (matrix != NULL) ? tsp_nearest_neighbor(matrix->data, matrix->size)
                          : NULL;
  double nn_ms = now_ms() - start;
  if (tour == NULL) {
    fprintf(stderr, "erreur : calcul impossible (mémoire)\n");
    goto done;
  }

  int n = matrix->size;
  double nn = tsp_tour_length(matrix->data, n, tour);
  printf("points = %d (dépôt %d + %d clients), graine = %d\n", n, depot,
         client_count, seed);
  printf("matrice = %.3f ms\n", matrix_ms);
  printf("plus proche voisin = %.2f m (%.3f ms)\n", nn, nn_ms);
  /* 2-opt modifie la tournée : on garde NN, en nœuds du graphe, pour l'export */
  nn_nodes = malloc(sizeof(int) * (size_t)n);
  if (nn_nodes == NULL)
    goto done;
  for (int i = 0; i < n; i++)
    nn_nodes[i] = matrix->nodes[tour[i]];
  start = now_ms();
  int exchanges = tsp_two_opt(matrix->data, n, tour);
  double opt_ms = now_ms() - start;
  double improved = tsp_tour_length(matrix->data, n, tour);
  printf("2-opt = %.2f m, %d échanges (%.3f ms)\n", improved, exchanges,
         opt_ms);
  if (n <= TSP_HELD_KARP_MAX) {
    start = now_ms();
    double optimum = tsp_held_karp(matrix->data, n);
    double hk_ms = now_ms() - start;
    if (optimum > 0.0)
      printf("optimum (Held-Karp) = %.2f m, écart = %.2f %% (%.3f ms)\n",
             optimum, 100.0 * (improved - optimum) / optimum, hk_ms);
  }
  print_tour(matrix, tour);
  status = 0;

  if (export_path != NULL) {
    FILE *file = export_open(export_path);
    if (file == NULL) {
      status = 1;
      goto done;
    }
    export_nodes(file, "clients", matrix->nodes, n);
    export_nodes(file, "nn", nn_nodes, n);
    for (int i = 0; i < n; i++)
      nn_nodes[i] = matrix->nodes[tour[i]]; /* réutilisé pour 2-opt */
    export_nodes(file, "2opt", nn_nodes, n);
    if (!export_close(file, export_path))
      status = 1;
  }

done:
  free(nn_nodes);
  free(tour);
  distance_matrix_free(matrix);
  free(points);
  graph_free(graph);
  return status;
}

static void print_total(const char *name, const DistanceMatrix *matrix,
                        const VrpSolution *solution, double ms) {
  printf("%s : distance = %.2f m, véhicules = %d (%.3f ms)\n", name,
         vrp_total_distance(matrix, solution), solution->route_count, ms);
}

static void print_routes(const DistanceMatrix *matrix,
                         const VrpSolution *solution) {
  for (int r = 0; r < solution->route_count; r++) {
    const Route *route = &solution->routes[r];
    printf("tournée %d (charge %d) : %d", r + 1, route->load, matrix->nodes[0]);
    for (int k = 0; k < route->count; k++)
      printf(" -> %d", matrix->nodes[route->clients[k]]);
    printf(" -> %d\n", matrix->nodes[0]);
  }
}

/* lro cvrp <dossier_graphe> --points N [--capacity Q] [--seed S]
 * Même dépôt que lro tsp : le nœud le plus proche de Bellecour. */
static int cmd_cvrp(int argc, char **argv) {
  const char *export_path = take_export(&argc, argv);
  int points = 0;
  int capacity = VRP_DEFAULT_CAPACITY;
  int seed = 42;

  if (argc < 3) {
    usage();
    return 1;
  }
  /* chaque option une seule fois : sinon la dernière gagnerait en silence */
  int seen_points = 0, seen_capacity = 0, seen_seed = 0;
  for (int i = 3; i < argc; i += 2) {
    int ok = 0;
    if (i + 1 >= argc) {
      fprintf(stderr, "erreur : valeur manquante après '%s'\n", argv[i]);
      return 1;
    }
    int *seen = NULL;
    if (strcmp(argv[i], "--points") == 0) {
      seen = &seen_points;
      ok = parse_int(argv[i + 1], &points);
    } else if (strcmp(argv[i], "--capacity") == 0) {
      seen = &seen_capacity;
      ok = parse_int(argv[i + 1], &capacity);
    } else if (strcmp(argv[i], "--seed") == 0) {
      seen = &seen_seed;
      ok = parse_int(argv[i + 1], &seed) && seed >= 0;
    }
    if (seen != NULL && (*seen)++) {
      fprintf(stderr, "erreur : option répétée : '%s'\n", argv[i]);
      return 1;
    }
    if (!ok) {
      fprintf(stderr, "erreur : option ou valeur invalide : '%s %s'\n", argv[i],
              argv[i + 1]);
      return 1;
    }
  }
  if (points < 1) {
    fprintf(stderr, "erreur : --points doit être >= 1\n");
    return 1;
  }
  /* une demande vaut au plus VRP_MAX_DEMAND : avec une capacité plus petite,
   * un client pourrait ne tenir dans aucun véhicule, selon le tirage */
  if (capacity < VRP_MAX_DEMAND) {
    fprintf(stderr, "erreur : --capacity doit être >= %d\n", VRP_MAX_DEMAND);
    return 1;
  }

  int code = 1;
  int *picked = NULL;
  int *demand = NULL;
  DistanceMatrix *matrix = NULL;
  VrpSolution *solution = NULL;
  Graph *graph = load_graph_folder(argv[2]);
  if (graph == NULL)
    return 1;

  int depot = nearest_node(graph, DEPOT_LAT, DEPOT_LON);
  if (points > graph->node_count - 1) {
    fprintf(stderr, "erreur : --points doit être entre 1 et %d\n",
            graph->node_count - 1);
    goto done;
  }

  picked = pick_points(graph->node_count, depot, points, (uint64_t)seed);
  /* graine + 1 : avec la même graine, les demandes suivraient la suite de
   * tirages des points, et dépendraient donc du numéro du nœud (sur
   * lyon_1000, chaque demande valait 1 + id % 10). */
  demand = vrp_make_demands(points, (uint64_t)seed + 1);
  if (picked == NULL || demand == NULL) {
    fprintf(stderr, "erreur : tirage des points impossible\n");
    goto done;
  }
  double start = now_ms();
  matrix = distance_matrix_compute(graph, picked, points + 1);
  double matrix_ms = now_ms() - start;
  if (matrix == NULL) {
    fprintf(stderr, "erreur : calcul de la matrice impossible\n");
    goto done;
  }
  start = now_ms();
  solution = vrp_clarke_wright(matrix, demand, capacity);
  double cw_ms = now_ms() - start;
  if (solution == NULL) {
    fprintf(stderr,
            "erreur : Clarke & Wright a échoué (point inatteignable ou mémoire)\n");
    goto done;
  }

  printf("clients = %d, capacité = %d, graine = %d, dépôt = %d\n", points,
         capacity, seed, depot);
  printf("matrice = %.3f ms\n", matrix_ms);
  print_total("clarke_wright", matrix, solution, cw_ms);
  start = now_ms();
  if (!vrp_or_opt(matrix, demand, capacity, solution)) {
    fprintf(stderr, "erreur : Or-opt a échoué\n");
    goto done;
  }
  print_total("or_opt", matrix, solution, now_ms() - start);
  print_routes(matrix, solution);
  code = 0;

  /* une couche par tournée, dépôt au début et à la fin */
  if (export_path != NULL) {
    FILE *file = export_open(export_path);
    if (file == NULL) {
      code = 1;
      goto done;
    }
    export_nodes(file, "clients", matrix->nodes, matrix->size);
    for (int r = 0; r < solution->route_count; r++) {
      const Route *route = &solution->routes[r];
      char layer[32];
      snprintf(layer, sizeof layer, "tournee_%d", r + 1);
      fprintf(file, "%s,0,%d\n", layer, matrix->nodes[0]);
      for (int k = 0; k < route->count; k++)
        fprintf(file, "%s,%d,%d\n", layer, k + 1,
                matrix->nodes[route->clients[k]]);
      fprintf(file, "%s,%d,%d\n", layer, route->count + 1, matrix->nodes[0]);
    }
    if (!export_close(file, export_path))
      code = 1;
  }

done:
  vrp_solution_free(solution);
  distance_matrix_free(matrix);
  free(demand);
  free(picked);
  graph_free(graph);
  return code;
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
    return cmd_cvrp(argc, argv);

  fprintf(stderr, "commande inconnue : %s\n", argv[1]);
  usage();
  return 1;
}
