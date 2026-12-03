# 8. Conclusion et limites

Orateur : à définir — 1 min · Vocabulaire : [[glossaire]]

## Message clé

On a une chaîne complète, testée et mesurée. Ses limites sont connues et on sait ce qu'on ferait ensuite.

## Diapos

**Diapo 14 — Bilan : le compromis qualité / temps**

- Ce qui marche : plus court chemin exact (Dijkstra, A\*), matrice, TSP, CVRP sur une vraie ville.
- Figure : qualité (écart à l'optimum) en fonction du temps, pour NN, NN + 2-opt, C&W, C&W + Or-opt.
- Ce qu'on a appris : la structure de données change l'ordre de grandeur, une bonne heuristique garde l'optimalité, une amélioration locale gagne beaucoup pour presque rien : −10 % de longueur pour 3,4 µs de plus avec le 2-opt sur berlin52. Sur la vraie carte, c'est la matrice qui coûte : 63 ms pour 200 clients, contre 0,15 ms pour la tournée TSP.

**Diapo 15 — Limites et suites**

- On ignore les sens uniques (graphe non orienté) et on optimise la distance, pas le temps.
- Les demandes sont synthétiques et il n'y a pas de fenêtres horaires.
- 2-opt et Or-opt s'arrêtent sur un minimum local.
- Suites possibles : Contraction Hierarchies pour accélérer les requêtes (Geisberger et al., 2008), temps de trajet avec les vitesses OSM, recuit simulé pour sortir des minima locaux.

**Diapo 16 — Merci, questions**

- Lien du dépôt.

## Texte oral

Version de référence, à dire avec ses mots (texte de Faustine).

*[Diapo 14 — Bilan : le compromis qualité / temps]*

> On a une chaîne complète, de la carte jusqu'aux tournées, testée et mesurée. Trois leçons : la structure de données change l'ordre de grandeur, une heuristique admissible accélère sans rien perdre, et une amélioration locale gagne beaucoup pour presque rien. *(Montrer la figure.)* Sur la vraie carte, c'est la matrice qui coûte : 63 millisecondes pour 200 clients, contre 0,15 pour la tournée.

*[Diapo 15 — Limites et suites]*

> Nos limites : pas de sens uniques, la distance plutôt que le temps, des demandes simulées, et des minima locaux. Pour aller plus loin : les Contraction Hierarchies des GPS actuels, et le recuit simulé.

*[Diapo 16 — Merci]*

> Merci. On est prêts pour vos questions.

