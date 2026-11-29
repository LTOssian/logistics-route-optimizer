#!/bin/sh
# Régénère les cartes des diapos dans figures/ (lro --export puis plot_route.py).
# À lancer dans Docker, depuis n'importe quel dossier :
#   docker compose run --rm dev sh scripts/figures.sh
set -e
cd "$(dirname "$0")/.."

make -s build/lro
mkdir -p figures build/export
E=build/export
L=./build/lro

# mêmes requêtes que demo.sh : Bellecour (285) -> gare Part-Dieu (5135)
$L path data/osm/lyon_4000/edges.csv 285 5135 --export $E/dijkstra.csv >/dev/null
$L path data/osm/lyon_4000/edges.csv 285 5135 \
  --astar data/osm/lyon_4000/nodes.csv --export $E/astar.csv >/dev/null
python scripts/plot_route.py --graph data/osm/lyon_4000 \
  --panel $E/dijkstra.csv traites,chemin "Dijkstra : {traites} nœuds traités" \
  --panel $E/astar.csv traites,chemin "A* : {traites} nœuds traités" \
  --out figures/noeuds_explores.png

$L tsp data/osm/lyon_2000 --points 12 --seed 42 --export $E/tsp.csv >/dev/null
python scripts/plot_route.py --graph data/osm/lyon_2000 \
  --panel $E/tsp.csv clients,nn "Plus proche voisin : {longueur} km" \
  --panel $E/tsp.csv clients,2opt "Après 2-opt : {longueur} km" \
  --out figures/tsp_nn_2opt.png

$L cvrp data/osm/lyon_2000 --points 30 --capacity 60 --seed 42 \
  --export $E/cvrp.csv >/dev/null
python scripts/plot_route.py --graph data/osm/lyon_2000 \
  --panel $E/cvrp.csv "clients,tournee_*" "Clarke & Wright + Or-opt, capacité 60 : {longueur} km" \
  --out figures/cvrp.png
python scripts/plot_route.py --graph data/osm/lyon_2000 \
  --panel $E/cvrp.csv clients "Dépôt (Bellecour) et 30 clients tirés au hasard" \
  --out figures/zone_clients.png
python scripts/schemas.py
