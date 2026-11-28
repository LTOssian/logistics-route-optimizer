#ifndef TSP_H
#define TSP_H

/**
 * @file tsp.h
 * @brief Tournée fermée passant par tous les points (TSP).
 *
 * Toutes les fonctions travaillent sur une matrice de distances à plat
 * (`d[i * n + j]` = distance de i à j), sans dépendre du graphe.
 * L'indice 0 est le dépôt : une tournée est un tableau de `n` indices qui
 * commence par 0, et on revient à 0 à la fin.
 */

/**
 * @brief Longueur d'une tournée fermée (retour au point de départ compris).
 *
 * @param d matrice n x n à plat.
 * @param n nombre de points (n >= 1).
 * @param tour tableau de n indices.
 * @return la longueur, ou -1 si un paramètre est invalide.
 */
double tsp_tour_length(const double *d, int n, const int *tour);

/**
 * @brief Vérifie qu'une tournée commence au dépôt et visite chaque point
 *        exactement une fois.
 *
 * @return 1 si la tournée est valide, 0 sinon.
 */
int tsp_tour_is_valid(int n, const int *tour);

/**
 * @brief Plus proche voisin depuis le dépôt (indice 0).
 *
 * À chaque étape, on va au point non visité le plus proche. En cas
 * d'égalité, on garde le plus petit indice. Complexité O(n²).
 *
 * @param d matrice n x n à plat.
 * @param n nombre de points (n >= 1).
 * @return un tableau alloué de n indices (tour[0] = 0), ou NULL en cas
 *         d'erreur. À libérer avec free().
 */
int *tsp_nearest_neighbor(const double *d, int n);

#endif