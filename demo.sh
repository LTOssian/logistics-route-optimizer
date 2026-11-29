#!/bin/sh
# Démo de la soutenance : les commandes exactes, dans l'ordre.
#
#   ./demo.sh                 pause avant chaque étape (Entrée pour continuer)
#   DEMO_PAUSE=0 ./demo.sh    sans pause, pour enregistrer la vidéo de secours
#
# Chaque commande tourne dans l'image Docker du projet (lro-dev:2), déjà
# construite : pas besoin d'internet pendant la démo. Avant la soutenance :
#   docker compose build && docker compose run --rm dev make
set -e
cd "$(dirname "$0")"

IMAGE=lro-dev:2
BELLECOUR=285 # nœud le plus proche de la place Bellecour (dépôt), lyon_4000
PART_DIEU=5135 # nœud le plus proche de la gare Part-Dieu, lyon_4000

if ! command -v docker >/dev/null 2>&1; then
  echo "erreur : docker introuvable, lancer la video de secours" >&2
  exit 1
fi
if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
  echo "erreur : image $IMAGE absente, lancer d'abord : docker compose build" >&2
  exit 1
fi
# docker run plutôt que docker compose run : compose reconstruirait l'image à
# chaque appel (pull_policy: build), ce qui demande le réseau.
RUN="docker run --rm -u $(id -u):$(id -g) -v $(pwd):/work -w /work $IMAGE"

step() {
  title=$1
  shift
  printf '\n== %s\n$ lro %s\n' "$title" "$*"
  if [ "${DEMO_PAUSE:-1}" = 1 ]; then
    printf '(Entree) '
    read -r _ || true
  fi
  # pas de pipe : un échec de lro doit arrêter la démo, pas passer inaperçu
  if ! $RUN ./build/lro "$@"; then
    echo "ECHEC de l'etape : passer a la video de secours" >&2
    exit 1
  fi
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
