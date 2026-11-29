#ifndef TSPLIB_H
#define TSPLIB_H

#include "distance_matrix.h"

/**
 * @file tsplib.h
 * @brief Lecteur minimal d'instances TSPLIB de type EUC_2D (berlin52).
 */

/**
 * @brief Charge une instance TSPLIB EUC_2D et calcule sa matrice.
 *
 * Seuls les champs `DIMENSION`, `EDGE_WEIGHT_TYPE: EUC_2D` et la section
 * `NODE_COORD_SECTION` sont lus. Comme dans TSPLIB, la distance entre deux
 * points est la distance euclidienne arrondie à l'entier le plus proche
 * (`nint`), sinon l'optimum publié ne correspond pas.
 *
 * @param path chemin du fichier `.tsp`.
 * @return la matrice (nodes[i] = numéro TSPLIB du point - 1), ou NULL si le
 *         fichier est introuvable, mal formé ou d'un autre type.
 * @note À libérer avec distance_matrix_free().
 */
DistanceMatrix *tsplib_load_euc2d(const char *path);

#endif
