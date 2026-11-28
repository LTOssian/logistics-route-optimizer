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
 * @brief Seuil relatif d'amélioration de 2-opt.
 *
 * Un échange n'est accepté que si son gain dépasse `TSP_EPSILON` multiplié par
 * la longueur de la tournée. Sans ce seuil, des gains de l'ordre de l'arrondi
 * pourraient faire boucler 2-opt.
 */
#define TSP_EPSILON 1e-9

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

/**
 * @brief Améliore une tournée avec 2-opt, en first-improvement.
 *
 * Pour deux arêtes (a, b) et (c, e) de la tournée, on les remplace par
 * (a, c) et (b, e) en inversant le segment b..c, si le gain dépasse
 * `TSP_EPSILON` multiplié par la longueur. On recommence jusqu'à une passe sans
 * échange accepté (minimum local). Suppose une matrice symétrique.
 * Le dépôt reste en tour[0].
 *
 * @param d matrice n x n à plat, symétrique.
 * @param n nombre de points.
 * @param tour tournée valide, modifiée sur place.
 * @return le nombre d'échanges acceptés, ou -1 si un paramètre est invalide.
 */
int tsp_two_opt(const double *d, int n, int *tour);

#endif