#!/bin/sh
# Lance les benchmarks, trace les figures et note l'environnement.
# À lancer depuis la racine du dépôt, dans Docker :
#   docker compose run --rm -e HOST_CPU="<processeur>" dev sh benchmarks/run.sh
set -e
cd "$(dirname "$0")/.."

make build/bench
mkdir -p benchmarks/results benchmarks/figures
./build/bench
python benchmarks/plot.py

meta=data/osm/lyon_4000/meta.txt
cat > benchmarks/ENV.md <<EOF
# Environnement des mesures

Généré par \`benchmarks/run.sh\` le $(date -u +%Y-%m-%d) (UTC).

| | |
|---|---|
| Machine hôte | ${HOST_CPU:-non renseigné (variable HOST_CPU)} |
| Système (conteneur) | $(. /etc/os-release && echo "$PRETTY_NAME"), $(uname -srm) |
| Cœurs visibles | $(nproc) |
| Compilateur | $(gcc --version | head -n 1) |
| Options | \`$(grep '^BENCH_CFLAGS' Makefile | cut -d= -f2- | sed 's/^ *//')\` |
| Commit | ${GIT_COMMIT:-$(git rev-parse --short HEAD 2>/dev/null || echo inconnu)} |
| Répétitions | 5, médiane, \`CLOCK_MONOTONIC\` |
| Graine | 42 |
| Données OSM | $(grep '^run_at=' $meta | cut -d= -f2), OSMnx $(grep '^osmnx_version=' $meta | cut -d= -f2) |
EOF
echo "environnement dans benchmarks/ENV.md"
