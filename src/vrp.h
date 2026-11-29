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
 * La matrice doit être symétrique : Clarke & Wright retourne des tournées et
 * l'Or-opt insère des segments à l'envers sans changer leur coût.
 */

/** Capacité par défaut d'un véhicule. */
#define VRP_DEFAULT_CAPACITY 60

/** Demande maximale tirée par vrp_make_demands() (les demandes vont de 1 à 10).
 */
#define VRP_MAX_DEMAND 10

/** Seuil relatif de l'Or-opt : un déplacement n'est accepté que si son gain
 *  dépasse VRP_EPSILON fois la distance totale de départ (comme TSP_EPSILON). */
#define VRP_EPSILON 1e-9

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

/**
 * @brief Construit les tournées par l'heuristique des économies.
 *
 * Chaque client part seul dans sa tournée. On trie les économies
 * d(0,i) + d(0,j) - d(i,j) par ordre décroissant, puis on fusionne les
 * tournées de i et de j quand i et j en sont des extrémités et que la
 * capacité le permet. Complexité O(N^2 log N).
 *
 * @param matrix matrice de distances, dépôt en 0, sans valeur infinie.
 * @param demand demandes, une par indice de la matrice.
 * @param capacity capacité d'un véhicule (>= 1).
 * @return la solution, ou NULL si un paramètre est invalide, si une demande
 *         dépasse la capacité, si la matrice contient une valeur non finie
 *         ou si une allocation échoue.
 * @note À libérer avec vrp_solution_free().
 */
VrpSolution *vrp_clarke_wright(const DistanceMatrix *matrix, const int *demand,
                               int capacity);

/**
 * @brief Améliore la solution en déplaçant des segments de 1 à 3 clients.
 *
 * Un segment peut changer de place dans sa tournée ou passer dans une autre,
 * dans un sens ou dans l'autre. Un déplacement n'est accepté que si le gain
 * dépasse 1e-9 fois la distance totale de départ : sans ce seuil, des gains
 * de l'ordre de l'arrondi feraient boucler l'algorithme. L'algorithme
 * s'arrête quand une passe complète n'accepte aucun déplacement (minimum
 * local). Les tournées devenues vides sont supprimées.
 *
 * @param solution solution modifiée en place.
 * @return 1 en cas de succès, 0 si un paramètre est invalide, si la distance
 *         totale n'est pas finie ou si une allocation échoue (la solution
 *         reste alors valide, mais peut être à moitié améliorée).
 */
int vrp_or_opt(const DistanceMatrix *matrix, const int *demand, int capacity,
               VrpSolution *solution);

#endif
