"""Trace les figures des diapos à partir de benchmarks/results/*.csv.

Usage (depuis la racine, dans Docker) : python benchmarks/plot.py
"""

import csv
import os

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
import matplotlib.ticker

RESULTS = "benchmarks/results"
FIGURES = "benchmarks/figures"

# Palette catégorielle validée (contraste et daltonisme), dans cet ordre fixe.
BLUE, ORANGE, AQUA, YELLOW = "#2a78d6", "#eb6834", "#1baf7a", "#eda100"
TEXT, MUTED, GRID = "#0b0b0b", "#52514e", "#e4e3df"
MARKERS = ["o", "s", "^", "D"]

plt.rcParams.update({
    "font.size": 16,
    "axes.edgecolor": MUTED,
    "axes.labelcolor": TEXT,
    "axes.spines.top": False,
    "axes.spines.right": False,
    "axes.grid": True,
    "grid.color": GRID,
    "grid.linewidth": 1,
    "xtick.color": MUTED,
    "ytick.color": MUTED,
    "lines.linewidth": 2,
    "lines.markersize": 8,
    "legend.frameon": False,
    "figure.facecolor": "#fcfcfb",
    "axes.facecolor": "#fcfcfb",
})


def read(name):
    with open(os.path.join(RESULTS, name)) as f:
        return list(csv.DictReader(f))


def comma(value, decimals=1):
    """Virgule décimale française : 19.07 -> « 19,1 »."""
    return f"{value:.{decimals}f}".replace(".", ",")


# graduations des axes linéaires avec la virgule décimale
FRENCH_TICKS = matplotlib.ticker.FuncFormatter(lambda v, _: f"{v:g}".replace(".", ","))


def save(fig, name):
    fig.tight_layout()
    fig.savefig(os.path.join(FIGURES, name), dpi=150)
    plt.close(fig)


def label_end(ax, x, y, text):
    """Étiquette en bout de courbe, en couleur de texte (pas celle de la série)."""
    ax.annotate(text, (x, y), xytext=(6, 0), textcoords="offset points",
                va="center", color=TEXT, fontsize=14)


def b1_time():
    rows = read("b1_plus_court_chemin.csv")
    series = [("dijkstra_v1", "Dijkstra V1, O(V²)"),
              ("dijkstra_tas", "Dijkstra avec tas"),
              ("dijkstra_query", "Dijkstra arrêté à la cible"),
              ("astar", "A*")]
    fig, ax = plt.subplots(figsize=(8, 4.5))
    for k, (algo, label) in enumerate(series):
        points = [(int(r["noeuds"]), float(r["temps_ms_par_requete"]))
                  for r in rows if r["algo"] == algo]
        xs, ys = zip(*points)
        # A* et Dijkstra arrêté se superposent à R = 1000 : marqueurs de tailles
        # différentes, le plus grand dessiné en dessous
        ax.plot(xs, ys, marker=MARKERS[k], color=[BLUE, ORANGE, AQUA, YELLOW][k],
                markersize=11 if algo == "dijkstra_query" else 8,
                zorder=2 if algo == "dijkstra_query" else 3, label=label)
        label_end(ax, xs[-1], ys[-1], label)
    ax.set_xscale("log")
    ax.set_yscale("log")
    ax.set_xlabel("nœuds du graphe (Lyon, R = 500 à 4000 m)")
    ax.set_ylabel("temps par requête (ms)")
    ax.legend(loc="upper left", fontsize=12)
    ax.set_xlim(right=ax.get_xlim()[1] * 4)  # place pour les étiquettes
    save(fig, "b1_temps.png")


def b1_settled():
    rows = read("b1_plus_court_chemin.csv")
    fig, ax = plt.subplots(figsize=(8, 4.5))
    for k, (algo, label, color) in enumerate([
            ("dijkstra_query", "Dijkstra arrêté à la cible", AQUA),
            ("astar", "A*", YELLOW)]):
        points = [(int(r["noeuds"]), float(r["settled_moyen"]))
                  for r in rows if r["algo"] == algo]
        xs, ys = zip(*points)
        ax.plot(xs, ys, marker=MARKERS[k + 2], color=color, label=label)
        label_end(ax, xs[-1], ys[-1], label)
    ax.set_xlabel("nœuds du graphe")
    ax.set_ylabel("nœuds traités par requête (moyenne)")
    ax.legend(loc="upper left", fontsize=12)
    ax.set_xlim(0, max(xs) * 1.3)
    save(fig, "b1_noeuds_traites.png")


def b2_matrix():
    rows = read("b2_matrice.csv")
    nodes = next(r["noeuds"] for r in read("b1_plus_court_chemin.csv")
                 if r["R"] == "4000")
    xs = [int(r["clients"]) for r in rows]
    ys = [float(r["temps_ms"]) for r in rows]
    fig, ax = plt.subplots(figsize=(8, 4.5))
    ax.plot(xs, ys, marker="o", color=BLUE)
    label_end(ax, xs[-1], ys[-1], f"{ys[-1]:.0f} ms")
    ax.set_xlabel(f"clients N (lyon_4000, {nodes} nœuds)")
    ax.set_ylabel("temps de la matrice (ms)")
    ax.set_ylim(bottom=0)
    save(fig, "b2_matrice.png")


def tradeoff():
    """Écart à l'optimum en fonction du temps : constructive puis amélioration."""
    tsp = {r["methode"]: r for r in read("b3_tsp.csv") if r["instance"] == "berlin52"}
    vrp = {r["methode"]: r for r in read("b4_cvrp.csv") if r["instance"] == "A-n32-k5"}
    fig, ax = plt.subplots(figsize=(8, 4.5))
    pairs = [(tsp, ["nn", "nn_2opt"], ["plus proche voisin", "+ 2-opt"],
              "TSP (berlin52)", BLUE, "o"),
             (vrp, ["clarke_wright", "cw_oropt"], ["Clarke & Wright", "+ Or-opt"],
              "CVRP (A-n32-k5)", ORANGE, "s")]
    all_x = []
    for data, keys, names, label, color, marker in pairs:
        xs = [float(data[k]["temps_us"]) for k in keys]
        ys = [float(data[k]["ecart_pct"]) for k in keys]
        all_x += xs
        ax.plot(xs, ys, marker=marker, color=color, label=label)
        for x, y, name in zip(xs, ys, names):
            ax.annotate(f"{name}\n{comma(y)} %", (x, y), xytext=(8, 4),
                        textcoords="offset points", color=TEXT, fontsize=14)
    ax.set_xscale("log")
    ax.xaxis.set_major_formatter(matplotlib.ticker.FuncFormatter(
        lambda v, _: f"{v:g}"))
    ax.set_xlim(min(all_x) / 2, max(all_x) * 3)  # place pour les étiquettes
    ax.set_xlabel("temps de calcul (µs, échelle log)")
    ax.set_ylabel("écart à l'optimum publié (%)")
    ax.yaxis.set_major_formatter(FRENCH_TICKS)
    ax.set_ylim(bottom=0)
    ax.legend(loc="upper right")
    save(fig, "compromis.png")


def main():
    os.makedirs(FIGURES, exist_ok=True)
    b1_time()
    b1_settled()
    b2_matrix()
    tradeoff()
    print(f"figures dans {FIGURES}/")


if __name__ == "__main__":
    main()
