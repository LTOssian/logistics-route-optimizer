# 3. Dijkstra

Orateur : à définir — 2 min · Vocabulaire : [[glossaire]]

## Message clé

Dijkstra donne le plus court chemin exact quand les poids sont positifs. La structure de données qui choisit le prochain nœud fait toute la différence de performance.

## Diapos

**Diapo 5 — Dijkstra pas à pas**

- À chaque étape : figer le nœud non traité le plus proche, puis relâcher ses arêtes.
- Invariant : un nœud figé a sa distance définitive, car les poids sont ≥ 0.
- Figure `figures/dijkstra_pas_a_pas.png` sur le graphe jouet du CLRS (s, t, x, y, z) : on fige s à 0, puis y à 5 et t passe de 10 à 8, puis l'ordre complet s → y → z → t → x avec l'arbre des plus courts chemins.

**Diapo 6 — Le cœur du code**

- La boucle principale de `dijkstra_run` (`src/dijkstra.c`), 15 lignes commentées : sortir le plus proche du tas, ignorer une vieille copie (lazy deletion), figer, s'arrêter à la cible, relâcher et réinsérer.
- Simplifié pour la diapo : noms raccourcis (`dist`, `prev`, `g`) et une seule cible. Le vrai code s'arrête quand toutes ses cibles sont figées (`--remaining == 0`), ce qui sert aussi à la matrice.

**Diapo 7 — Deux versions, et comment on sait que c'est juste**

| Version | Choix du minimum | Complexité |
|---|---|---|
| V1 | parcours du tableau | `O(V²)` |
| V2 | tas binaire, lazy deletion | `O((V + E) log V)` |

- Graphe routier creux : E ≈ 3 × V arêtes orientées (chaque nœud a environ 3 voisins ; à 4000 m, 16 256 arêtes pour 5 344 nœuds), donc V2 gagne largement quand V grandit.
- Lazy deletion : on ne met pas à jour une clé dans le tas, on réinsère et on ignore les entrées périmées au pop.
- Courbe V1 vs V2 en fonction de V (benchmark B1, `benchmarks/figures/b1_temps.png`) : sur 5 344 nœuds, 16,7 ms par requête en V1 contre 0,29 ms avec le tas, 57 fois plus rapide.
- Correction : graphe jouet du CLRS aux distances connues, oracle exhaustif sur ≤ 8 nœuds, cas limites (inatteignable, source invalide, source = cible). Ne garder sur la diapo que ce qui est réellement testé le jour J.

## Texte oral

Version de référence, à dire avec ses mots (texte de Faustine).

*[Diapo 5 — Dijkstra pas à pas]*

> Dijkstra part de la source à distance zéro. À chaque étape, il prend le nœud non traité le plus proche et le fige. On peut le figer parce que les poids sont positifs : tous les autres nœuds sont au moins aussi loin, donc aucun chemin trouvé plus tard ne sera plus court. C'est l'invariant de Dijkstra.
>
> *(Montrer la figure.)* Sur ce petit graphe : on fige s à 0, ses voisins t et y passent à 10 et 5. Le plus proche, c'est y : on le fige à 5, et en passant par y, t descend de 10 à 8. On continue : z à 7, t à 8, x à 9. Les flèches orange forment l'arbre des plus courts chemins.

*[Diapo 6 — Le cœur du code]*

> *(Montrer le code.)* Le tas nous donne le nœud le plus proche. S'il est déjà figé, c'est une vieille copie : on l'ignore. Sinon on le fige, et si c'est la cible, on s'arrête. Ensuite on relâche ses arêtes : si passer par lui raccourcit le chemin vers un voisin, on met à jour sa distance, on note d'où on vient, et on remet le voisin dans le tas. À la fin, on remonte ces « d'où on vient » pour retrouver le chemin.

*[Diapo 7 — Deux versions, et comment on sait que c'est juste]*

> On a deux versions. La première cherche le minimum en parcourant tout le tableau : V au carré. La deuxième utilise un tas binaire, qui donne le minimum en temps logarithmique : V plus E, fois log V. Quand une distance s'améliore, on réinsère le nœud et on ignore l'ancienne copie : c'est la lazy deletion.
>
> *(Montrer la courbe.)* Sur notre plus grande carte, le tas fait une requête en 0,29 milliseconde contre 16,7 : 57 fois plus rapide.
>
> Pour la correction, on compare à un oracle qui énumère tous les chemins, sur 100 petits graphes aléatoires : zéro écart. Toutes nos mesures sont des médianes de 5 répétitions, avec une graine fixe.

## À préparer

- [x] Dijkstra pas à pas sur le graphe jouet : `figures/dijkstra_pas_a_pas.png` (diapo 5), 3 panneaux, vérifiés contre `toy1.expected`.
- [x] Courbe B1 : `benchmarks/figures/b1_temps.png`, sur la diapo 7.
- [x] Cœur du code (diapo 6) : boucle principale de `dijkstra_run`, simplifiée (noms courts, une seule cible).

## À vérifier


## Transition

> Dijkstra explore dans toutes les directions. A étoile corrige ça.

