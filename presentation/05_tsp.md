# 5. Matrice de distances et TSP

Orateur : à définir — 1 min 45 · Vocabulaire : [[glossaire]]

## Message clé

On construit une tournée rapide avec le plus proche voisin, puis 2-opt la raccourcit. On mesure l'écart à l'optimum exact sur les petites instances.

## Diapos

**Diapo 10 — De la matrice à la tournée**

- Points : le dépôt et N clients tirés au hasard parmi les nœuds du graphe (graine fixe).
- Un Dijkstra par point, qu'on arrête dès que tous les autres points sont extraits du tas (leur distance est alors définitive).
- Matrice dense `(N+1) × (N+1)` (dépôt compris), symétrique car le graphe est non orienté.
- Complexité : `O(N · (V + E) log V)`.
- Tournée fermée : départ et retour au dépôt.
- Plus proche voisin : aller toujours au client non visité le plus proche. `O(N²)`.
- 2-opt : on retire deux arêtes `(a, b)` et `(c, d)`, on reconnecte en `(a, c)` et `(b, d)` en inversant le segment entre les deux. On garde le changement si `d(a,b) + d(c,d) > d(a,c) + d(b,d)`. On recommence jusqu'à ce qu'aucun échange n'améliore. `O(N²)` par passe.
- Schéma : une tournée qui se croise, puis décroisée.

**Diapo 11 — Est-ce que c'est bon ?**

- Référence exacte : Held-Karp (programmation dynamique, `O(N² · 2^N)`), utilisé jusqu'à 15 points (la mémoire en `N · 2^N` limite au-delà).
- `berlin52` : 52 lieux de Berlin (Grötschel), une instance de référence de la TSPLIB, la bibliothèque publique de problèmes de TSP. Son optimum est publié (7 542) : on ne peut pas le calculer nous-mêmes, 52 points c'est trop pour Held-Karp. Les distances sont dans les unités du fichier, pas en mètres.
- Écart à l'optimum (benchmark B3) : sur berlin52, NN à +19,1 % et NN + 2-opt à +6,9 % ; sur 10 tirages Lyon de 15 points, NN à 10,9 % de Held-Karp en moyenne et 2-opt à 0,7 %, optimal dans 5 cas sur 10.

## Texte oral

Version de référence, à dire avec ses mots (texte de Faustine).

*[Diapo 10 — De la matrice à la tournée]*

> On range le dépôt en case 0 et les clients ensuite, tirés avec une graine fixe. Un Dijkstra par point, arrêté dès que tous les autres points sont sortis du tas, donc avec leur distance définitive, remplit la matrice des distances.
>
> Pour la tournée, on commence par le plus proche voisin : toujours aller au client non visité le plus proche. C'est rapide, mais les trajets finissent par se croiser. *(Montrer le schéma.)* 2-opt les décroise : on remplace deux arêtes par les deux autres possibles, en parcourant le morceau du milieu à l'envers, et on garde si c'est plus court. On recommence jusqu'à ce que plus rien n'améliore.

*[Diapo 11 — Est-ce que c'est bon ?]*

> Pour juger, il faut l'optimum. Held-Karp le calcule exactement, mais il est exponentiel, donc limité à 15 points. Sur dix tirages de 15 points à Lyon, 2-opt est à 0,7 % de l'optimum en moyenne, et le trouve une fois sur deux.
>
> Pour aller au-delà de 15 points, on prend berlin52 : 52 lieux de Berlin, une instance de référence de la TSPLIB, la bibliothèque publique de problèmes de TSP, dont l'optimum est connu. Le plus proche voisin est 19 % au-dessus de cet optimum, et 2-opt descend à 7 %. Il s'arrête sur un minimum local : il ne garantit pas l'optimum.

## À préparer

- [x] Schéma 2-opt : `figures/schema_2opt.png` (diapo 10).
- [x] Tournée NN puis NN + 2-opt sur Lyon : `figures/tsp_nn_2opt.png` (annexe).
- [x] Tableau B3 sur berlin52 (diapo 11).

## À vérifier

- [x] L'optimum de `berlin52` (7542) : relu sur le site TSPLIB, lien et date dans `data/tsplib/README.md`.
- [x] 2-opt suppose une matrice symétrique : graphe non orienté (PLAN.md, phase 3), et matrice symétrisée dans `distance_matrix_compute`.

## Transition

> Mais un camion a une capacité. C'est le CVRP.

