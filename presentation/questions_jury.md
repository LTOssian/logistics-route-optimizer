# Questions probables du prof

Chaque membre doit pouvoir répondre à toutes ces questions, pas seulement sur sa partie (contrainte du cours).

## Réponses en 30 secondes (fiche de Faustine)

| Question | Réponse courte |
|---|---|
| Pourquoi pas de poids négatifs ? | L'invariant « extrait = définitif » tombe : un chemin pourrait raccourcir après coup. Il faudrait Bellman-Ford. Nos poids sont des longueurs, toujours positives. |
| Pourquoi la lazy deletion ? | Un tas binaire ne sait pas retrouver un élément. On réinsère et on ignore les entrées périmées. Même ordre de grandeur : E log V. |
| Pourquoi Haversine est admissible ? | Une rue est au moins aussi longue que le vol d'oiseau entre ses extrémités, donc tout chemin aussi. Elle est même consistante, donc on ne rouvre jamais un nœud fermé. |
| A\* est-il toujours plus rapide ? | Non : à 500 m, il est un peu plus lent (2,7 contre 1,9 µs). Au pire, il explore autant que Dijkstra et calcule h en plus. |
| Pourquoi s'arrêter quand la cible sort du tas ? | À la découverte, un meilleur chemin peut encore exister. Quand elle sort, tous les autres sont au moins aussi loin. |
| Pourquoi avoir modifié des longueurs de rues ? | Des arrondis rendaient quelques rues plus courtes que le vol d'oiseau, de 1e-10 m. On les remonte d'au plus 1e-9 m pour garder A\* exact. |
| Pourquoi le graphe non orienté ? | Pour une matrice symétrique : 2-opt inverse un segment, et le gain ne se calcule en 4 distances que si l'aller égale le retour. |
| 2-opt donne-t-il l'optimum ? | Non, il s'arrête sur un minimum local. On mesure l'écart avec Held-Karp et berlin52. |
| Pourquoi Held-Karp seulement jusqu'à 15 points ? | Temps en N² · 2^N et mémoire en N · 2^N : au-delà, ça explose. |
| D'où vient l'économie de Clarke & Wright ? | On évite le retour i → dépôt et l'aller dépôt → j, et on ajoute i → j : s(i, j) = d(0,i) + d(0,j) − d(i,j). |
| Le nombre de camions est-il imposé ? | Non, on minimise la distance totale : le nombre de camions est un résultat. |
| Comment savez-vous que c'est juste ? | Oracle exhaustif pour Dijkstra, A\* égal à Dijkstra, Held-Karp et berlin52 pour le TSP, contrôle automatique des solutions CVRP, valgrind dans la CI. |
| Comment avez-vous mesuré ? | Même machine, compilation `-O2`, `CLOCK_MONOTONIC`, 5 répétitions et médiane, graine 42. |
| Résultats reproductibles ? | Graine 42, cartes gelées avec leur date, image Docker commune. |
| Pourquoi le C ? | Imposé par le sujet. On gère la mémoire nous-mêmes, et les temps mesurés ne sont pas brouillés par un runtime. |
| 1 588 nœuds dans la démo, mais 2 492 en moyenne dans les benchmarks ? | Ce n'est pas la même mesure : la démo est une seule requête (Bellecour → Part-Dieu), le benchmark est la moyenne de 100 paires tirées au hasard. |
| Les chiffres de la démo sont-ils dans les CSV ? | Non : la démo (12 et 30 clients sur R = 2 000 m) n'est pas une configuration du benchmark. Les chiffres sont reproductibles en relançant `./demo.sh`, avec la même graine. |

## Versions détaillées

## Plus court chemin

**Pourquoi Dijkstra ne marche pas avec des poids négatifs ?**
L'invariant « un nœud extrait a sa distance définitive » tombe : un chemin plus long en nombre d'arêtes pourrait devenir plus court plus tard. Il faudrait Bellman-Ford. Nos poids sont des longueurs, donc toujours positifs.

**Pourquoi la lazy deletion plutôt que decrease-key ?**
Un tas binaire simple ne sait pas retrouver un élément. Decrease-key demande de maintenir la position de chaque nœud dans le tas. Avec la lazy deletion, on réinsère et on ignore les entrées périmées au pop. Le tas peut contenir jusqu'à E entrées, ce qui donne `O(E log E) = O(E log V)` : même ordre de grandeur.

**Pourquoi Haversine est admissible ?**
La longueur d'une rue est calculée le long de sa géométrie sur la sphère. Elle est donc toujours au moins égale à la distance grand-cercle entre ses extrémités. Par inégalité triangulaire, tout chemin est au moins aussi long que le vol d'oiseau.

**Pourquoi s'arrêter au pop de la cible et pas à son insertion ?**
À l'insertion, on a un chemin vers la cible, mais pas forcément le meilleur. Au pop, tous les chemins restants ont un `f` supérieur ou égal, donc aucun ne peut être plus court.

**A\* est-il toujours plus rapide ?**
Non. Au pire cas, il explore autant que Dijkstra, par exemple si `h = 0` ou si le graphe force de grands détours. Il calcule aussi Haversine à chaque nœud, ce qui coûte.

## Données

**Pourquoi avez-vous modifié des longueurs de rues ?**
Pour garantir qu'A\* reste optimal, il faut que chaque rue soit au moins aussi longue que le vol d'oiseau. OSMnx calcule les longueurs avec la même formule que nous, mais les arrondis diffèrent : quelques rues tombaient sous le vol d'oiseau d'environ 1e-10 m. On les remonte au vol d'oiseau plus 1e-9 m, soit un millionième de millimètre. Au-delà de 1e-6 m, le script considère que c'est une erreur de données et s'arrête.

**Pourquoi si peu de nœuds (154 à 500 m) ?**
On prend le réseau « drive », ouvert aux voitures. Autour de Bellecour et sur la Presqu'île, beaucoup de rues sont piétonnes. Et OSMnx fusionne les points intermédiaires d'une rue : un nœud est un carrefour ou une impasse.

**Pourquoi un carré et pas un disque ?**
C'est la zone par défaut d'OSMnx (`dist_type="bbox"`), et ça ne change rien pour nous : on veut juste faire varier la taille avec un seul paramètre.

**Les sens uniques ?**
Ignorés : notre graphe est non orienté. C'était un choix pour simplifier (matrice symétrique, 2-opt classique). La structure C est orientée, donc il suffirait d'exporter chaque sens séparément.

**Si on relance votre script demain, on obtient la même chose ?**
Pas forcément : OpenStreetMap change tous les jours. C'est pour ça que les 4 jeux sont committés et gelés, avec la date et la version d'OSMnx dans `meta.txt`, et que le script refuse de les écraser sans `--force`.

## Tournées

**Pourquoi des heuristiques ?**
TSP et CVRP sont NP-difficiles : pas d'algorithme polynomial connu. Held-Karp est exact mais exponentiel, donc limité à 15 points chez nous : sa mémoire grandit en `N · 2^N`.

**2-opt donne-t-il l'optimum ?**
Non. Il s'arrête sur un minimum local : plus aucun échange de deux arêtes n'améliore, mais un changement plus grand le pourrait. On mesure l'écart sur les petites instances et sur berlin52.

**Pourquoi le graphe non orienté ?**
Pour avoir une matrice symétrique. 2-opt inverse un segment de la tournée : avec une matrice asymétrique, il faudrait recalculer tout le segment pour chaque échange. C'est une simplification, citée dans les limites.

**D'où vient l'idée des économies de Clarke & Wright ?**
Servir `i` puis `j` dans la même tournée évite le retour `i → 0` et l'aller `0 → j`, et ajoute le trajet `i → j`. On fusionne d'abord les paires qui économisent le plus.

## Méthode

**Comment vous savez que votre code est juste ?**
Tests unitaires par module, oracle exhaustif pour Dijkstra, même distance pour A\* et Dijkstra (à 1e-9 près), Held-Karp pour le TSP, contrôles de faisabilité pour le CVRP. `make test` passe, et valgrind ne signale pas de fuite.

**Pourquoi C ?**
C'est imposé par le sujet. Ça nous oblige à gérer la mémoire et les structures nous-mêmes, et les temps mesurés ne sont pas brouillés par un runtime.

**Les résultats sont-ils reproductibles ?**
Graine fixe, date d'extraction OSM et version d'OSMnx notées, environnement documenté, script de données versionné.

**Qu'apporteraient les Contraction Hierarchies ?**
Un prétraitement qui ajoute des raccourcis. Ensuite, chaque requête explore quelques centaines de nœuds au lieu de milliers. C'est utile quand on fait beaucoup de requêtes sur la même carte, comme pour la matrice de distances.
