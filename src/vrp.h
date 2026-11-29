#ifndef VRP_H
#define VRP_H

#include "distance_matrix.h"

#include <stdint.h>

/**
 * @file vrp.h
 * @brief CVRP sur une matrice de distances : Clarke & Wright, puis Or-opt.
 *
 * Les clients sont les indices 1..N de la matrice, le dépôt est l'indice 0.
 * Une demande est un entier par indice (demand[0] = 0). La flotte est libre :
 * le nombre de tournées est un résultat, pas une contrainte.
 */

/** Capacité par défaut d'un véhicule. */
#define VRP_DEFAULT_CAPACITY 60

/** Demande maximale tirée par vrp_make_demands() (les demandes vont de 1 à 10). */
#define VRP_MAX_DEMAND 10

/**
 * @struct Route
 * @brief Une tournée : dépôt -> clients -> dépôt (le dépôt n'est pas stocké).
 */
typedef struct Route {
  int *clients;  /**< indices de matrice, dans l'ordre de visite. */
  int count;     /**< nombre de clients. */
  int allocated; /**< taille allouée de `clients`. */
  int load;      /**< somme des demandes de la tournée. */
} Route;

/**
 * @struct VrpSolution
 * @brief Un ensemble de tournées qui servent chaque client une fois.
 */
typedef struct VrpSolution {
  int route_count; /**< nombre de tournées. */
  Route *routes;   /**< tableau de `route_count` tournées. */
} VrpSolution;

/**
 * @brief Tire les demandes des clients, entiers dans [1, VRP_MAX_DEMAND].
 *
 * @param client_count nombre de clients N (N >= 1).
 * @param seed graine du générateur (le projet utilise 42).
 * @return un tableau de N + 1 entiers (case 0 = dépôt, demande 0), ou NULL
 *         si `client_count` est invalide ou si l'allocation échoue.
 * @note À libérer avec free().
 */
int *vrp_make_demands(int client_count, uint64_t seed);

/**
 * @brief Distance totale des tournées, dépôt compris à chaque bout.
 * @return la distance, ou NAN si un paramètre est NULL.
 */
double vrp_total_distance(const DistanceMatrix *matrix,
                          const VrpSolution *solution);

/**
 * @brief Vérifie une solution : chaque client est servi exactement une fois,
 *        aucune tournée n'est vide, la charge de chaque tournée est exacte et
 *        ne dépasse pas la capacité.
 * @return 1 si la solution est valide, 0 sinon.
 */
int vrp_check(const DistanceMatrix *matrix, const int *demand, int capacity,
              const VrpSolution *solution);

/**
 * @brief Libère une solution.
 * @param solution solution à libérer (NULL accepté).
 */
void vrp_solution_free(VrpSolution *solution);

#endif