---
marp: true
lang: fr
paginate: true
size: 16:9
footer: "Optimisation de tournées logistiques · 4 décembre 2026"
style: |
  :root {
    --ink: #14213d;
    --muted: #5c677d;
    --accent: #1f6feb;
    --accent-soft: #e8f0fe;
    --todo: #b42318;
    --line: #d0d7de;
  }
  section {
    font-family: "Inter", "Helvetica Neue", Arial, sans-serif;
    color: var(--ink);
    background: #ffffff;
    padding: 56px 72px;
    font-size: 26px;
    line-height: 1.45;
  }
  h1 { font-size: 46px; color: var(--ink); margin: 0 0 24px; letter-spacing: -0.5px; }
  h2 { font-size: 30px; color: var(--accent); margin: 0 0 8px; font-weight: 600; }
  strong { color: var(--ink); }
  code { background: #f3f4f6; color: var(--ink); padding: 1px 6px; border-radius: 4px; font-size: 0.9em; }
  pre { background: #0f172a; border-radius: 8px; font-size: 20px; }
  pre code { background: transparent; color: #e2e8f0; }
  table { font-size: 22px; border-collapse: collapse; margin-top: 12px; }
  th { background: var(--accent-soft); color: var(--ink); }
  th, td { border: 1px solid var(--line); padding: 6px 14px; }
  footer { color: var(--muted); font-size: 16px; }
  section::after { color: var(--muted); font-size: 16px; }
  .todo { color: var(--todo); font-weight: 600; }
  .speaker { position: absolute; top: 28px; right: 72px; font-size: 16px; color: var(--muted); }
  .key { border-left: 6px solid var(--accent); background: var(--accent-soft); padding: 12px 20px; margin-top: 20px; border-radius: 0 6px 6px 0; }
  .pipeline { display: flex; gap: 8px; align-items: center; margin: 28px 0; }
  .pipeline div { border: 2px solid var(--accent); border-radius: 8px; padding: 8px 12px; font-size: 19px; background: #fff; text-align: center; }
  .pipeline span { color: var(--accent); font-size: 22px; }
  .cols { display: grid; grid-template-columns: 1fr 1fr; gap: 40px; }
  .note { font-size: 18px; color: var(--muted); margin-top: 10px; }
  .fig img { width: 100%; }
  .wide { text-align: center; }
  .wide img { max-height: 340px; }
  .ph.short { min-height: 160px; }
  .ph { border: 2px dashed var(--line); border-radius: 8px; color: var(--muted); display: flex; align-items: center; justify-content: center; text-align: center; min-height: 260px; font-size: 20px; padding: 16px; }
  section.lead { background: var(--ink); color: #fff; justify-content: center; }
  section.lead h1 { color: #fff; font-size: 56px; }
  section.lead p { color: #c9d1e0; }
  section.lead footer, section.lead::after { color: #8b95a8; }
---

<!-- _class: lead -->
<!-- _paginate: false -->

# Optimisation de tournées logistiques

Plus court chemin, TSP et CVRP sur le réseau routier de Lyon

Louisan Tchitoula · Sofia Hazami · Faustine Charrier

Algorithmie Comparative

<!-- Partie 1 : presentation/01_probleme.md -->

---

# Le problème et sa modélisation

- Un entrepôt, **N clients** avec une demande, des camionnettes de **capacité Q**
- Quel chemin entre deux adresses ? Dans quel ordre livrer ? Quel client dans quel camion ?

<div class="pipeline">
  <div>OpenStreetMap</div><span>→</span>
  <div>Graphe<br><small>G = (V, E)</small></div><span>→</span>
  <div>Plus court chemin<br><small>Dijkstra, A*</small></div><span>→</span>
  <div>Matrice<br><small>dépôt + N clients</small></div><span>→</span>
  <div>TSP<br><small>1 véhicule</small></div><span>→</span>
  <div>CVRP<br><small>plusieurs véhicules</small></div>
</div>

- Nœuds = intersections, arêtes = rues, poids = longueur en mètres
- TSP et CVRP sont NP-difficiles : heuristiques + écart à l'optimum

---

# D'OpenStreetMap au CSV

<div class="cols">
<div>

- OSMnx (Python) télécharge les routes dans un **carré** de demi-côté R autour de Bellecour
- Plus grande composante connexe
- Identifiants renumérotés de 0 à n−1
- `nodes.csv`, `edges.csv`, `meta.txt`, en pleine précision

</div>
<div><img src="img/lyon_2000.png" alt="Réseau routier de Lyon, R = 2000 m" style="max-height:440px"><div class="note">Lyon, R = 2000 m : 1 886 nœuds, 3 021 rues</div></div>
</div>

<!-- Partie 2 : presentation/02_donnees_osm.md -->

---

# Le graphe en C

- Liste d'adjacence : environ 3 rues par nœud
- Pour nos 5 344 nœuds : matrice V × V de `double` = 228 Mo, liste d'adjacence < 1 Mo
- Graphe non orienté : chaque rue dans les deux sens

| Demi-côté R | Nœuds | Rues |
|---|---|---|
| 500 m | 154 | 224 |
| 1000 m | 550 | 850 |
| 2000 m | 1 886 | 3 021 |
| 4000 m | 5 344 | 8 128 |

---

# Dijkstra

- À chaque étape : figer le nœud non traité le plus proche, puis relâcher ses arêtes
- **Invariant** : un nœud figé a sa distance définitive, car les poids sont ≥ 0

<div class="wide"><img src="img/dijkstra_pas_a_pas.png" alt="Dijkstra pas à pas sur le graphe jouet"></div>
<div class="note">Graphe jouet du CLRS, depuis s : ce sont les distances attendues par nos tests (data/toy/toy1.expected)</div>

---

# Le cœur du code

```c
heap_push(heap, 0.0, source);              // dist[source] = 0
while (heap_pop(heap, &item)) {            // le plus proche non figé
  int u = item.node;
  if (closed[u]) continue;                 // vieille copie : on l'ignore
  closed[u] = 1;                           // u est figé
  if (u == target) break;                  // arrêt à la cible
  for (Edge *e = g->adjacency[u]; e != NULL; e = e->next) {
    double d = dist[u] + e->weight;
    if (d < dist[e->to]) {                 // relâchement
      dist[e->to] = d;
      prev[e->to] = u;                     // pour remonter le chemin
      heap_push(heap, d, e->to);           // on réinsère (lazy deletion)
    }
  }
}
```

<div class="note">Extrait simplifié de dijkstra_run (src/dijkstra.c) : noms raccourcis, une seule cible</div>

<!-- Partie 3 : presentation/03_dijkstra.md -->

---

# Deux versions, et comment on sait que c'est juste

<div class="cols">
<div>

| | Minimum | Complexité |
|---|---|---|
| V1 | tableau | `O(V²)` |
| V2 | tas binaire | `O((V+E) log V)` |

- Lazy deletion : on réinsère, et on ignore les entrées périmées
- Tests : graphe jouet du CLRS, cas limites
- Oracle exhaustif : 100 graphes aléatoires (≤ 8 nœuds), 0 écart

</div>
<div class="fig"><img src="img/b1_temps.png" alt="Temps par requête selon la taille du graphe">
<div class="note">100 requêtes par taille, médiane de 5 mesures</div></div>
</div>

<div class="key">5 344 nœuds : 0,29 ms par requête avec le tas, 16,7 ms en O(V²), 57 fois plus</div>

---

# A\* : Dijkstra avec une boussole

- `f(n) = g(n) + h(n)` : distance parcourue `g` + vol d'oiseau `h` (Haversine) jusqu'à la cible
- Hart, Nilsson et Raphael (1968) : optimal si `h` ne surestime jamais

<div class="wide"><img src="img/noeuds_explores.png" alt="Nœuds traités par Dijkstra et par A* de Bellecour à la gare Part-Dieu"></div>
<div class="note">Une requête, Bellecour → gare Part-Dieu (2 453 m) sur R = 4 000 m : celle de la démo</div>

<!-- Partie 4 : presentation/04_astar.md -->

---

# Pourquoi c'est encore optimal

- **Admissible** : une route est au moins aussi longue que la ligne droite
- **Consistante** : `h(u) ≤ w(u,v) + h(v)`, donc pas de réouverture
- Arrêt quand la cible **sort** du tas
- Même distance que Dijkstra sur toutes nos requêtes (à 1e-9 près)

<div class="key">À requête égale (arrêt à la cible pour les deux), A* traite 23 % des nœuds de Dijkstra sur 5 344 nœuds (584 contre 2 492), pour un temps divisé par 2</div>

<div class="note">Le gain grandit avec la carte : 37 % des nœuds à 500 m, 34 % à 1 000 m, 25 % à 2 000 m. À 500 m, A* est même plus lent (2,7 contre 1,9 µs) : calculer h coûte plus que les nœuds évités.</div>

---

# De la matrice à la tournée

<div class="cols">
<div>

- Matrice **(N+1) × (N+1)** : un Dijkstra par point, arrêté quand tous les points sont extraits
- Tournée fermée depuis le dépôt
- **Plus proche voisin**, `O(N²)`
- **2-opt** : remplacer deux arêtes croisées `(b,e)`, `(c,f)` par `(b,c)`, `(e,f)` en parcourant le segment entre les deux à l'envers ; recommencer jusqu'au minimum local

</div>
<div class="fig"><img src="img/schema_2opt.png" alt="Échange 2-opt : deux arêtes croisées remplacées"></div>
</div>

<!-- Partie 5 : presentation/05_tsp.md -->

---

# Est-ce que c'est bon ?

- Optimum exact par **Held-Karp** (`O(N² · 2^N)`) jusqu'à 15 points
- Instance publique **berlin52** (TSPLIB, 52 villes, optimum publié 7 542)

| berlin52 | Longueur | Écart à l'optimum | Temps |
|---|---|---|---|
| Plus proche voisin | 8 980 | +19,1 % | 1,2 µs |
| NN + 2-opt | 8 060 | +6,9 % | 4,7 µs |

- Sur Lyon, 10 tirages de 15 points : NN à 10,9 % de l'optimum en moyenne, 2-opt à 0,7 %, et optimal dans 5 cas sur 10

---

# CVRP : Clarke & Wright (1964)

<div class="cols">
<div>

- Départ : un aller-retour par client
- Économie : `s(i,j) = d(0,i) + d(0,j) − d(i,j)`
- Fusionner par économie décroissante si i et j sont en bout de deux tournées différentes et si la charge ≤ Q
- `O(N² log N)`

</div>
<div class="fig"><img src="img/schema_economie.png" alt="Économie de Clarke et Wright"></div>
</div>

<!-- Partie 6 : presentation/06_cvrp.md -->

---

# Or-opt, vérifications et résultats

- Or-opt : déplacer 1 à 3 clients vers une meilleure position
- Contrôles : client servi une fois, capacité respectée, tournées dépôt → dépôt
- A-n32-k5 (CVRPLIB) : optimum 784 avec 5 véhicules, distances arrondies

| | Distance | Véhicules | Écart | Temps |
|---|---|---|---|---|
| Clarke & Wright | 842 | 5 | +7,4 % | 12,3 µs |
| C&W + Or-opt | 827 | 5 | +5,5 % | 18,8 µs |

<div class="note">Flotte libre : on minimise la distance, le nombre de véhicules est un résultat (ici 5, comme l'optimum)</div>

---

<!-- _class: lead -->

# Démo

```sh
./demo.sh
```

1. Bellecour → gare Part-Dieu avec Dijkstra : 2 453 m, environ 1 600 nœuds traités
2. Même requête avec A\* : même distance, moins de 300 nœuds
3. Une tournée de 12 clients : 22,1 km, puis 17,8 km après 2-opt, pour un optimum à 17,2 km
4. 30 clients, camions de capacité 60 : 4 tournées, 33,6 km

<!-- Partie 7 : presentation/07_demo.md. Plan B : vidéo. -->

---

# Bilan : le compromis qualité / temps

<div class="cols">
<div>

- Chaîne complète : carte réelle → tournées multi-véhicules
- La structure de données change l'ordre de grandeur
- Une heuristique admissible garde l'optimalité (A\*)
- 2-opt : −10 % de longueur pour 3,4 µs de plus (berlin52)
- Sur la carte, la matrice coûte le plus : 63&nbsp;ms pour 200 clients, 0,15&nbsp;ms pour la tournée TSP, 1,4&nbsp;ms pour le CVRP

</div>
<div class="fig"><img src="img/compromis.png" alt="Écart à l'optimum en fonction du temps de calcul"></div>
</div>

<!-- Partie 8 : presentation/08_conclusion.md -->

---

# Limites et suites

- Sens uniques ignorés ; distance et non temps de trajet
- Demandes synthétiques, pas de fenêtres horaires
- Minimum local pour 2-opt et Or-opt
- Suites : Contraction Hierarchies (Geisberger et al., 2008), vitesses OSM, recuit simulé

---

<!-- _class: lead -->
<!-- _paginate: false -->

# Merci

Questions ?

---

# Annexe : tournée sur Lyon (12 clients)

<div class="wide"><img src="img/tsp_nn_2opt.png" alt="Tournée du plus proche voisin puis après 2-opt"></div>
<div class="note">R = 2 000 m, graine 42. Optimum (Held-Karp) : 17,2 km, le 2-opt est à +3,5 %. Le tracé suit les rues.</div>

---

# Annexe : tournées CVRP sur Lyon (30 clients)

<div class="wide"><img src="img/cvrp.png" alt="Quatre tournées CVRP" style="max-height:440px"></div>
<div class="note">R = 2 000 m, graine 42, capacité 60 : 4 véhicules</div>

---

# Annexe : complexités

| Algorithme | Temps | Mémoire |
|---|---|---|
| Dijkstra V1 | `O(V²)` | `O(V)` |
| Dijkstra tas | `O((V+E) log V)` | `O(V+E)` |
| A\* | pire cas de Dijkstra | `O(V+E)` |
| Matrice | `O(N (V+E) log V)` | `O(N²)` |
| Plus proche voisin | `O(N²)` | `O(N)` |
| 2-opt, Or-opt | `O(N²)` par passe | `O(N)` |
| Held-Karp | `O(N² 2^N)` | `O(N 2^N)` |
| Clarke & Wright | `O(N² log N)` | `O(N²)` |

---

# Annexe : protocole de mesure

- Même machine (Apple M3 Pro, conteneur Linux aarch64), image Docker du projet, compilation `-O2`
- `CLOCK_MONOTONIC`, 5 répétitions, médiane
- Graine 42 (générateur maison) pour les points, les paires et les demandes
- Données OSM figées : date d'extraction et version d'OSMnx dans `meta.txt`
- Environnement détaillé dans `benchmarks/ENV.md`

<!-- Détail : presentation/annexe_benchmarks.md -->
