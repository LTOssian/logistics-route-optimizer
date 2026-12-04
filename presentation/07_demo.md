# 7. Démo live

Orateur : à définir — 1 min 30 · Vocabulaire : [[glossaire]]

## Message clé

L'outil fonctionne de bout en bout sur la vraie carte de Lyon, en quelques millisecondes.

## Diapo

**Diapo 14 — Démo** : une diapo de transition, puis on passe au terminal. Compter 15 secondes pour basculer.

## Script (à répéter tel quel)

Terminal ouvert à la racine du dépôt, police grande. Tout passe par `./demo.sh` (sur `main`), qui lance chaque commande dans l'image Docker et fait une pause avant chaque étape. Le binaire est un exécutable Linux, et la même image garantit les mêmes points tirés avec la graine 42 que dans les benchmarks.

```sh
./demo.sh                 # Entrée pour passer à l'étape suivante
DEMO_PAUSE=0 ./demo.sh    # d'une traite, pour enregistrer la vidéo de secours
```

Les quatre étapes :

| Étape | Commande | Sortie attendue |
|---|---|---|
| 1 | `lro path data/osm/lyon_4000/edges.csv 285 5135` | Bellecour → gare Part-Dieu : 2 453,35 m, 1 588 nœuds traités |
| 2 | même requête avec `--astar data/osm/lyon_4000/nodes.csv` | même distance, 272 nœuds traités |
| 3 | `lro tsp data/osm/lyon_2000 --points 12 --seed 42` | NN 22 138 m, 2-opt 17 799 m, optimum 17 203 m (écart 3,5 %) |
| 4 | `lro cvrp data/osm/lyon_2000 --points 30 --capacity 60 --seed 42` | C&W 33 957 m, Or-opt 33 611 m, 4 véhicules |

Les nœuds 285 et 5135 sont les plus proches de la place Bellecour et de la gare Part-Dieu dans `lyon_4000`. Les temps affichés sont une seule mesure : ils changent un peu d'une exécution à l'autre (quelques dixièmes de milliseconde pour le chemin, quelques millisecondes pour la matrice). Les chiffres des diapos viennent des benchmarks, pas de la démo.

## Ce qu'on dit pendant la démo

Basculer sur le terminal, déjà ouvert à la racine du dépôt, police agrandie. Lancer `./demo.sh`, puis Entrée avant chaque étape.

*Étape 1 — Dijkstra, Bellecour → gare Part-Dieu*

> De Bellecour à la gare Part-Dieu : Dijkstra trouve 2 453 mètres, en traitant environ 1 600 nœuds.

*Étape 2 — même requête avec A\**

> Avec A étoile : même distance, mais moins de 300 nœuds. Six fois moins.

*Étape 3 — TSP, 12 clients*

> 12 livraisons : le plus proche voisin fait 22 kilomètres, 2-opt 17,8, et l'optimum exact 17,2. On est à 3,5 %.

*Étape 4 — CVRP, 30 clients*

> 30 livraisons, camions de capacité 60 : 33,6 kilomètres en 4 tournées, calculées en quelques millisecondes.

Revenir aux diapos. Si la démo plante : ne pas chercher à corriger, dire « on passe à la vidéo de la démo » et lancer la vidéo de secours.

## Plan B

- Une vidéo de la démo (enregistrement d'écran) sur le poste et sur une clé USB.
- Des captures des sorties dans les diapos annexes.
- Si la démo plante, on passe directement à la vidéo sans chercher à corriger en direct.

## Checklist le jour J

- [ ] Données `data/osm/lyon_2000` présentes (versionnées, jamais régénérées après le gel du code).
- [ ] `docker compose run --rm dev sh -c 'make clean && make'` sans warning.
- [ ] `./demo.sh` testé sur le poste de démo (`DEMO_PAUSE=0 ./demo.sh` en une fois).
- [ ] Vidéo du plan B testée.
- [ ] Pas besoin d'internet pendant la démo : l'image Docker est déjà construite.
- [ ] Ne jamais supprimer `build/` depuis le Mac (Finder ou `rm`) : avec Docker sur Mac, le conteneur garde une vue périmée du dossier et `demo.sh` ne trouve plus `build/lro`. Pour nettoyer : `docker compose run --rm dev make clean`. Si ça arrive quand même, relancer Docker (OrbStack) puis `./demo.sh` (constaté à la répétition générale du 04/12).
