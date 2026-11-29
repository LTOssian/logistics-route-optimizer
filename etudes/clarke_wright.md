---
tags:
  - algorithme
  - cvrp
  - heuristique
---

# Clarke & Wright (1964) — l'heuristique des économies

Clarke, G., & Wright, J. W. (1964). *Scheduling of vehicles from a central depot to a number of delivery points.* Operations Research, 12(4), 568–581.

## Le problème posé

Un dépôt central doit livrer des clients dispersés. Chaque client a une demande, et chaque véhicule a une capacité. On cherche des tournées qui partent du dépôt et y reviennent, servent chaque client une seule fois, respectent la capacité, et dont la distance totale est la plus petite possible. C'est ce qu'on appelle aujourd'hui le CVRP.

Le problème généralise le voyageur de commerce : avec un seul véhicule de capacité infinie, on retombe sur le TSP. Il est donc NP-difficile, et on ne peut pas espérer l'optimum exact au-delà de quelques dizaines de clients. L'article propose une méthode rapide qui donne une bonne solution sans garantie d'optimalité.

## L'idée des économies

On part de la solution la plus naïve : un aller-retour par client. Sa longueur est la somme des `2 · d(0, i)`.

Si on sert `i` puis `j` dans la même tournée au lieu de faire deux allers-retours, on supprime les trajets `j → 0` et `0 → i` et on ajoute `i → j`. On gagne :

```
s(i, j) = d(0, i) + d(0, j) − d(i, j)
```

Cette économie est positive dès que passer de `i` à `j` coûte moins cher que repasser par le dépôt, ce qui est le cas presque toujours (inégalité triangulaire). Elle est grande pour deux clients proches l'un de l'autre et loin du dépôt : ce sont eux qu'il faut regrouper en priorité.

## L'algorithme

1. Une tournée `0 → i → 0` par client.
2. Calculer `s(i, j)` pour chaque paire de clients et trier par économie décroissante.
3. Parcourir la liste. Pour chaque paire `(i, j)`, fusionner la tournée de `i` et celle de `j` si :
   - `i` et `j` sont dans deux tournées différentes ;
   - `i` et `j` sont tous les deux en bout de tournée (juste après ou juste avant le dépôt), sinon la fusion couperait une tournée en deux ;
   - la somme des deux charges ne dépasse pas la capacité.
4. S'arrêter à la fin de la liste.

Le coût est dominé par le tri des `N(N − 1) / 2` économies : `O(N² log N)`.

## Limites

- **Algorithme glouton** : une fusion n'est jamais remise en cause. Une fusion faite tôt peut empêcher une meilleure fusion plus loin dans la liste.
- **Fusion seulement aux extrémités** : un client déjà au milieu d'une tournée ne peut plus être déplacé. D'où l'intérêt d'une amélioration locale après coup.
- **Le nombre de véhicules n'est pas contrôlé** : il sort de l'algorithme. Avec une flotte imposée, il faut une autre méthode ou une correction.
- Les dernières tournées construites sont souvent mal remplies : les clients qui restent sont ceux qui ne se regroupaient bien avec personne.

## Lien avec notre implémentation (#7)

- `vrp_clarke_wright` (`src/vrp.c`) suit l'algorithme ci-dessus sur notre matrice de distances, dépôt en 0. Seules les économies strictement positives sont gardées.
- Pour fusionner deux tournées par leurs extrémités, on retourne l'une d'elles si besoin. C'est possible parce que notre matrice est symétrique (graphe non orienté, matrice symétrisée dans `distance_matrix_compute`).
- À économie égale, le tri départage par `(i, j)` : `qsort` n'est pas stable, et sans ça deux machines pourraient donner deux solutions différentes.
- La flotte est libre, comme dans l'article : on minimise la distance, et le nombre de véhicules est un résultat.
- On corrige les deux premières limites avec un Or-opt : déplacer des segments de 1 à 3 clients, dans la même tournée ou vers une autre, tant que ça raccourcit la distance totale.
- Sur l'instance de référence A-n32-k5 (CVRPLIB, optimum publié 784 avec 5 véhicules), Clarke & Wright donne 842 (+7,4 %) et l'Or-opt descend à 827 (+5,5 %), avec 5 véhicules. Ces chiffres sont vérifiés par `tests/test_vrp.c` et mesurés dans `benchmarks/results/b4_cvrp.csv`.

## À vérifier avant de citer

- La référence complète ci-dessus (volume, numéro, pages), sur la page de l'article chez INFORMS ou dans une base bibliographique.
- Si on cite l'exemple numérique de l'article ou le lien avec Dantzig et Ramser (1959), le relire dans l'article lui-même : cette note ne reprend que la méthode.
