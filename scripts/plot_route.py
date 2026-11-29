"""Trace sur la carte ce que lro exporte avec --export.

Chaque --panel donne un fichier d'export, les couches à tracer et un titre.
Les titres peuvent contenir {atteints} (nombre de nœuds atteints) et
{longueur} (longueur en km des tournées tracées). Plusieurs panneaux sont mis
côte à côte, avec la même emprise.

Exemple (depuis la racine, dans Docker) :
  python scripts/plot_route.py --graph data/osm/lyon_2000 \\
      --panel build/t.csv clients,nn "Plus proche voisin : {longueur} km" \\
      --panel build/t.csv clients,2opt "Après 2-opt : {longueur} km" \\
      --out figures/tsp.png
"""

import argparse
import csv
import math
import os
from collections import defaultdict

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.collections import LineCollection
import networkx as nx

# Palette catégorielle validée (contraste et daltonisme), dans cet ordre fixe.
SERIES = ["#2a78d6", "#eb6834", "#1baf7a", "#eda100",
          "#e87ba4", "#008300", "#6250d6", "#e34948"]
TEXT, ROADS, SURFACE = "#0b0b0b", "#c9c8c2", "#fcfcfb"


def load_graph(folder):
    coords = {}
    with open(os.path.join(folder, "nodes.csv")) as f:
        for row in csv.DictReader(f):
            coords[int(row["id"])] = (float(row["lon"]), float(row["lat"]))
    graph = nx.Graph()
    with open(os.path.join(folder, "edges.csv")) as f:
        lines = f.read().splitlines()[3:]  # après les 3 lignes d'en-tête
    for line in lines:
        u, v, w = line.split(",")
        graph.add_edge(int(u), int(v), weight=float(w))
    return coords, graph


def load_export(path):
    layers = defaultdict(list)
    with open(path) as f:
        for row in csv.DictReader(f):
            layers[row["couche"]].append((int(row["ordre"]), int(row["noeud"])))
    return {name: [n for _, n in sorted(rows)] for name, rows in layers.items()}


def wanted(layers, spec):
    """« clients,tournee_* » : couches demandées, dans l'ordre des tournées."""
    names = []
    for part in spec.split(","):
        if part.endswith("*"):
            names += sorted((n for n in layers if n.startswith(part[:-1])),
                            key=lambda n: int(n.rsplit("_", 1)[1]))
        elif part in layers:
            names.append(part)
    return names


def road(graph, a, b):
    """Plus court chemin par les rues entre deux clients consécutifs."""
    return nx.shortest_path(graph, a, b, weight="weight")


def tour_length_km(graph, nodes):
    return sum(nx.shortest_path_length(graph, a, b, weight="weight")
               for a, b in zip(nodes, nodes[1:])) / 1000.0


def draw_panel(ax, coords, graph, layers, names, title, extent):
    segments = [(coords[u], coords[v]) for u, v in graph.edges()]
    ax.add_collection(LineCollection(segments, colors=ROADS, linewidths=0.5,
                                     zorder=1))
    total_km = 0.0
    route_colors = iter(SERIES)  # ordre fixe de la palette
    for name in names:
        nodes = layers[name]
        if name == "atteints":
            xs, ys = zip(*(coords[n] for n in nodes))
            ax.scatter(xs, ys, s=4, color=SERIES[0], alpha=0.5, linewidths=0,
                       zorder=2, label=f"nœuds atteints ({len(nodes)})")
        elif name == "clients":
            xs, ys = zip(*(coords[n] for n in nodes[1:]))
            ax.scatter(xs, ys, s=36, color=TEXT, edgecolors=SURFACE,
                       linewidths=1.5, zorder=5, label="clients")
            x, y = coords[nodes[0]]
            ax.scatter([x], [y], s=110, marker="s", color=TEXT,
                       edgecolors=SURFACE, linewidths=2, zorder=6, label="dépôt")
        else:
            if name == "chemin":
                path, color, label = nodes, SERIES[1], "plus court chemin"
            else:
                # tournée : on ferme la boucle et on suit les rues
                stops = nodes if nodes[0] == nodes[-1] else nodes + nodes[:1]
                path = [stops[0]]
                for a, b in zip(stops, stops[1:]):
                    path += road(graph, a, b)[1:]
                total_km += tour_length_km(graph, stops)
                multi = name.startswith("tournee_")
                color = next(route_colors) if multi else SERIES[1]
                label = f"tournée {name.rsplit('_', 1)[1]}" if multi else "tournée"
            xs, ys = zip(*(coords[n] for n in path))
            ax.plot(xs, ys, color=color, linewidth=2.2, solid_capstyle="round",
                    zorder=4, label=label)
    reached = len(layers.get("atteints", []))
    ax.set_title(title.format(atteints=f"{reached:,}".replace(",", " "),
                              longueur=f"{total_km:.1f}".replace(".", ",")),
                 color=TEXT, fontsize=13)
    (x0, x1), (y0, y1) = extent
    ax.set_xlim(x0, x1)
    ax.set_ylim(y0, y1)
    # degrés de longitude plus courts que ceux de latitude à Lyon
    ax.set_aspect(1 / math.cos(math.radians((y0 + y1) / 2)))
    ax.set_xticks([])
    ax.set_yticks([])
    for spine in ax.spines.values():
        spine.set_visible(False)
    ax.legend(loc="lower left", fontsize=9, frameon=True, facecolor=SURFACE,
              edgecolor=ROADS)


def extent_of(coords, layers_list, margin=0.15):
    """Emprise commune : les nœuds de toutes les couches tracées, plus une marge."""
    xs, ys = [], []
    for layers, names in layers_list:
        for name in names:
            for n in layers[name]:
                xs.append(coords[n][0])
                ys.append(coords[n][1])
    dx, dy = max(xs) - min(xs), max(ys) - min(ys)
    return ((min(xs) - margin * dx, max(xs) + margin * dx),
            (min(ys) - margin * dy, max(ys) + margin * dy))


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--graph", required=True, help="dossier lyon_<R>")
    parser.add_argument("--panel", nargs=3, action="append", required=True,
                        metavar=("EXPORT", "COUCHES", "TITRE"))
    parser.add_argument("--out", required=True)
    args = parser.parse_args()

    coords, graph = load_graph(args.graph)
    panels = []
    for path, spec, title in args.panel:
        layers = load_export(path)
        panels.append((layers, wanted(layers, spec), title))
    extent = extent_of(coords, [(layers, names) for layers, names, _ in panels])

    fig, axes = plt.subplots(1, len(panels), figsize=(6.4 * len(panels), 6.4),
                             squeeze=False)
    fig.patch.set_facecolor(SURFACE)
    for ax, (layers, names, title) in zip(axes[0], panels):
        ax.set_facecolor(SURFACE)
        draw_panel(ax, coords, graph, layers, names, title, extent)
    fig.tight_layout()
    os.makedirs(os.path.dirname(args.out) or ".", exist_ok=True)
    fig.savefig(args.out, dpi=150)
    print(f"figure dans {args.out}")


if __name__ == "__main__":
    main()
