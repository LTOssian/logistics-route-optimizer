#include "distance_matrix.h"
#include "rng.h"
#include "vrp.h"
#include "cvrplib.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static int check_count = 0;
static int error_count = 0;

static void expect_true(const char *label, int condition)
{
    check_count++;
    if (!condition)
    {
        error_count++;
        printf("  [FAIL] %s\n", label);
    }
    else
    {
        printf("  [ok]   %s\n", label);
    }
}

/* Matrice dont les distances sont à remplir par le test. */
static DistanceMatrix *new_matrix(int size)
{
    DistanceMatrix *matrix = malloc(sizeof(DistanceMatrix));
    matrix->size = size;
    matrix->nodes = malloc(sizeof(int) * (size_t)size);
    matrix->data = calloc((size_t)size * (size_t)size, sizeof(double));
    for (int i = 0; i < size; i++)
        matrix->nodes[i] = i;
    return matrix;
}

static DistanceMatrix *matrix_from_points(const double *xs, const double *ys,
                                          int size)
{
    DistanceMatrix *matrix = new_matrix(size);
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            matrix->data[i * size + j] = hypot(xs[i] - xs[j], ys[i] - ys[j]);
    return matrix;
}

/* Solution écrite à la main : `flat` contient les clients de toutes les
 * tournées, l'une derrière l'autre, `counts` leur nombre par tournée. */
static VrpSolution *solution_from(const int *flat, const int *counts,
                                  int route_count, const int *demand)
{
    VrpSolution *solution = calloc(1, sizeof(VrpSolution));
    solution->routes = calloc((size_t)route_count, sizeof(Route));
    solution->route_count = route_count;

    int offset = 0;
    for (int r = 0; r < route_count; r++)
    {
        Route *route = &solution->routes[r];
        route->count = counts[r];
        route->allocated = (counts[r] > 0) ? counts[r] : 1;
        route->clients = malloc(sizeof(int) * (size_t)route->allocated);
        for (int k = 0; k < counts[r]; k++)
        {
            route->clients[k] = flat[offset + k];
            route->load += demand[flat[offset + k]];
        }
        offset += counts[r];
    }
    return solution;
}

/* Dépôt en (0, 0), deux clients à droite, deux à gauche, sur une droite. */
static const double TOY_X[] = {0.0, 1.0, 2.0, -1.0, -2.0};
static const double TOY_Y[] = {0.0, 0.0, 0.0, 0.0, 0.0};
static const int TOY_DEMAND[] = {0, 1, 1, 1, 1};

/* --- tests --- */

/* Vérifie la taille, les bornes, le dépôt à 0 et la reproductibilité. */
static void test_demands(void)
{
    printf("test_demands\n");
    int *demand = vrp_make_demands(50, 42);
    expect_true("demandes non NULL", demand != NULL);
    if (demand == NULL)
        return;

    int in_range = 1;
    for (int client = 1; client <= 50; client++)
        if (demand[client] < 1 || demand[client] > VRP_MAX_DEMAND)
            in_range = 0;
    expect_true("demand[0] == 0", demand[0] == 0);
    expect_true("demandes dans [1, 10]", in_range);

    int *again = vrp_make_demands(50, 42);
    int same = (again != NULL);
    for (int client = 0; same && client <= 50; client++)
        if (again[client] != demand[client])
            same = 0;
    expect_true("meme graine -> memes demandes", same);

    int *other = vrp_make_demands(50, 43);
    int different = 0;
    for (int client = 1; other != NULL && client <= 50; client++)
        if (other[client] != demand[client])
            different = 1;
    expect_true("graine differente -> autres demandes", different);

    expect_true("N = 0 -> NULL", vrp_make_demands(0, 42) == NULL);
    free(other);
    free(again);
    free(demand);
}

/* Vérifie la distance totale sur deux solutions dont on connaît la longueur. */
static void test_total_distance(void)
{
    printf("test_total_distance\n");
    DistanceMatrix *matrix = matrix_from_points(TOY_X, TOY_Y, 5);

    /* 0 -> 4 -> 1 -> 3 -> 2 -> 0 : 2 + 3 + 2 + 3 + 2 */
    int one_route[] = {4, 1, 3, 2};
    int one_count[] = {4};
    VrpSolution *single = solution_from(one_route, one_count, 1, TOY_DEMAND);
    expect_true("une tournee : 12",
                fabs(vrp_total_distance(matrix, single) - 12.0) < 1e-9);

    /* (0 -> 1 -> 2 -> 0) + (0 -> 3 -> 4 -> 0) : 4 + 4 */
    int two_routes[] = {1, 2, 3, 4};
    int two_counts[] = {2, 2};
    VrpSolution *pair = solution_from(two_routes, two_counts, 2, TOY_DEMAND);
    expect_true("deux tournees : 8",
                fabs(vrp_total_distance(matrix, pair) - 8.0) < 1e-9);

    expect_true("matrice NULL -> NAN", isnan(vrp_total_distance(NULL, pair)));
    expect_true("solution NULL -> NAN",
                isnan(vrp_total_distance(matrix, NULL)));

    vrp_solution_free(pair);
    vrp_solution_free(single);
    distance_matrix_free(matrix);
}

/* Vérifie que vrp_check accepte une bonne solution et refuse chaque défaut. */
static void test_check(void)
{
    printf("test_check\n");
    DistanceMatrix *matrix = matrix_from_points(TOY_X, TOY_Y, 5);

    int good[] = {1, 2, 3, 4};
    int good_counts[] = {2, 2};
    VrpSolution *solution = solution_from(good, good_counts, 2, TOY_DEMAND);
    expect_true("solution valide", vrp_check(matrix, TOY_DEMAND, 2, solution));
    expect_true("capacite depassee -> 0",
                !vrp_check(matrix, TOY_DEMAND, 1, solution));
    solution->routes[0].load = 5;
    expect_true("charge fausse -> 0", !vrp_check(matrix, TOY_DEMAND, 2, solution));
    vrp_solution_free(solution);

    int duplicate[] = {1, 2, 2, 3, 4};
    int duplicate_counts[] = {2, 3};
    solution = solution_from(duplicate, duplicate_counts, 2, TOY_DEMAND);
    expect_true("client servi deux fois -> 0",
                !vrp_check(matrix, TOY_DEMAND, 10, solution));
    vrp_solution_free(solution);

    int missing[] = {1, 2, 3};
    int missing_counts[] = {3};
    solution = solution_from(missing, missing_counts, 1, TOY_DEMAND);
    expect_true("client oublie -> 0",
                !vrp_check(matrix, TOY_DEMAND, 10, solution));
    vrp_solution_free(solution);

    int with_empty[] = {1, 2, 3, 4};
    int empty_counts[] = {4, 0};
    solution = solution_from(with_empty, empty_counts, 2, TOY_DEMAND);
    expect_true("tournee vide -> 0",
                !vrp_check(matrix, TOY_DEMAND, 10, solution));
    vrp_solution_free(solution);

    expect_true("solution NULL -> 0",
                !vrp_check(matrix, TOY_DEMAND, 10, NULL));
    vrp_solution_free(NULL);
    distance_matrix_free(matrix);
}

/* Q = 2 : les deux clients de droite partent ensemble, ceux de gauche aussi. */
static void test_clarke_wright_toy(void)
{
    printf("test_clarke_wright_toy\n");
    DistanceMatrix *matrix = matrix_from_points(TOY_X, TOY_Y, 5);
    VrpSolution *solution = vrp_clarke_wright(matrix, TOY_DEMAND, 2);

    expect_true("solution non NULL", solution != NULL);
    if (solution != NULL)
    {
        expect_true("solution valide", vrp_check(matrix, TOY_DEMAND, 2, solution));
        expect_true("2 tournees", solution->route_count == 2);
        expect_true("distance totale == 8",
                    fabs(vrp_total_distance(matrix, solution) - 8.0) < 1e-9);
    }
    vrp_solution_free(solution);
    distance_matrix_free(matrix);
}

/* Trois clients alignés, tous fusionnables : seule la capacité décide. */
static void test_clarke_wright_capacity(void)
{
    printf("test_clarke_wright_capacity\n");
    const double xs[] = {0.0, 10.0, 10.0, 10.0};
    const double ys[] = {0.0, 1.0, 2.0, 3.0};
    const int demand[] = {0, 1, 1, 1};
    DistanceMatrix *matrix = matrix_from_points(xs, ys, 4);

    VrpSolution *wide = vrp_clarke_wright(matrix, demand, 3);
    expect_true("Q = 3 : 1 tournee", wide != NULL && wide->route_count == 1);
    if (wide != NULL)
    {
        double expected = hypot(10.0, 1.0) + 1.0 + 1.0 + hypot(10.0, 3.0);
        expect_true("Q = 3 : distance de la tournee unique",
                    fabs(vrp_total_distance(matrix, wide) - expected) < 1e-9);
    }

    VrpSolution *medium = vrp_clarke_wright(matrix, demand, 2);
    expect_true("Q = 2 : 2 tournees",
                medium != NULL && medium->route_count == 2);
    expect_true("Q = 2 : valide", vrp_check(matrix, demand, 2, medium));

    VrpSolution *narrow = vrp_clarke_wright(matrix, demand, 1);
    expect_true("Q = 1 : 3 tournees",
                narrow != NULL && narrow->route_count == 3);

    vrp_solution_free(narrow);
    vrp_solution_free(medium);
    vrp_solution_free(wide);
    distance_matrix_free(matrix);
}

/* Un seul client : une tournée dépôt -> client -> dépôt. */
static void test_clarke_wright_single_client(void)
{
    printf("test_clarke_wright_single_client\n");
    const double xs[] = {0.0, 3.0};
    const double ys[] = {0.0, 4.0};
    const int demand[] = {0, 7};
    DistanceMatrix *matrix = matrix_from_points(xs, ys, 2);

    VrpSolution *solution = vrp_clarke_wright(matrix, demand, 7);
    expect_true("1 tournee de 1 client",
                solution != NULL && solution->route_count == 1 &&
                    solution->routes[0].count == 1);
    expect_true("distance 10",
                fabs(vrp_total_distance(matrix, solution) - 10.0) < 1e-9);

    vrp_solution_free(solution);
    distance_matrix_free(matrix);
}

/* Les mauvais paramètres donnent NULL au lieu de planter. */
static void test_clarke_wright_invalid(void)
{
    printf("test_clarke_wright_invalid\n");
    DistanceMatrix *matrix = matrix_from_points(TOY_X, TOY_Y, 5);
    const int too_big[] = {0, 1, 5, 1, 1};

    expect_true("matrice NULL -> NULL",
                vrp_clarke_wright(NULL, TOY_DEMAND, 2) == NULL);
    expect_true("demandes NULL -> NULL",
                vrp_clarke_wright(matrix, NULL, 2) == NULL);
    expect_true("capacite 0 -> NULL",
                vrp_clarke_wright(matrix, TOY_DEMAND, 0) == NULL);
    expect_true("demande > capacite -> NULL",
                vrp_clarke_wright(matrix, too_big, 3) == NULL);

    matrix->data[1] = INFINITY;
    expect_true("distance infinie -> NULL",
                vrp_clarke_wright(matrix, TOY_DEMAND, 2) == NULL);
    distance_matrix_free(matrix);
}

/* Clarke & Wright, vérification, Or-opt, puis re-vérification : renvoie le
 * nombre de défauts (0 = tout va bien). */
static int check_instance(const DistanceMatrix *matrix, const int *demand,
                          int capacity)
{
    int errors = 0;
    VrpSolution *solution = vrp_clarke_wright(matrix, demand, capacity);
    if (solution == NULL)
        return 1;

    if (!vrp_check(matrix, demand, capacity, solution))
        errors++;
    double before = vrp_total_distance(matrix, solution);

    if (!vrp_or_opt(matrix, demand, capacity, solution))
        errors++;
    if (!vrp_check(matrix, demand, capacity, solution))
        errors++;
    double after = vrp_total_distance(matrix, solution);
    if (after > before + 1e-9 * before)
        errors++;

    vrp_solution_free(solution);
    return errors;
}

/* Trois solutions faites à la main, dont on sait qu'on peut les raccourcir. */
static void test_or_opt_toy(void)
{
    printf("test_or_opt_toy\n");
    DistanceMatrix *matrix = matrix_from_points(TOY_X, TOY_Y, 5);

    /* un client déplacé dans la même tournée : 12 -> moins */
    int one_route[] = {4, 1, 3, 2};
    int one_count[] = {4};
    VrpSolution *solution = solution_from(one_route, one_count, 1, TOY_DEMAND);
    expect_true("or-opt reussi", vrp_or_opt(matrix, TOY_DEMAND, 10, solution));
    expect_true("meme tournee : distance < 12",
                vrp_total_distance(matrix, solution) < 12.0 - 1e-9);
    expect_true("meme tournee : valide",
                vrp_check(matrix, TOY_DEMAND, 10, solution));
    vrp_solution_free(solution);

    /* un client passe d'une tournée à l'autre : 12 -> moins */
    int two_routes[] = {1, 3, 2, 4};
    int two_counts[] = {2, 2};
    solution = solution_from(two_routes, two_counts, 2, TOY_DEMAND);
    expect_true("or-opt reussi", vrp_or_opt(matrix, TOY_DEMAND, 10, solution));
    expect_true("deux tournees : distance < 12",
                vrp_total_distance(matrix, solution) < 12.0 - 1e-9);
    expect_true("deux tournees : valide",
                vrp_check(matrix, TOY_DEMAND, 10, solution));
    vrp_solution_free(solution);

    /* Q = 2 : aucun client ne peut changer de tournée, rien ne bouge */
    solution = solution_from(two_routes, two_counts, 2, TOY_DEMAND);
    expect_true("or-opt reussi", vrp_or_opt(matrix, TOY_DEMAND, 2, solution));
    expect_true("capacite pleine : distance inchangee",
                fabs(vrp_total_distance(matrix, solution) - 12.0) < 1e-9);
    expect_true("capacite pleine : valide",
                vrp_check(matrix, TOY_DEMAND, 2, solution));
    vrp_solution_free(solution);

    expect_true("solution NULL -> 0",
                !vrp_or_opt(matrix, TOY_DEMAND, 10, NULL));
    distance_matrix_free(matrix);
}

/* 100 instances aléatoires (graine fixe) : valide avant, valide après, jamais
 * pire. */
static void test_or_opt_random(void)
{
    printf("test_or_opt_random\n");
    Rng rng;
    rng_seed(&rng, 2024);

    int errors = 0;
    for (int run = 0; run < 100; run++)
    {
        int n = 5 + rng_int(&rng, 36);
        double xs[41];
        double ys[41];
        for (int i = 0; i <= n; i++)
        {
            xs[i] = 100.0 * rng_double(&rng);
            ys[i] = 100.0 * rng_double(&rng);
        }
        DistanceMatrix *matrix = matrix_from_points(xs, ys, n + 1);
        int *demand = vrp_make_demands(n, 1000 + (uint64_t)run);
        int capacity = VRP_MAX_DEMAND + rng_int(&rng, 40);

        errors += check_instance(matrix, demand, capacity);
        free(demand);
        distance_matrix_free(matrix);
    }
    expect_true("100 instances : 0 defaut", errors == 0);
}

/* Matrices où les gains nuls ou minuscules sont partout : l'Or-opt doit
 * quand même s'arrêter. Si le test ne rend pas la main, le seuil est faux. */
static void test_or_opt_terminates(void)
{
    printf("test_or_opt_terminates\n");

    /* toutes les distances valent 10 : toutes les économies sont égales */
    DistanceMatrix *equal = new_matrix(21);
    for (int i = 0; i < 21; i++)
        for (int j = 0; j < 21; j++)
            equal->data[i * 21 + j] = (i == j) ? 0.0 : 10.0;
    int *demand = vrp_make_demands(20, 7);
    expect_true("distances toutes egales", check_instance(equal, demand, 30) == 0);
    free(demand);
    distance_matrix_free(equal);

    /* distances égales à 1e-12 près : des gains de l'ordre de l'arrondi */
    DistanceMatrix *noisy = new_matrix(21);
    for (int i = 0; i < 21; i++)
        for (int j = 0; j < 21; j++)
            noisy->data[i * 21 + j] = (i == j) ? 0.0 : 10.0 + 1e-12 * ((i + j) % 5);
    demand = vrp_make_demands(20, 8);
    expect_true("distances egales a 1e-12 pres",
                check_instance(noisy, demand, 30) == 0);
    free(demand);
    distance_matrix_free(noisy);

    /* toutes les distances nulles : aucune économie, aucun gain */
    DistanceMatrix *zero = new_matrix(11);
    demand = vrp_make_demands(10, 9);
    expect_true("distances toutes nulles", check_instance(zero, demand, 30) == 0);
    free(demand);
    distance_matrix_free(zero);

    /* grille 7 x 7, dépôt au centre : beaucoup d'égalités exactes */
    double xs[49];
    double ys[49];
    xs[0] = 3.0;
    ys[0] = 3.0;
    int count = 1;
    for (int gx = 0; gx < 7; gx++)
    {
        for (int gy = 0; gy < 7; gy++)
        {
            if (gx == 3 && gy == 3)
                continue;
            xs[count] = gx;
            ys[count] = gy;
            count++;
        }
    }
    DistanceMatrix *grid = matrix_from_points(xs, ys, 49);
    demand = vrp_make_demands(48, 42);
    expect_true("grille 7 x 7", check_instance(grid, demand, 25) == 0);
    free(demand);
    distance_matrix_free(grid);
}

static void write_file(const char *path, const char *content)
{
    FILE *file = fopen(path, "w");
    if (file != NULL)
    {
        fputs(content, file);
        fclose(file);
    }
}

#define TINY_HEAD                                               \
    "NAME : tiny\nCOMMENT : (un test: 4 noeuds)\nTYPE : CVRP\n" \
    "DIMENSION : 4\n"
#define TINY_BODY                                                           \
    "CAPACITY : 10\nNODE_COORD_SECTION\n 1 0 0\n 2 3 4\n 3 1 1\n 4 1.5 2\n" \
    "DEMAND_SECTION\n1 0\n2 4\n3 5\n4 6\nDEPOT_SECTION\n 1\n -1\nEOF\n"

/* Petite instance écrite ici : on connaît les distances arrondies à la main. */
static void test_cvrplib_tiny(void)
{
    printf("test_cvrplib_tiny\n");
    const char *path = "build/test_tiny.vrp";

    write_file(path, TINY_HEAD "EDGE_WEIGHT_TYPE : EUC_2D\n" TINY_BODY);
    CvrpInstance *instance = cvrplib_load(path);
    expect_true("instance chargee", instance != NULL);
    if (instance != NULL)
    {
        const DistanceMatrix *m = instance->matrix;
        expect_true("4 points, capacite 10",
                    m->size == 4 && instance->capacity == 10);
        expect_true("demandes 0, 4, 5, 6",
                    instance->demand[0] == 0 && instance->demand[1] == 4 &&
                        instance->demand[2] == 5 && instance->demand[3] == 6);
        expect_true("d(0,1) = 5 (3-4-5)", distance_matrix_get(m, 0, 1) == 5.0);
        expect_true("d(0,2) = 1 (1,41 arrondi)",
                    distance_matrix_get(m, 0, 2) == 1.0);
        expect_true("d(0,3) = 3 (2,5 arrondi vers le haut)",
                    distance_matrix_get(m, 0, 3) == 3.0);
        expect_true("d(1,2) = 4 (3,61 arrondi)",
                    distance_matrix_get(m, 1, 2) == 4.0);
        expect_true("matrice symetrique",
                    distance_matrix_get(m, 1, 3) == distance_matrix_get(m, 3, 1));
    }
    cvrplib_free(instance);

    write_file(path, TINY_HEAD "EDGE_WEIGHT_TYPE : GEO\n" TINY_BODY);
    expect_true("type GEO -> NULL", cvrplib_load(path) == NULL);
    write_file(path, TINY_HEAD "EDGE_WEIGHT_TYPE : EUC_2D\nCAPACITY : 10\n"
                               "NODE_COORD_SECTION\n 1 0 0\n 2 3 4\n 3 1 1\n"
                               " 4 1.5 2\nEOF\n");
    expect_true("DEMAND_SECTION absente -> NULL", cvrplib_load(path) == NULL);
    write_file(path, TINY_HEAD "EDGE_WEIGHT_TYPE : EUC_2D\nCAPACITY : 10\n"
                               "NODE_COORD_SECTION\n 1 0 0\n 2 3 4\n"
                               "DEMAND_SECTION\n1 0\n2 4\n3 5\n4 6\nEOF\n");
    expect_true("noeud sans coordonnees -> NULL", cvrplib_load(path) == NULL);
    expect_true("fichier absent -> NULL", cvrplib_load("absent.vrp") == NULL);
    expect_true("chemin NULL -> NULL", cvrplib_load(NULL) == NULL);
    remove(path);
}

/* Optimum publié sur le site CVRPLIB, obtenu avec 5 véhicules. Notre flotte
 * est libre : l'écart est indicatif, pas une garantie. */
#define A_N32_K5_OPTIMUM 784

static void test_a_n32_k5(void)
{
    printf("test_a_n32_k5\n");
    const char *path = "data/cvrplib/A-n32-k5.vrp";

    /* le fichier est committé : s'il manque, le test doit échouer */
    CvrpInstance *instance = cvrplib_load(path);
    expect_true("A-n32-k5 charge", instance != NULL);
    if (instance == NULL)
        return;
    expect_true("32 points, capacite 100",
                instance->matrix->size == 32 && instance->capacity == 100);

    VrpSolution *solution = vrp_clarke_wright(instance->matrix, instance->demand,
                                              instance->capacity);
    expect_true("Clarke & Wright non NULL", solution != NULL);
    if (solution != NULL)
    {
        double savings_cost = vrp_total_distance(instance->matrix, solution);
        expect_true("Clarke & Wright valide",
                    vrp_check(instance->matrix, instance->demand,
                              instance->capacity, solution));
        expect_true("Or-opt reussi",
                    vrp_or_opt(instance->matrix, instance->demand,
                               instance->capacity, solution));
        double final_cost = vrp_total_distance(instance->matrix, solution);
        expect_true("Or-opt valide",
                    vrp_check(instance->matrix, instance->demand,
                              instance->capacity, solution));
        expect_true("Or-opt ne degrade pas", final_cost <= savings_cost);
        /* chiffres repris sur la diapo : ils doivent sortir de ce test */
        expect_true("Clarke & Wright = 842", savings_cost == 842.0);
        expect_true("Or-opt = 827 avec 5 vehicules",
                    final_cost == 827.0 && solution->route_count == 5);

        printf("         Clarke & Wright = %.0f, Or-opt = %.0f (%d vehicules), "
               "optimum = %d, ecart = %.1f %%\n",
               savings_cost, final_cost, solution->route_count, A_N32_K5_OPTIMUM,
               100.0 * (final_cost - A_N32_K5_OPTIMUM) / A_N32_K5_OPTIMUM);
    }
    vrp_solution_free(solution);
    cvrplib_free(instance);
}

int main(void)
{
    test_demands();
    test_total_distance();
    test_check();
    test_clarke_wright_toy();
    test_clarke_wright_capacity();
    test_clarke_wright_single_client();
    test_clarke_wright_invalid();
    test_or_opt_toy();
    test_or_opt_random();
    test_or_opt_terminates();
    test_cvrplib_tiny();
    test_a_n32_k5();

    printf("=> %d checks, %d erreurs\n", check_count, error_count);
    return error_count == 0 ? 0 : 1;
}