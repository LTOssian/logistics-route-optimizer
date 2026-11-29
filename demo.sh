#!/bin/sh
# Démo de la soutenance : les commandes exactes, dans l'ordre.
#
#   ./demo.sh                 pause avant chaque étape (Entrée pour continuer)
#   DEMO_PAUSE=0 ./demo.sh    sans pause, pour enregistrer la vidéo de secours
#
# Tout passe par l'image Docker du projet : mêmes binaires et mêmes tirages
# (graine 42) que dans les benchmarks. Si docker compose ne marche pas sur le
# poste, remplacer la commande de lancement :
#   LRO_RUN="docker run --rm -v $PWD:/work -w /work lro-dev:2" ./demo.sh
set -e
cd "$(dirname "$0")"

RUN=${LRO_RUN:-docker compose run --rm dev}
BELLECOUR=285 # nœud le plus proche de la place Bellecour (dépôt), lyon_4000
PART_DIEU=5135 # nœud le plus proche de la gare Part-Dieu, lyon_4000

step() {
  title=$1
  shift
  printf '\n== %s\n$ lro %s\n' "$title" "$*"
  if [ "${DEMO_PAUSE:-1}" = 1 ]; then
    printf '(Entrée) '
    read -r _
  fi
  # les chemins et les tournées sont longs : on coupe à la largeur de l'écran
  $RUN ./build/lro "$@" | cut -c1-110
}

$RUN make -s build/lro

step "Plus court chemin Bellecour -> Part-Dieu, Dijkstra arrete a la cible" \
  path data/osm/lyon_4000/edges.csv $BELLECOUR $PART_DIEU
step "Meme requete avec A* : meme distance, moins de noeuds" \
  path data/osm/lyon_4000/edges.csv $BELLECOUR $PART_DIEU \
  --astar data/osm/lyon_4000/nodes.csv
step "Tournee d'un vehicule, 12 clients : NN, 2-opt et optimum exact" \
  tsp data/osm/lyon_2000 --points 12 --seed 42
step "Plusieurs vehicules de capacite 60, 30 clients" \
  cvrp data/osm/lyon_2000 --points 30 --capacity 60 --seed 42
