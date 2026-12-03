# 3. Dijkstra

Orateur : à définir — 1 min 45 · Vocabulaire : [[glossaire]]

## Message clé

Dijkstra donne le plus court chemin exact quand les poids sont positifs. La structure de données qui choisit le prochain nœud fait toute la différence de performance.

## Diapos

**Diapo 5 — Principe**

- `dist[source] = 0`, tous les autres à `INFINITY`.
- On extrait le nœud non traité de plus petite distance, on le fige, on relâche ses arêtes.
- Invariant : un nœud extrait a sa distance définitive (car les poids sont ≥ 0).
- Reconstruction du chemin avec `prev[]` en remontant depuis la cible.

**Diapo 6 — Deux versions, et comment on sait que c'est juste**

| Version | Choix du minimum | Complexité |
|---|---|---|
| V1 | parcours du tableau | `O(V²)` |
| V2 | tas binaire, lazy deletion | `O((V + E) log V)` |

- Graphe routier creux : E ≈ 3 × V arêtes orientées (chaque nœud a environ 3 voisins ; à 4000 m, 16 256 arêtes pour 5 344 nœuds), donc V2 gagne largement quand V grandit.
- Lazy deletion : on ne met pas à jour une clé dans le tas, on réinsère et on ignore les entrées périmées au pop.
- Courbe V1 vs V2 en fonction de V (benchmark B1, `benchmarks/figures/b1_temps.png`) : sur 5 344 nœuds, 16,7 ms par requête en V1 contre 0,29 ms avec le tas, 57 fois plus rapide.
- Correction : graphe jouet du CLRS aux distances connues, oracle exhaustif sur ≤ 8 nœuds, cas limites (inatteignable, source invalide, source = cible). Ne garder sur la diapo que ce qui est réellement testé le jour J.

Sur la diapo 5, l'extrait de code (relâchement, 6 lignes) est simplifié : le dire à l'oral, les vrais noms sont `graph->adjacency` et `result->distances`.

## Texte oral

Version de référence, à dire avec ses mots (texte de Faustine).

*[Diapo 5 — Dijkstra]*

> Dijkstra part de la source à distance zéro. À chaque étape, il prend le nœud non traité le plus proche et le fige. On peut le figer parce que les poids sont positifs : tous les autres nœuds sont au moins aussi loin, donc aucun chemin trouvé plus tard ne sera plus court. C'est l'invariant de Dijkstra.
>
> *(Montrer le code.)* Ensuite, il relâche les arêtes : si passer par ce nœud raccourcit le chemin vers un voisin, on met à jour sa distance et on note d'où on vient. À la fin, on remonte ces « d'où on vient » pour retrouver le chemin.

*[Diapo 6 — Deux versions, et comment on sait que c'est juste]*

> On a deux versions. La première cherche le minimum en parcourant tout le tableau : V au carré. La deuxième utilise un tas binaire, qui donne le minimum en temps logarithmique : V plus E, fois log V. Quand une distance s'améliore, on réinsère le nœud et on ignore l'ancienne copie : c'est la lazy deletion.
>
> *(Montrer la courbe.)* Sur notre plus grande carte, le tas fait une requête en 0,29 milliseconde contre 16,7 : 57 fois plus rapide.
>
> Pour la correction, on compare à un oracle qui énumère tous les chemins, sur 100 petits graphes aléatoires : zéro écart. Toutes nos mesures sont des médianes de 5 répétitions, avec une graine fixe.

## À préparer

- [ ] Animation ou suite de 3 captures : Dijkstra sur le graphe jouet, étape par étape. Pas faite : à dérouler au tableau ou à l'oral si on n'a pas le temps.
- [x] Courbe B1 : `benchmarks/figures/b1_temps.png`, sur la diapo 6.
- [x] Extrait de code (7 lignes, diapo 5) : boucle de relâchement de `dijkstra_run`, noms simplifiés (`dist`, `prev`).

## À vérifier


## Transition

> Dijkstra explore dans toutes les directions. A étoile corrige ça.

