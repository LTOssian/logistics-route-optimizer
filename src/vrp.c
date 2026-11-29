#include "vrp.h"

#include "rng.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

static double dist(const DistanceMatrix *matrix, int i, int j)
{
    return matrix->data[i * matrix->size + j];
}

int *vrp_make_demands(int client_count, uint64_t seed)
{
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
                          const VrpSolution *solution)
{
    if (matrix == NULL || solution == NULL)
        return NAN;

    double total = 0.0;
    for (int r = 0; r < solution->route_count; r++)
    {
        const Route *route = &solution->routes[r];
        int previous = 0;
        for (int k = 0; k < route->count; k++)
        {
            total += dist(matrix, previous, route->clients[k]);
            previous = route->clients[k];
        }
        total += dist(matrix, previous, 0);
    }
    return total;
}

/* seen sert à repérer un client servi deux fois, d'une tournée à l'autre */
static int route_is_valid(const Route *route, const int *demand, int capacity,
                          int size, int *seen)
{
    if (route->count < 1 || route->clients == NULL)
        return 0;

    int load = 0;
    for (int k = 0; k < route->count; k++)
    {
        int client = route->clients[k];
        if (client < 1 || client >= size || seen[client])
            return 0;
        seen[client] = 1;
        load += demand[client];
    }
    return load <= capacity && load == route->load;
}

int vrp_check(const DistanceMatrix *matrix, const int *demand, int capacity,
              const VrpSolution *solution)
{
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

void vrp_solution_free(VrpSolution *solution)
{
    if (solution == NULL)
        return;

    for (int r = 0; r < solution->route_count; r++)
        free(solution->routes[r].clients);
    free(solution->routes);
    free(solution);
}

static int matrix_is_finite(const DistanceMatrix *matrix)
{
    size_t total = (size_t)matrix->size * (size_t)matrix->size;
    for (size_t k = 0; k < total; k++)
        if (!isfinite(matrix->data[k]))
            return 0;
    return 1;
}

typedef struct Saving
{
    double value;
    int i;
    int j;
} Saving;

static double saving(const DistanceMatrix *matrix, int i, int j)
{
    return dist(matrix, 0, i) + dist(matrix, 0, j) - dist(matrix, i, j);
}

/* qsort n'est pas stable : départager par (i, j) rend le résultat reproductible */
static int compare_savings(const void *left, const void *right)
{
    const Saving *a = left;
    const Saving *b = right;
    if (a->value > b->value)
        return -1;
    if (a->value < b->value)
        return 1;
    if (a->i != b->i)
        return (a->i < b->i) ? -1 : 1;
    if (a->j != b->j)
        return (a->j < b->j) ? -1 : 1;
    return 0;
}

/* Les tournées sont des listes doubles : un client i a pour numéro de
 * tournée celui de son premier client au départ (route_of[i]). head et tail
 * valent 0 pour une tournée absorbée par une autre. */
typedef struct Chains
{
    int *next;
    int *prev;
    int *head;
    int *tail;
    int *route_of;
    int *load;
} Chains;

static int is_end(const Chains *chains, int client)
{
    int route = chains->route_of[client];
    return chains->head[route] == client || chains->tail[route] == client;
}

static void reverse_route(Chains *chains, int route)
{
    int node = chains->head[route];
    while (node != 0)
    {
        int following = chains->next[node];
        chains->next[node] = chains->prev[node];
        chains->prev[node] = following;
        node = following;
    }
    int old_head = chains->head[route];
    chains->head[route] = chains->tail[route];
    chains->tail[route] = old_head;
}

/* Colle la tournée de j derrière celle de i. Il faut que i soit la fin de sa
 * tournée et j le début de la sienne : on retourne celles qui sont à l'envers. */
static void merge_routes(Chains *chains, int i, int j)
{
    int route_i = chains->route_of[i];
    int route_j = chains->route_of[j];

    if (chains->tail[route_i] != i)
        reverse_route(chains, route_i);
    if (chains->head[route_j] != j)
        reverse_route(chains, route_j);

    chains->next[i] = j;
    chains->prev[j] = i;
    chains->tail[route_i] = chains->tail[route_j];
    chains->load[route_i] += chains->load[route_j];
    for (int node = j; node != 0; node = chains->next[node])
        chains->route_of[node] = route_i;

    chains->head[route_j] = 0;
    chains->tail[route_j] = 0;
}

VrpSolution *vrp_clarke_wright(const DistanceMatrix *matrix, const int *demand,
                               int capacity)
{
    if (matrix == NULL || demand == NULL || capacity < 1 || matrix->size < 2)
        return NULL;

    int n = matrix->size - 1;
    for (int client = 1; client <= n; client++)
        if (demand[client] < 0 || demand[client] > capacity)
            return NULL;
    if (!matrix_is_finite(matrix))
        return NULL;

    size_t slots = (size_t)n + 1;
    int *work = calloc(6 * slots, sizeof(int));
    if (work == NULL)
        return NULL;
    Chains chains = {work,
                     work + slots,
                     work + 2 * slots,
                     work + 3 * slots,
                     work + 4 * slots,
                     work + 5 * slots};
    Saving *savings = NULL;
    VrpSolution *solution = NULL;
    size_t saving_count = 0;
    int route_count = 0;
    int index = 0;

    /* une économie <= 0 ne fusionne jamais rien d'utile : on ne la stocke pas */
    for (int i = 1; i <= n; i++)
        for (int j = i + 1; j <= n; j++)
            if (saving(matrix, i, j) > 0.0)
                saving_count++;

    if (saving_count > 0)
    {
        savings = malloc(sizeof(Saving) * saving_count);
        if (savings == NULL)
            goto fail;
        size_t k = 0;
        for (int i = 1; i <= n; i++)
        {
            for (int j = i + 1; j <= n; j++)
            {
                double value = saving(matrix, i, j);
                if (value > 0.0)
                {
                    savings[k].value = value;
                    savings[k].i = i;
                    savings[k].j = j;
                    k++;
                }
            }
        }
        qsort(savings, saving_count, sizeof(Saving), compare_savings);
    }

    for (int client = 1; client <= n; client++)
    {
        chains.head[client] = client;
        chains.tail[client] = client;
        chains.route_of[client] = client;
        chains.load[client] = demand[client];
    }

    for (size_t k = 0; k < saving_count; k++)
    {
        int i = savings[k].i;
        int j = savings[k].j;
        int route_i = chains.route_of[i];
        int route_j = chains.route_of[j];
        if (route_i == route_j)
            continue;
        if (chains.load[route_i] + chains.load[route_j] > capacity)
            continue;
        if (!is_end(&chains, i) || !is_end(&chains, j))
            continue;
        merge_routes(&chains, i, j);
    }

    for (int route = 1; route <= n; route++)
        if (chains.head[route] != 0)
            route_count++;

    solution = calloc(1, sizeof(VrpSolution));
    if (solution == NULL)
        goto fail;
    solution->routes = calloc((size_t)route_count, sizeof(Route));
    if (solution->routes == NULL)
        goto fail;
    solution->route_count = route_count;

    for (int route = 1; route <= n; route++)
    {
        if (chains.head[route] == 0)
            continue;

        Route *out = &solution->routes[index++];
        for (int node = chains.head[route]; node != 0; node = chains.next[node])
            out->count++;
        out->allocated = out->count;
        out->load = chains.load[route];
        out->clients = malloc(sizeof(int) * (size_t)out->count);
        if (out->clients == NULL)
            goto fail;

        int position = 0;
        for (int node = chains.head[route]; node != 0; node = chains.next[node])
            out->clients[position++] = node;
    }

    free(work);
    free(savings);
    return solution;

fail:
    free(work);
    free(savings);
    vrp_solution_free(solution);
    return NULL;
}

#define MAX_SEGMENT 3
#define MIN_GAIN_RATIO 1e-9

typedef struct OrOptContext {
  const DistanceMatrix *matrix;
  const int *demand;
  int capacity;
  double min_gain;
} OrOptContext;

/* Client en position k de la tournée privée de son segment [skip_from,
 * skip_from + skip_len). Hors de la tournée : le dépôt. */
static int route_client(const Route *route, int skip_from, int skip_len,
                        int k) {
  if (k < 0 || k >= route->count - skip_len)
    return 0;
  return route->clients[(k < skip_from) ? k : k + skip_len];
}

static int route_reserve(Route *route, int needed) {
  if (needed <= route->allocated)
    return 1;

  int new_size = 2 * route->allocated;
  if (new_size < needed)
    new_size = needed;
  int *grown = realloc(route->clients, sizeof(int) * (size_t)new_size);
  if (grown == NULL)
    return 0;
  route->clients = grown;
  route->allocated = new_size;
  return 1;
}

/* Cherche la meilleure place pour le segment [p, p + len) de la tournée a et
 * l'y déplace si le gain dépasse le seuil. Renvoie 1 si déplacé, 0 sinon,
 * -1 si une allocation échoue. */
static int move_segment(const OrOptContext *ctx, VrpSolution *solution, int a,
                        int p, int len) {
  const DistanceMatrix *matrix = ctx->matrix;
  Route *from = &solution->routes[a];
  int first = from->clients[p];
  int last = from->clients[p + len - 1];
  int before = (p > 0) ? from->clients[p - 1] : 0;
  int after = (p + len < from->count) ? from->clients[p + len] : 0;

  int segment_load = 0;
  for (int k = 0; k < len; k++)
    segment_load += ctx->demand[from->clients[p + k]];

  double removed = dist(matrix, before, first) + dist(matrix, last, after) -
                   dist(matrix, before, after);

  double best_delta = -ctx->min_gain;
  int best_route = -1;
  int best_position = 0;
  int best_reversed = 0;

  for (int b = 0; b < solution->route_count; b++) {
    const Route *to = &solution->routes[b];
    int same = (b == a);
    if (to->count == 0)
      continue;
    if (!same && to->load + segment_load > ctx->capacity)
      continue;

    /* dans sa propre tournée, le segment est d'abord retiré */
    int skip_from = same ? p : 0;
    int skip_len = same ? len : 0;
    int slots = to->count - skip_len;

    for (int q = 0; q <= slots; q++) {
      int u = route_client(to, skip_from, skip_len, q - 1);
      int v = route_client(to, skip_from, skip_len, q);
      for (int reversed = 0; reversed <= (len > 1); reversed++) {
        int x = reversed ? last : first;
        int y = reversed ? first : last;
        double delta = dist(matrix, u, x) + dist(matrix, y, v) -
                       dist(matrix, u, v) - removed;
        if (delta < best_delta) {
          best_delta = delta;
          best_route = b;
          best_position = q;
          best_reversed = reversed;
        }
      }
    }
  }

  if (best_route < 0)
    return 0;

  Route *to = &solution->routes[best_route];
  if (!route_reserve(to, to->count + len))
    return -1;

  int segment[MAX_SEGMENT];
  for (int k = 0; k < len; k++)
    segment[k] = from->clients[best_reversed ? p + len - 1 - k : p + k];

  memmove(&from->clients[p], &from->clients[p + len],
          sizeof(int) * (size_t)(from->count - p - len));
  from->count -= len;

  memmove(&to->clients[best_position + len], &to->clients[best_position],
          sizeof(int) * (size_t)(to->count - best_position));
  memcpy(&to->clients[best_position], segment, sizeof(int) * (size_t)len);
  to->count += len;

  if (best_route != a) {
    from->load -= segment_load;
    to->load += segment_load;
  }
  return 1;
}

static void drop_empty_routes(VrpSolution *solution) {
  int kept = 0;
  for (int r = 0; r < solution->route_count; r++) {
    if (solution->routes[r].count > 0)
      solution->routes[kept++] = solution->routes[r];
    else
      free(solution->routes[r].clients);
  }
  solution->route_count = kept;
}

int vrp_or_opt(const DistanceMatrix *matrix, const int *demand, int capacity,
               VrpSolution *solution) {
  if (matrix == NULL || demand == NULL || solution == NULL || capacity < 1)
    return 0;
  if (solution->route_count > 0 && solution->routes == NULL)
    return 0;

  double total = vrp_total_distance(matrix, solution);
  if (!isfinite(total))
    return 0;

  OrOptContext ctx = {matrix, demand, capacity, MIN_GAIN_RATIO * total};

  int improved;
  do {
    improved = 0;
    for (int a = 0; a < solution->route_count; a++) {
      for (int len = 1; len <= MAX_SEGMENT; len++) {
        int p = 0;
        while (p + len <= solution->routes[a].count) {
          int moved = move_segment(&ctx, solution, a, p, len);
          if (moved < 0)
            return 0;
          /* après un déplacement, un autre segment occupe la position p */
          if (moved > 0)
            improved = 1;
          else
            p++;
        }
      }
    }
  } while (improved);

  drop_empty_routes(solution);
  return 1;
}