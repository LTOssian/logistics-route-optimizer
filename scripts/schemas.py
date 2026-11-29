"""Schémas des diapos : un échange 2-opt et une économie de Clarke & Wright.

Usage (depuis la racine, dans Docker) : python scripts/schemas.py
"""

import os

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

BLUE, ORANGE, AQUA = "#2a78d6", "#eb6834", "#1baf7a"
TEXT, MUTED, SURFACE = "#0b0b0b", "#52514e", "#fcfcfb"


def setup(ax, title):
    ax.set_title(title, color=TEXT, fontsize=13)
    ax.set_aspect("equal")
    ax.axis("off")


def point(ax, xy, label, depot=False):
    ax.scatter(*xy, s=160 if depot else 90, marker="s" if depot else "o",
               color=TEXT, edgecolors=SURFACE, linewidths=2, zorder=5)
    ax.annotate(label, xy, xytext=(8, 8), textcoords="offset points",
                color=TEXT, fontsize=12)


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
            (axes[0], before, "Avant : deux arêtes se croisent",
             {("b", "e"), ("c", "f")}, ORANGE),
            (axes[1], after, "Après 2-opt : segment retourné, plus court",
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
    setup(axes[0], "Deux allers-retours : 2·d(0,i) + 2·d(0,j)")
    for c in (i, j):
        edge(axes[0], depot, c, BLUE)
    setup(axes[1], "Une tournée : on gagne s(i,j)")
    edge(axes[1], depot, i, BLUE)
    edge(axes[1], i, j, ORANGE, 3.0)
    edge(axes[1], j, depot, BLUE)
    axes[1].text(2, -1.1, "s(i, j) = d(0, i) + d(0, j) − d(i, j)",
                 ha="center", color=TEXT, fontsize=12)
    for ax in axes:
        point(ax, depot, "dépôt 0", depot=True)
        point(ax, i, "i")
        point(ax, j, "j")
        ax.set_xlim(-0.6, 4.8)
        ax.set_ylim(-1.4, 2.6)
    fig.tight_layout()
    fig.savefig(path, dpi=150)
    plt.close(fig)


def main():
    os.makedirs("figures", exist_ok=True)
    two_opt("figures/schema_2opt.png")
    savings("figures/schema_economie.png")
    print("schémas dans figures/")


if __name__ == "__main__":
    main()
