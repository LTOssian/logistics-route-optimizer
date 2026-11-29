#ifndef CVRPLIB_H
#define CVRPLIB_H

#include "distance_matrix.h"

/**
 * @file cvrplib.h
 * @brief Lecteur minimal d'instances CVRPLIB (famille A, EUC_2D).
 *
 * Sert à comparer nos tournées à un optimum publié. Ne lit que ce qu'il faut
 * pour `A-n32-k5` : DIMENSION, CAPACITY, EDGE_WEIGHT_TYPE, NODE_COORD_SECTION
 * et DEMAND_SECTION. Le nœud 1 du fichier est le dépôt.
 */

/**
 * @struct CvrpInstance
 * @brief Une instance prête pour vrp_clarke_wright().
 */
typedef struct CvrpInstance
{
    DistanceMatrix *matrix; /**< distances EUC_2D ; nodes[i] = i, dépôt en 0. */
    int *demand;            /**< demand[i] pour i dans [0, matrix->size). */
    int capacity;           /**< capacité d'un véhicule. */
} CvrpInstance;

/**
 * @brief Lit une instance CVRPLIB.
 *
 * Les distances sont euclidiennes, arrondies à l'entier le plus proche
 * (EUC_2D de TSPLIB).
 *
 * @param path chemin du fichier .vrp.
 * @return l'instance, ou NULL si le fichier est introuvable, si le type de
 *         distance n'est pas EUC_2D, si une section manque ou est
 *         incomplète, ou si une allocation échoue.
 * @note À libérer avec cvrplib_free().
 */
CvrpInstance *cvrplib_load(const char *path);

/**
 * @brief Libère une instance.
 * @param instance instance à libérer (NULL accepté).
 */
void cvrplib_free(CvrpInstance *instance);

#endif