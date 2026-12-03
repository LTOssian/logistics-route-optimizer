"""Schémas des diapos : Dijkstra pas à pas, un échange 2-opt et une économie de
Clarke & Wright.

Usage (depuis la racine, dans Docker) : python scripts/schemas.py
"""

import os

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

BLUE, ORANGE, AQUA = "#2a78d6", "#eb6834", "#1baf7a"
TEXT, MUTED, SURFACE = "#0b0b0b", "#52514e", "#fcfcfb"


def setup(ax, title):
    ax.set_title(title, color=TEXT, fontsize=18)
    ax.set_aspect("equal")
    ax.axis("off")


def point(ax, xy, label, depot=False):
    ax.scatter(*xy, s=160 if depot else 90, marker="s" if depot else "o",
               color=TEXT, edgecolors=SURFACE, linewidths=2, zorder=5)
    ax.annotate(label, xy, xytext=(8, 8), textcoords="offset points",
                color=TEXT, fontsize=18)


def edge(ax, a, b, color=MUTED, width=2.0):
    ax.plot([a[0], b[0]], [a[1], b[1]], color=color, linewidth=width,
            solid_capstyle="round", zorder=2)


def two_opt(path):
    # six villes ; la tournée a-b-e-d-c-f croise (b, e) et (c, f)
    p = {"a": (0, 1), "b": (1, 2), "c": (3, 2), "d": (4, 1), "e": (3, 0),
         "f": (1, 0)}
    fig, axes = plt.subplots(1, 2, figsize=(10, 4.2))
    fig.patch.set_facecolor(SURFACE)
    before = ["a", "b", "e", "d", "c", "f", "a"]
    after = ["a", "b", "c", "d", "e", "f", "a"]  # segment e..c retourné
    for ax, tour, title, changed, color in [
            (axes[0], before, "Avant : deux arêtes croisées",
             {("b", "e"), ("c", "f")}, ORANGE),
            (axes[1], after, "Après : segment retourné",
             {("b", "c"), ("e", "f")}, AQUA)]:
        setup(ax, title)
        for u, v in zip(tour, tour[1:]):
            key = (u, v) if (u, v) in changed else (v, u)
            highlighted = key in changed
            edge(ax, p[u], p[v], color if highlighted else MUTED,
                 3.0 if highlighted else 2.0)
        for name, xy in p.items():
            point(ax, xy, name)
        ax.set_xlim(-0.5, 4.6)
        ax.set_ylim(-0.5, 2.7)  # place pour les étiquettes sous le titre
    fig.tight_layout()
    fig.savefig(path, dpi=150)
    plt.close(fig)


def savings(path):
    depot, i, j = (0, 0), (3, 2), (4, 0.6)
    fig, axes = plt.subplots(1, 2, figsize=(10, 4.2))
    fig.patch.set_facecolor(SURFACE)
    setup(axes[0], "Deux allers-retours")
    for c in (i, j):
        edge(axes[0], depot, c, BLUE)
    setup(axes[1], "Une tournée : on gagne s(i, j)")
    edge(axes[1], depot, i, BLUE)
    edge(axes[1], i, j, ORANGE, 3.0)
    edge(axes[1], j, depot, BLUE)
    axes[1].text(2, -1.1, "s(i, j) = d(0, i) + d(0, j) − d(i, j)",
                 ha="center", color=TEXT, fontsize=18)
    for ax in axes:
        point(ax, depot, "dépôt 0", depot=True)
        point(ax, i, "i")
        point(ax, j, "j")
        ax.set_xlim(-0.6, 4.8)
        ax.set_ylim(-1.4, 2.6)
    fig.tight_layout()
    fig.savefig(path, dpi=150)
    plt.close(fig)


def dijkstra_steps(path):
    """Dijkstra pas à pas sur le graphe jouet du CLRS (data/toy/toy1.csv)."""
    names = ["s", "t", "x", "y", "z"]  # nœuds 0 à 4, comme dans le CLRS
    pos = {0: (0, 1), 1: (1.4, 2), 2: (3.4, 2), 3: (1.4, 0), 4: (3.4, 0)}
    with open("data/toy/toy1.csv") as f:
        edges = [tuple(map(float, l.split(","))) for l in f.read().splitlines()[3:]]
    edges = [(int(u), int(v), w) for u, v, w in edges]

    # le même algorithme que dijkstra_naive, en gardant l'état après chaque extraction
    dist = {n: float("inf") for n in pos}
    prev = {n: None for n in pos}
    dist[0] = 0.0
    done, states = [], []
    while len(done) < len(pos):
        u = min((n for n in pos if n not in done), key=lambda n: dist[n])
        done.append(u)
        for a, b, w in edges:
            if a == u and dist[u] + w < dist[b]:
                dist[b], prev[b] = dist[u] + w, u
        states.append((list(done), dict(dist), dict(prev)))
    expected = {0: 0, 1: 8, 2: 9, 3: 5, 4: 7}  # data/toy/toy1.expected
    assert all(dist[n] == expected[n] for n in pos), "déroulé faux"

    order = " → ".join(names[n] for n in done)
    panels = [(0, f"1. On fige s à 0"), (1, "2. On fige y à 5 : t passe de 10 à 8"),
              (4, f"3. Fin : ordre {order}")]
    fig, axes = plt.subplots(1, 3, figsize=(15, 5.2))
    fig.patch.set_facecolor(SURFACE)
    for ax, (k, title) in zip(axes, panels):
        settled, d, pr = states[k]
        setup(ax, title)
        tree = {(pr[n], n) for n in pos if pr[n] is not None}
        for a, b, w in edges:
            on_tree = (a, b) in tree
            reverse = any(c == b and e == a for c, e, _ in edges)
            ax.annotate("", xy=pos[b], xytext=pos[a], zorder=2,
                        arrowprops=dict(arrowstyle="-|>", shrinkA=22, shrinkB=22,
                                        lw=3.2 if on_tree else 1.4, mutation_scale=18,
                                        color=ORANGE if on_tree else MUTED,
                                        connectionstyle=f"arc3,rad={0.2 if reverse else 0}"))
            # poids posé au milieu, décalé du côté de la courbe
            mx, my = (pos[a][0] + pos[b][0]) / 2, (pos[a][1] + pos[b][1]) / 2
            dx, dy = pos[b][0] - pos[a][0], pos[b][1] - pos[a][1]
            off = 0.2 if reverse else 0.0
            ax.text(mx + off * dy * 0.5, my - off * dx * 0.5, f"{w:g}", fontsize=13,
                    color=MUTED, ha="center", va="center",
                    bbox=dict(boxstyle="round,pad=0.1", fc=SURFACE, ec="none"))
        for n, (x, y) in pos.items():
            fixed = n in settled
            current = n == settled[-1]
            ax.scatter([x], [y], s=1500, zorder=4, color=TEXT if fixed else SURFACE,
                       edgecolors=ORANGE if current else TEXT, linewidths=4 if current else 1.8)
            value = "∞" if d[n] == float("inf") else f"{d[n]:g}"
            ax.text(x, y, f"{names[n]}\n{value}", ha="center", va="center", zorder=5,
                    fontsize=16, color=SURFACE if fixed else TEXT, linespacing=1.0)
        ax.set_xlim(-0.5, 3.9)
        ax.set_ylim(-0.55, 2.55)
    fig.text(0.5, 0.02, "noir : distance définitive · orange : nœud qu'on vient de figer, "
             "et arêtes du plus court chemin · poids en mètres", ha="center",
             color=MUTED, fontsize=13)
    fig.tight_layout(rect=(0, 0.05, 1, 1))
    fig.savefig(path, dpi=150)
    plt.close(fig)


def main():
    os.makedirs("figures", exist_ok=True)
    two_opt("figures/schema_2opt.png")
    savings("figures/schema_economie.png")
    dijkstra_steps("figures/dijkstra_pas_a_pas.png")
    print("schémas dans figures/")


if __name__ == "__main__":
    main()
