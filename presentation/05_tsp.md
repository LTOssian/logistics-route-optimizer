# 5. Matrice de distances et TSP

Orateur : à définir — 2 min · Vocabulaire : [[glossaire]]

## Message clé

On construit une tournée rapide avec le plus proche voisin, puis 2-opt la raccourcit. On mesure l'écart à l'optimum exact sur les petites instances.

## Diapos

**Diapo 9 — De la matrice à la tournée**

- Points : le dépôt et N clients tirés au hasard parmi les nœuds du graphe (graine fixe).
- Un Dijkstra par point, qu'on arrête dès que tous les autres points sont extraits du tas (leur distance est alors définitive).
- Matrice dense `(N+1) × (N+1)` (dépôt compris), symétrique car le graphe est non orienté.
- Complexité : `O(N · (V + E) log V)`.
- Tournée fermée : départ et retour au dépôt.
- Plus proche voisin : aller toujours au client non visité le plus proche. `O(N²)`.
- 2-opt : on retire deux arêtes `(a, b)` et `(c, d)`, on reconnecte en `(a, c)` et `(b, d)` en inversant le segment entre les deux. On garde le changement si `d(a,b) + d(c,d) > d(a,c) + d(b,d)`. On recommence jusqu'à ce qu'aucun échange n'améliore. `O(N²)` par passe.
- Schéma : une tournée qui se croise, puis décroisée.

**Diapo 10 — Est-ce que c'est bon ?**

- Référence exacte : Held-Karp (programmation dynamique, `O(N² · 2^N)`), utilisé jusqu'à 15 points (la mémoire en `N · 2^N` limite au-delà).
- Instance publique `berlin52` (TSPLIB), dont l'optimum est publié.
- Écart à l'optimum (benchmark B3) : sur berlin52, NN à +19,1 % et NN + 2-opt à +6,9 % ; sur 10 tirages Lyon de 15 points, NN à 10,9 % de Held-Karp en moyenne et 2-opt à 0,7 %, optimal dans 5 cas sur 10.

## Texte oral

> Pour planifier une tournée, on a besoin de la distance entre chaque paire de points. On lance un Dijkstra par point et on l'arrête dès que tous les autres points sont traités. Le gain dépend de la position des points : on le mesure dans le benchmark B2.
>
> Le TSP est NP-difficile, donc on ne cherche pas l'optimum sur 100 points. On construit une première tournée avec le plus proche voisin : c'est rapide mais ça fait souvent des croisements. Ensuite 2-opt supprime ces croisements : on enlève deux arêtes, on reconnecte autrement, et on garde si c'est plus court.
>
> Pour savoir si c'est bon, on calcule l'optimum exact avec Held-Karp sur des petites instances, et on teste aussi sur berlin52, une instance classique dont l'optimum est connu. Sur berlin52, le plus proche voisin est à 19 % de l'optimum, et le 2-opt descend à 7 %. Sur nos petites instances de Lyon, le 2-opt est à moins de 1 % de l'optimum, et il le trouve une fois sur deux.

## À préparer

- [x] Schéma 2-opt : `figures/schema_2opt.png` (diapo 9).
- [x] Tournée NN puis NN + 2-opt sur Lyon : `figures/tsp_nn_2opt.png` (annexe).
- [x] Tableau B3 sur berlin52 (diapo 10).

## À vérifier

- [x] L'optimum de `berlin52` (7542) : relu sur le site TSPLIB, lien et date dans `data/tsplib/README.md`.
- [x] 2-opt suppose une matrice symétrique : graphe non orienté (PLAN.md, phase 3), et matrice symétrisée dans `distance_matrix_compute`.

## Transition

> Un seul camion ne suffit pas : chaque camion a une capacité. C'est le CVRP.
