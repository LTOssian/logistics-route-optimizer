# Instances CVRPLIB

Instance de référence pour valider le CVRP (phase 6). Elle est gelée dans le
dépôt, comme les graphes OSM : on ne la retélécharge pas.

| Fichier | Source | Optimum publié |
| --- | --- | --- |
| `A-n32-k5.vrp` | [CVRPLIB](http://vrp.galgos.inf.puc-rio.br/index.php/en/), jeu A (Augerat et al., 1995) | 784 avec 5 véhicules |

- Ajouté le 29/11/2026, contenu non modifié. 32 points dépôt compris, capacité 100.
- L'optimum 784 est celui écrit dans le `COMMENT` du fichier (« Optimal value: 784 »).
  Il reste à le relire sur la page des instances du site CVRPLIB (jeu A, ligne
  A-n32-k5) et à noter ici la date de lecture : le site n'a pas répondu depuis
  le réseau utilisé le 30/11.
- Type `EUC_2D` : distance euclidienne arrondie à l'entier le plus proche, comme
  dans `src/cvrplib.c`.
- Utilisé par `test_a_n32_k5` dans `tests/test_vrp.c` et par les benchmarks (B4).
