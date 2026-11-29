# Instances TSPLIB

Instances de référence pour valider le TSP (phase 5). Elles sont gelées
dans le dépôt, comme les graphes OSM : on ne les retélécharge pas.

| Fichier | Source | Optimum publié |
| --- | --- | --- |
| `berlin52.tsp` | [TSPLIB95, université de Heidelberg](https://comopt.ifi.uni-heidelberg.de/software/TSPLIB95/), fichier `berlin52.tsp.gz` décompressé | 7542 ([TSP-BEST](https://comopt.ifi.uni-heidelberg.de/software/TSPLIB95/tsp/TSP-BEST.html)) |

- Téléchargé le 28/11/2026, contenu non modifié.
- Type `EUC_2D` : distance euclidienne arrondie à l'entier le plus proche
  (`nint`). `src/tsplib.c` fait le même arrondi, sinon l'optimum publié ne
  correspond pas.
- Utilisé par `test_berlin52` dans `tests/test_tsp.c`.