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

Le problème généralise le voyageur de commerce : avec un seul véhicule de capacité infinie, on retombe sur le TSP. Il est donc NP-difficile : on ne connaît pas d'algorithme polynomial. Les méthodes exactes modernes résolvent des instances de quelques centaines de clients, mais avec un temps de calcul trop élevé pour un usage courant. L'article propose une méthode rapide qui donne une bonne solution, sans garantie d'optimalité.

## L'idée des économies

On part de la solution la plus naïve : un aller-retour par client. Sa longueur est la somme des `2 · d(0, i)`.

Si on sert `i` puis `j` dans la même tournée au lieu de faire deux allers-retours, on supprime le retour `i → 0` et l'aller `0 → j`, et on ajoute `i → j`. On gagne :

```
s(i, j) = d(0, i) + d(0, j) − d(i, j)
```

Si les distances respectent l'inégalité triangulaire, ce qui est le cas de nos plus courts chemins, l'économie est toujours positive ou nulle. Elle est nulle quand le dépôt est sur le chemin de `i` à `j`, par exemple pour deux clients de part et d'autre du dépôt. Elle est grande pour deux clients proches l'un de l'autre et loin du dépôt : ce sont eux qu'il faut regrouper en priorité.

Exemple : deux clients à 10 km du dépôt et à 1 km l'un de l'autre. Deux allers-retours font 40 km, une tournée commune en fait 21 : l'économie vaut 10 + 10 − 1 = 19 km.

## L'algorithme

Version usuelle, celle des manuels et la nôtre :

1. Une tournée `0 → i → 0` par client.
2. Calculer `s(i, j)` pour chaque paire de clients et trier par économie décroissante.
3. Parcourir la liste. Pour chaque paire `(i, j)`, fusionner la tournée de `i` et celle de `j` si :
   - `i` et `j` sont dans deux tournées différentes ;
   - `i` et `j` sont tous les deux en bout de tournée, c'est-à-dire voisins du dépôt. Un client au milieu d'une tournée a déjà ses deux voisins : le relier à un troisième ne donnerait plus un trajet dépôt → … → dépôt. Une tournée d'un seul client est à la fois son début et sa fin ;
   - la somme des deux charges ne dépasse pas la capacité.
4. S'arrêter à la fin de la liste.

Le coût est dominé par le tri des `N(N − 1) / 2` économies : `O(N² log N)` en temps, `O(N²)` en mémoire pour la liste. Le calcul de la matrice de distances n'est pas compté.

Cette version, qui parcourt la liste une seule fois et fusionne n'importe quelles tournées, est dite **parallèle**. Il existe une version **séquentielle** : on construit une tournée à la fois, en l'étendant par ses deux bouts avec la meilleure économie possible, puis on ouvre la suivante. La version parallèle donne en général de meilleurs résultats. Des variantes ajoutent aussi un paramètre `λ` : `s = d(0, i) + d(0, j) − λ · d(i, j)`.

## Limites

- **Algorithme glouton** : une fusion n'est jamais remise en cause. Une fusion faite tôt peut empêcher une meilleure fusion plus loin dans la liste.
- **Fusion seulement aux extrémités** : un client déjà au milieu d'une tournée ne peut plus être déplacé. D'où l'intérêt d'une amélioration locale après coup.
- **Le nombre de véhicules n'est pas contrôlé** : il sort de l'algorithme. Avec une flotte imposée, il faut une autre méthode ou une correction.
- Certaines tournées finissent peu remplies : elles contiennent des clients isolés, qui ne se regroupaient bien avec personne.

## Lien avec notre implémentation (#7)

- `vrp_clarke_wright` (`src/vrp.c`) suit l'algorithme ci-dessus sur notre matrice de distances, dépôt en 0. Seules les économies strictement positives sont gardées.
- Pour fusionner deux tournées par leurs extrémités, on retourne l'une d'elles, ou les deux, si besoin. C'est possible parce que la matrice est symétrique : notre graphe est non orienté, et les distances euclidiennes de CVRPLIB le sont par construction.
- À économie égale, le tri départage par `(i, j)` : `qsort` n'est pas stable, et sans ça deux bibliothèques C différentes pourraient donner deux solutions différentes.
- La flotte est libre : on minimise la distance, et le nombre de véhicules est un résultat.
- Un Or-opt atténue les deux premières limites : il déplace des segments de 1 à 3 clients, dans le même sens ou à l'envers, dans la même tournée ou vers une autre, tant que le gain dépasse 1e-9 fois la distance de départ. Il peut vider une tournée, et donc réduire le nombre de véhicules. Il s'arrête lui aussi à un minimum local.
- Sur l'instance de référence A-n32-k5 (CVRPLIB, optimum publié 784 avec 5 véhicules), Clarke & Wright donne 842 (+7,4 %) et l'Or-opt descend à 827 (+5,5 %), avec 5 véhicules dans les deux cas. Ces chiffres sont vérifiés par `tests/test_vrp.c` et mesurés dans `benchmarks/results/b4_cvrp.csv`.

## À vérifier avant de citer

- La référence complète ci-dessus (volume, numéro, pages), sur la page de l'article chez INFORMS ou dans une base bibliographique.
- Le problème exact traité par l'article (flotte de capacités différentes ? limite de durée par tournée ?) et la forme de sa procédure : les termes « parallèle » et « séquentielle » viennent de la littérature qui a suivi.
- Que la version parallèle soit en général meilleure, et qui a proposé le paramètre `λ` : à retrouver dans une synthèse (par exemple Laporte) avant de le citer.
- Si on cite l'exemple numérique de l'article ou le lien avec Dantzig et Ramser (1959), le relire dans l'article lui-même : cette note ne reprend que la méthode.
