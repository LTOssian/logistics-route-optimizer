---
marp: true
lang: fr
paginate: true
size: 16:9
footer: "Algorithmie Comparative · 4 décembre 2026"
style: |
  /* DA « carnet technique » : papier, encre, un seul accent brique.
     Polices embarquées (licence OFL) : Source Serif 4, IBM Plex Sans, IBM Plex Mono. */
  @font-face { font-family: "Source Serif 4"; src: url("fonts/SourceSerif4-400.woff2") format("woff2"); font-weight: 200 900; font-style: normal; }
  @font-face { font-family: "Source Serif 4"; src: url("fonts/SourceSerif4-400i.woff2") format("woff2"); font-weight: 200 900; font-style: italic; }
  @font-face { font-family: "IBM Plex Sans"; src: url("fonts/IBMPlexSans-400.woff2") format("woff2"); font-weight: 100 700; }
  @font-face { font-family: "IBM Plex Mono"; src: url("fonts/IBMPlexMono-400.woff2") format("woff2"); font-weight: 400; }
  :root {
    --paper: #f7f4ee;
    --ink: #1c1b19;
    --muted: #6b6760;
    --rule: #d9d3c7;
    --accent: #b4361f;
    --code-bg: #ece6da;
    --todo: #b4361f;
  }
  section {
    font-family: "IBM Plex Sans", "Helvetica Neue", Arial, sans-serif;
    color: var(--ink);
    background: var(--paper);
    padding: 78px 84px 56px;
    font-size: 25px;
    line-height: 1.5;
    display: flex !important;
    flex-direction: column !important;
    justify-content: flex-start !important;
  }
  h1 {
    font-family: "Source Serif 4", Georgia, serif;
    font-weight: 600;
    font-size: 44px;
    line-height: 1.15;
    color: var(--ink);
    margin: 0 0 26px;
    padding-bottom: 14px;
    border-bottom: 1px solid var(--rule);
  }
  h2 { font-family: "Source Serif 4", Georgia, serif; font-size: 30px; color: var(--accent); margin: 0 0 8px; font-weight: 600; }
  strong { color: var(--ink); font-weight: 600; }
  ul { padding-left: 0; list-style: none; }
  ul > li { position: relative; padding-left: 26px; margin: 6px 0; }
  ul > li::before { content: "—"; position: absolute; left: 0; color: var(--accent); }
  ol { padding-left: 30px; }
  ol > li::marker { color: var(--accent); font-family: "Source Serif 4", Georgia, serif; font-weight: 600; }
  code { font-family: "IBM Plex Mono", Menlo, monospace; background: var(--code-bg); color: var(--ink); padding: 1px 6px; border-radius: 2px; font-size: 0.86em; }
  pre { background: var(--code-bg); border: none; border-left: 3px solid var(--accent); border-radius: 0; font-size: 19px; padding: 14px 18px; }
  pre code { background: transparent; color: var(--ink); padding: 0; }
  table { font-size: 21px; border-collapse: collapse; margin-top: 14px; border-top: 2px solid var(--ink); border-bottom: 2px solid var(--ink); }
  table tr, table th, table td { background: transparent !important; border: none !important; }
  table th { color: var(--ink); font-weight: 600; border-bottom: 1px solid var(--ink) !important; }
  table th, table td { padding: 7px 22px 7px 0; text-align: left; }
  table td { border-bottom: 1px solid var(--rule) !important; }
  table tr:last-child td { border-bottom: none !important; }
  header {
    font-family: "IBM Plex Sans", sans-serif;
    font-size: 15px;
    letter-spacing: 0.12em;
    text-transform: uppercase;
    color: var(--accent);
    top: 34px;
    left: 84px;
  }
  footer { color: var(--muted); font-size: 14px; letter-spacing: 0.04em; left: 84px; bottom: 22px; }
  section::after { color: var(--muted); font-size: 14px; font-family: "IBM Plex Mono", monospace; right: 84px; bottom: 22px; }
  .todo { color: var(--todo); font-weight: 600; }
  .key {
    margin-top: 22px;
    padding: 2px 0 2px 22px;
    border-left: 3px solid var(--accent);
    font-family: "Source Serif 4", Georgia, serif;
    font-style: italic;
    font-size: 27px;
    line-height: 1.4;
  }
  .pipeline { display: flex; gap: 10px; align-items: center; margin: 30px 0; }
  .pipeline div { border: 1px solid var(--ink); border-radius: 0; padding: 8px 12px; font-size: 18px; background: transparent; text-align: center; }
  .pipeline small { color: var(--muted); }
  .pipeline span { color: var(--accent); font-size: 22px; }
  .cols { display: grid; grid-template-columns: 1fr 1fr; gap: 44px; align-items: start; }
  .note { font-size: 17px; color: var(--muted); margin-top: 10px; font-family: "Source Serif 4", Georgia, serif; font-style: italic; }
  .fig img, .wide img { background: #fff; border: 1px solid var(--rule); padding: 6px; }
  .fig img { width: 100%; }
  .wide { text-align: center; }
  .wide img { max-height: 330px; }
  section.lead { justify-content: center !important; }
  section.lead h1 { font-size: 60px; border-bottom: 2px solid var(--accent); display: table; padding-bottom: 18px; }
  section.lead p { color: var(--muted); font-size: 26px; }
  section.lead pre { font-size: 26px; display: inline-block; }
---

<!-- _class: lead -->
<!-- _paginate: false -->

# Optimisation de tournées logistiques

Plus court chemin, TSP et CVRP sur le réseau routier de Lyon

Louisan Tchitoula · Sofia Hazami · Faustine Charrier

Algorithmie Comparative

<!--
DIAPO 1 — TITRE (partie 1, environ 15 s)

TEXTE ORAL
Bonjour. Nous sommes Louisan, Sofia et Faustine, et on va vous présenter notre projet : l'optimisation de tournées de livraison sur le vrai réseau routier de Lyon.

À SAVOIR
- Cours : Algorithmie Comparative. Le fil rouge du projet est de comparer, à chaque étage du problème, plusieurs algorithmes sur la même vraie carte.
- Contrainte du cours : chacun de nous doit pouvoir répondre sur n'importe quelle partie, pas seulement la sienne.
- La problématique en une phrase : comment livrer N clients depuis un entrepôt de Lyon en parcourant le moins de distance possible, et quel compromis qualité / temps de calcul offre chaque algorithme ?
-->

---

<!-- header: "01 · Problème" -->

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

<!--
DIAPO 2 — LE PROBLÈME ET SA MODÉLISATION (partie 1, environ 45 s)

TEXTE ORAL
Une entreprise livre des clients depuis un entrepôt. Elle doit répondre à trois questions : par où passer entre deux adresses, dans quel ordre livrer, et quel client mettre dans quel camion.
On modélise la ville comme un graphe : les intersections sont les nœuds, les rues sont les arêtes, avec leur longueur en mètres. (Montrer le schéma.) Puis on monte quatre étages, chacun construit sur le précédent : le plus court chemin, la matrice des distances entre clients, la tournée d'un véhicule, le TSP, et la répartition sur plusieurs véhicules, le CVRP.
Ces deux derniers problèmes sont NP-difficiles : on utilise des heuristiques, et on mesure leur écart à l'optimum.

TRANSITION
Avant tout, il nous faut un graphe.

À SAVOIR
- TSP (Traveling Salesman Problem, voyageur de commerce) : la tournée la plus courte qui passe une fois par chaque client et revient au dépôt.
- CVRP (Capacitated Vehicle Routing Problem) : plusieurs camions de capacité limitée, chaque client a une demande ; on minimise la distance totale. Avec un seul camion de capacité infinie, on retombe sur le TSP.
- NP-difficile : on ne connaît aucun algorithme qui trouve toujours l'optimum en temps polynomial (en N², N³...). Les méthodes exactes explosent de façon exponentielle. Essayer toutes les tournées, c'est (N−1)!/2 possibilités : environ 43 milliards pour 15 clients. Si on trouvait un algorithme polynomial, on résoudrait la question ouverte « P = NP ? ».
- Heuristique : méthode rapide, sans garantie d'optimum. On mesure son écart là où l'optimum est connu (Held-Karp jusqu'à 15 points, instances publiques berlin52 et A-n32-k5).

QUESTIONS PROBABLES
- « Que veut dire NP-difficile ? » → Pas d'algorithme polynomial connu pour l'optimum ; Held-Karp est en N² · 2^N, d'où notre limite à 15 points. Donc heuristiques, et on mesure l'écart.
- « Pourquoi un graphe ? » → C'est la représentation naturelle d'un réseau : on calcule des plus courts chemins dessus.
-->

---

<!-- header: "02 · Données" -->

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

<!--
DIAPO 3 — D'OPENSTREETMAP AU CSV (partie 2, environ 30 s)

TEXTE ORAL
Les données viennent d'OpenStreetMap. Un script Python, avec la bibliothèque OSMnx, télécharge les routes ouvertes aux voitures dans un carré autour de la place Bellecour. Il renumérote les nœuds de 0 à n moins 1, pour que le C les range dans de simples tableaux. Les cartes sont gelées dans le dépôt, avec leur date, parce qu'OpenStreetMap change tous les jours.
(Montrer la carte.) Ici, le carré de 2 kilomètres : 1 886 intersections.

À SAVOIR
- Script : scripts/osm_to_csv.py. Réseau « drive » (routes ouvertes aux voitures), plus grande composante connexe, graphe rendu non orienté.
- Fichiers par carte : edges.csv (chaque rue dans les deux sens), nodes.csv (lat, lon de chaque nœud), meta.txt (date, version d'OSMnx, tailles, corrections).
- Quatre tailles : carrés de demi-côté 500, 1 000, 2 000 et 4 000 m (154, 550, 1 886 et 5 344 nœuds).
- Données gelées : le script refuse d'écraser un dossier sans --force. Une nouvelle extraction changerait la numérotation des nœuds.
- Corrections : boucles retirées ; entre deux carrefours, on garde la rue la plus courte ; poids remontés au vol d'oiseau + 1e-9 m quand l'arrondi les rendait plus courts (pour que A* reste exact).

QUESTIONS PROBABLES
- « Pourquoi si peu de nœuds à 500 m ? » → Le réseau « drive » exclut les rues piétonnes, nombreuses autour de Bellecour.
- « Pourquoi un carré ? » → C'est la zone par défaut d'OSMnx ; il nous fallait juste faire varier la taille.
- « Si on relance le script demain ? » → OSM change tous les jours : d'où les cartes gelées et datées.
-->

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

<!--
DIAPO 4 — LE GRAPHE EN C (partie 2, environ 30 s)

TEXTE ORAL
En C, chaque nœud garde la liste de ses rues : c'est une liste d'adjacence. Il y a environ 3 rues par intersection. Sur notre plus grande carte, une matrice de tous les nœuds prendrait 228 mégaoctets, presque vides, contre moins d'un mégaoctet pour la liste. On ignore les sens uniques, et on fait varier la taille avec quatre carrés, de 154 à 5 344 nœuds.

TRANSITION
Sur ce graphe, on calcule des plus courts chemins.

À SAVOIR — LA LISTE D'ADJACENCE (src/graph.h)
- Structures : Graph { node_count, edge_count, Edge **adjacency } et Edge { int to; double weight; Edge *next; }.
- adjacency[u] pointe vers la liste chaînée des arêtes qui partent de u (destination, longueur en mètres, suivante).
- Ajouter une arête : insertion en tête, O(1). Parcourir les voisins : proportionnel au nombre de voisins. Mémoire O(V + E).
- Matrice V × V : 5 344² × 8 octets = 228 Mo, presque entièrement vide (un carrefour a environ 3 voisins sur 5 344).
- Structure orientée, mais chaque rue stockée dans les deux sens : gérer les sens uniques ne demanderait que de changer l'export.
- En une phrase : « chaque nœud garde la liste chaînée de ses arêtes sortantes ; mémoire en V + E au lieu de V², et Dijkstra n'a besoin que de parcourir les voisins ».

QUESTIONS PROBABLES
- « Quand une matrice serait meilleure ? » → Graphe dense, ou besoin de tester une arête en O(1). D'ailleurs, notre matrice de distances entre clients est bien une matrice : le TSP veut toutes les paires.
- « Pourquoi une liste chaînée et pas un tableau compact (CSR) ? » → Plus simple, ajout en O(1). Le CSR serait plus rapide en cache, pas nécessaire à notre échelle.
- « Pourquoi des double ? » → Longueurs OSM décimales ; les arrondir pourrait rendre une rue plus courte que le vol d'oiseau et casser A*.
-->

---

<!-- header: "03 · Dijkstra" -->

# Dijkstra

- À chaque étape : figer le nœud non traité le plus proche, puis relâcher ses arêtes
- **Invariant** : un nœud figé a sa distance définitive, car les poids sont ≥ 0

<div class="wide"><img src="img/dijkstra_pas_a_pas.png" alt="Dijkstra pas à pas sur le graphe jouet"></div>
<div class="note">Graphe jouet du CLRS, depuis s : ce sont les distances attendues par nos tests (data/toy/toy1.expected)</div>

<!--
DIAPO 5 — DIJKSTRA PAS À PAS (partie 3, environ 1 min)

TEXTE ORAL
Dijkstra part de la source à distance zéro. À chaque étape, il prend le nœud non traité le plus proche et le fige. On peut le figer parce que les poids sont positifs : tous les autres nœuds sont au moins aussi loin, donc aucun chemin trouvé plus tard ne sera plus court. C'est l'invariant de Dijkstra.
(Montrer la figure.) Sur ce petit graphe : on fige s à 0, ses voisins t et y passent à 10 et 5. Le plus proche, c'est y : on le fige à 5, et en passant par y, t descend de 10 à 8. On continue : z à 7, t à 8, x à 9. Les flèches orange forment l'arbre des plus courts chemins.

À SAVOIR — LE DÉROULÉ COMPLET (graphe orienté du CLRS ; de y partent y→t 3, y→z 2, y→x 9)
1. On fige s = 0 (la source). s→t : 10 ; s→y : 5.
2. On fige y = 5 (le plus petit parmi t 10, y 5). y→t : 5+3 = 8 < 10, t passe à 8 ; y→z : 7 ; y→x : 14.
3. On fige z = 7 (parmi t 8, z 7, x 14). z→x : 7+6 = 13 < 14, x passe à 13 ; z→s : s déjà figé.
4. On fige t = 8 (parmi t 8, x 13). t→x : 8+1 = 9 < 13, x passe à 9 ; t→y : y déjà figé.
5. On fige x = 9. x→z : 13, pas mieux que 7. Fin.
- Ordre s, y, z, t, x = ordre croissant des distances finales (0, 5, 7, 8, 9) : Dijkstra fige toujours le plus proche.
- t est découvert à 10 dès l'étape 1, mais il ne vaut que 8 : on ne fige jamais un nœud tant qu'un autre est plus proche, car un détour par celui-ci peut encore le raccourcir.
- x change trois fois (14, 13, 9) : tant qu'un nœud n'est pas figé, sa distance n'est que provisoire.
- Arrêt à la cible : avec la cible z, on s'arrête à l'étape 3 (3 nœuds traités : s, y, z). C'est ce qu'affiche lro path data/toy/toy1.csv 0 4.
- Relâcher une arête : vérifier si passer par le nœud figé raccourcit le chemin vers le voisin ; si oui, on met à jour dist et prev.

QUESTIONS PROBABLES
- « Pourquoi pas de poids négatifs ? » → L'invariant tombe : un chemin pourrait raccourcir après coup. Il faudrait Bellman-Ford. Nos poids sont des longueurs, toujours positives.
- « Pourquoi s'arrêter quand la cible est figée et pas quand on la découvre ? » → À la découverte, un meilleur chemin peut exister (t : découvert à 10, vaut 8). Une fois figée, tous les autres sont au moins aussi loin.
-->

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

<!--
DIAPO 6 — LE CŒUR DU CODE (partie 3, environ 30 s)

TEXTE ORAL
(Montrer le code.) Le tas nous donne le nœud le plus proche. S'il est déjà figé, c'est une vieille copie : on l'ignore. Sinon on le fige, et si c'est la cible, on s'arrête. Ensuite on relâche ses arêtes : si passer par lui raccourcit le chemin vers un voisin, on met à jour sa distance, on note d'où on vient, et on remet le voisin dans le tas. À la fin, on remonte ces « d'où on vient » pour retrouver le chemin.

À SAVOIR — LIGNE PAR LIGNE
- heap_push(heap, 0.0, source) : la source entre dans le tas à distance 0.
- heap_pop : sort le nœud de plus petite distance (O(log n)).
- if (closed[u]) continue : lazy deletion. Quand une distance s'améliore, on réinsère le nœud au lieu de modifier l'ancienne entrée ; l'ancienne copie ressort plus tard et on la jette.
- closed[u] = 1 : u est figé, sa distance est définitive.
- if (u == target) break : arrêt à la cible. Dans le vrai code : --remaining == 0, on s'arrête quand la dernière de plusieurs cibles est figée (ça sert à la matrice).
- La boucle for parcourt la liste d'adjacence de u ; le if est le relâchement ; prev[] sert à reconstruire le chemin (dijkstra_path le remonte de la cible à la source).
- Extrait simplifié de dijkstra_run (src/dijkstra.c) : noms raccourcis (dist, prev, g), une seule cible. Le vrai code compte aussi settled_count (nœuds traités) et libère la mémoire avec un goto fail en cas d'erreur.

À SAVOIR — LE TAS BINAIRE (src/heap.h)
- Arbre binaire presque complet rangé dans un tableau ; chaque parent est plus petit que ses enfants, donc le minimum est en case 0. Parent de i : (i−1)/2 ; enfants : 2i+1 et 2i+2.
- Ajouter : à la fin, puis on fait remonter (sift_up). Retirer le minimum : on prend la case 0, on met le dernier à sa place et on le fait descendre (sift_down). Les deux en O(log n).
- Chaque élément est une paire (clé, nœud) : clé = distance pour Dijkstra, f = g + h pour A*. Le tableau double de taille quand il est plein.

QUESTIONS PROBABLES
- « Pourquoi pas de decrease-key ? » → Un tas binaire ne sait pas retrouver un élément sans index supplémentaire. On réinsère : le tas a au plus E + 1 entrées, donc O(E log E) = O(E log V), même ordre de grandeur.
- « Qui libère la mémoire ? » → Celui qui reçoit le résultat appelle dijkstra_result_free ; valgrind le vérifie dans la CI.
-->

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

<!--
DIAPO 7 — DEUX VERSIONS, ET COMMENT ON SAIT QUE C'EST JUSTE (partie 3, environ 30 s)

TEXTE ORAL
On a deux versions. La première cherche le minimum en parcourant tout le tableau : V au carré. La deuxième utilise un tas binaire, qui donne le minimum en temps logarithmique : V plus E, fois log V. Quand une distance s'améliore, on réinsère le nœud et on ignore l'ancienne copie : c'est la lazy deletion.
(Montrer la courbe.) Sur notre plus grande carte, le tas fait une requête en 0,29 milliseconde contre 16,7 : 57 fois plus rapide.
Pour la correction, on compare à un oracle qui énumère tous les chemins, sur 100 petits graphes aléatoires : zéro écart. Toutes nos mesures sont des médianes de 5 répétitions, avec une graine fixe.

TRANSITION
Dijkstra explore dans toutes les directions. A étoile corrige ça.

À SAVOIR
- Courbe B1 (benchmarks/figures/b1_temps.png), échelle log : 4 courbes. V1 O(V²) ; avec tas (toute la carte) ; arrêté à la cible ; A*. 100 paires aléatoires par taille, graine 42.
- Graphe creux : E ≈ 3 V, donc (V + E) log V reste proche de V log V, très en dessous de V².
- L'oracle exhaustif (tests/test_oracle.c) essaie tous les chemins simples sur des graphes de 2 à 7 nœuds (exponentiel, donc petits graphes) et compare les trois versions. Plus des tests sur le graphe jouet (toy1.expected) et des cas limites (inatteignable, source invalide, source = cible).
- Mesures : CLOCK_MONOTONIC, médiane de 5 répétitions, compilation -O2, graine 42 (générateur maison xorshift, pas rand(), pour avoir les mêmes tirages sur toutes les machines).

QUESTIONS PROBABLES
- « Pourquoi garder la version O(V²) ? » → Pour le benchmark : montrer que la structure de données change l'ordre de grandeur. Sur un graphe très dense, elle serait même meilleure.
- « 57 fois, alors que la théorie prédit plus ? » → Les constantes : le tas a un coût par opération, et chaque requête alloue et initialise ses tableaux en O(V).
- « Comment savez-vous que c'est juste ? » → Oracle exhaustif, distances connues du CLRS, et les trois versions doivent être d'accord.
-->

---

<!-- header: "04 · A*" -->

# A\* : Dijkstra avec une boussole

- `f(n) = g(n) + h(n)` : distance parcourue `g` + vol d'oiseau `h` (Haversine) jusqu'à la cible
- Hart, Nilsson et Raphael (1968) : optimal si `h` ne surestime jamais

<div class="wide"><img src="img/noeuds_explores.png" alt="Nœuds traités par Dijkstra et par A* de Bellecour à la gare Part-Dieu"></div>
<div class="note">Une requête, Bellecour → gare Part-Dieu (2 453 m) sur R = 4 000 m : celle de la démo</div>

<!--
DIAPO 8 — A* : DIJKSTRA AVEC UNE BOUSSOLE (partie 4, environ 30 s)

TEXTE ORAL
A étoile, c'est Dijkstra avec une boussole. À la distance parcourue, on ajoute une estimation du reste : le vol d'oiseau jusqu'à la cible. (Montrer l'image.) Sur la requête de la démo, Dijkstra s'étend en disque, A étoile file vers la cible.

À SAVOIR
- f(n) = g(n) + h(n). g : distance réellement parcourue depuis la source. h : estimation du reste, ici la distance à vol d'oiseau (formule de Haversine, sur la sphère, rayon 6 371 009 m comme OSMnx).
- Le tas trie par f au lieu de g : on traite d'abord les nœuds qui semblent sur le bon chemin.
- Figure : Bellecour → gare Part-Dieu sur la carte de 4 000 m (5 344 nœuds), 2 453 m. Dijkstra traite 1 588 nœuds (un disque), A* 272 (un couloir vers la cible). C'est une seule requête : la moyenne sur 100 paires est sur la diapo suivante.
- Hart, Nilsson et Raphael (1968) : l'article fondateur d'A*.

QUESTIONS PROBABLES
- « 1 588 ici, mais 2 492 en moyenne dans le benchmark ? » → Pas la même mesure : une requête précise contre la moyenne de 100 paires tirées au hasard.
- « Pourquoi Haversine et pas Euclide ? » → Les coordonnées sont des latitudes et longitudes ; Haversine donne la vraie distance sur la Terre.
-->

---

# Pourquoi c'est encore optimal

- **Admissible** : une route est au moins aussi longue que la ligne droite
- **Consistante** : `h(u) ≤ w(u,v) + h(v)`, donc pas de réouverture
- Arrêt quand la cible **sort** du tas
- Même distance que Dijkstra sur toutes nos requêtes (à 1e-9 près)

<div class="key">À requête égale (arrêt à la cible pour les deux), A* traite 23 % des nœuds de Dijkstra sur 5 344 nœuds (584 contre 2 492), pour un temps divisé par 2</div>

<div class="note">Le gain grandit avec la carte : 37 % des nœuds à 500 m, 34 % à 1 000 m, 25 % à 2 000 m. À 500 m, A* est même plus lent (2,7 contre 1,9 µs) : calculer h coûte plus que les nœuds évités.</div>

<!--
DIAPO 9 — POURQUOI C'EST ENCORE OPTIMAL (partie 4, environ 45 s)

TEXTE ORAL
On ne perd pas l'optimalité, parce qu'une route n'est jamais plus courte que la ligne droite : l'estimation ne surestime jamais. C'est le résultat de Hart, Nilsson et Raphael, en 1968. On l'a vérifié : A étoile et Dijkstra trouvent toujours la même distance.
En comparant avec un Dijkstra lui aussi arrêté à la cible, A étoile traite 23 % des nœuds sur notre plus grande carte, et va deux fois plus vite. Sur la plus petite, il est même un peu plus lent : calculer l'estimation coûte plus que les nœuds évités.

TRANSITION
On sait aller d'un point à un autre. Passons à plusieurs clients.

À SAVOIR
- Admissible : h ne surestime jamais la distance restante. Garantit que A* trouve le plus court chemin.
- Consistante : pour toute arête u→v, h(u) ≤ poids(u,v) + h(v) (inégalité triangulaire). Plus fort : un nœud figé n'est jamais rouvert. Haversine est consistante.
- Arrêt quand la cible sort du tas, comme pour Dijkstra.
- Vérification : 1 000 paires par carte, même distance qu'avec Dijkstra à 1e-9 près (tests/test_astar.c et benchmarks).
- Chiffres (B1) : 23 % des nœuds sur 5 344 nœuds (584 contre 2 492), 25 % à 2 000 m, 34 % à 1 000 m, 37 % à 500 m. Temps divisé par 2 sur la plus grande carte ; à 500 m, 2,7 µs pour A* contre 1,9 µs : calculer h coûte plus que les nœuds évités.
- Comparaison équitable : A* s'arrête à la cible, donc on le compare à un Dijkstra arrêté à la cible.

QUESTIONS PROBABLES
- « Pourquoi Haversine est admissible ? » → Une rue est au moins aussi longue que le vol d'oiseau entre ses extrémités, donc tout chemin aussi.
- « Pourquoi avez-vous modifié des longueurs de rues ? » → Des arrondis rendaient quelques rues plus courtes que le vol d'oiseau, d'environ 1e-10 m. On les remonte d'au plus 1e-9 m pour garder A* exact.
- « A* est-il toujours plus rapide ? » → Non : au pire il explore autant que Dijkstra et calcule h en plus.
-->

---

<!-- header: "05 · TSP" -->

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

<!--
DIAPO 10 — DE LA MATRICE À LA TOURNÉE (partie 5, environ 1 min)

TEXTE ORAL
On range le dépôt en case 0 et les clients ensuite, tirés avec une graine fixe. Un Dijkstra par point, arrêté dès que tous les autres points sont sortis du tas, donc avec leur distance définitive, remplit la matrice des distances.
Pour la tournée, on commence par le plus proche voisin : toujours aller au client non visité le plus proche. C'est rapide, mais les trajets finissent par se croiser. (Montrer le schéma.) 2-opt les décroise : on remplace deux arêtes par les deux autres possibles, en parcourant le morceau du milieu à l'envers, et on garde si c'est plus court. On recommence jusqu'à ce que plus rien n'améliore.

À SAVOIR
- Matrice (N+1) × (N+1) (src/distance_matrix.c), tableau à plat d[i*size + j], dépôt en 0. Dépôt = nœud le plus proche de Bellecour ; clients tirés avec la graine 42 (src/points.c).
- Un Dijkstra multi-cibles par point (arrêt quand tous les points sont figés). La matrice est rendue exactement symétrique (minimum des deux sens, qui ne diffèrent qu'au dernier chiffre).
- Plus proche voisin : O(N²).
- 2-opt (src/tsp.c) : pour deux arêtes (b,e) et (c,f) qui se croisent, on les remplace par (b,c) et (e,f) en retournant le segment entre les deux. Gain = d(a,b) + d(c,e) − d(a,c) − d(b,e) : 4 distances seulement, parce que la matrice est symétrique (le segment retourné a la même longueur). On accepte un échange si le gain dépasse 1e-9 fois la longueur (sinon les arrondis feraient boucler). On s'arrête à un minimum local.
- La matrice est l'étape la plus coûteuse : 63 ms pour 200 clients (B2), contre 0,15 ms pour la tournée.

QUESTIONS PROBABLES
- « Pourquoi le graphe non orienté ? » → Pour une matrice symétrique : sinon le gain du 2-opt ne se calcule pas en 4 distances.
- « Pourquoi ne pas lancer un A* par paire ? » → Il faudrait N² requêtes ; un Dijkstra par point donne d'un coup les distances vers tous les autres.
-->

---

# Est-ce que c'est bon ?

- Optimum exact par **Held-Karp** (`O(N² · 2^N)`) jusqu'à 15 points
- **berlin52** : 52 lieux de Berlin, une instance de référence de la TSPLIB (la bibliothèque publique de problèmes de TSP), dont l'optimum est connu : 7 542
- 52 points, c'est trop pour Held-Karp : berlin52 donne quand même un écart à l'optimum

| berlin52 | Longueur | Écart à l'optimum | Temps |
|---|---|---|---|
| Plus proche voisin | 8 980 | +19,1 % | 1,2 µs |
| NN + 2-opt | 8 060 | +6,9 % | 4,7 µs |

- Sur Lyon, 10 tirages de 15 points : NN à 10,9 % de l'optimum en moyenne, 2-opt à 0,7 %, et optimal dans 5 cas sur 10

<!--
DIAPO 11 — EST-CE QUE C'EST BON ? (partie 5, environ 45 s)

TEXTE ORAL
Pour juger, il faut l'optimum. Held-Karp le calcule exactement, mais il est exponentiel, donc limité à 15 points. Sur dix tirages de 15 points à Lyon, 2-opt est à 0,7 % de l'optimum en moyenne, et le trouve une fois sur deux.
Pour aller au-delà de 15 points, on prend berlin52 : 52 lieux de Berlin, une instance de référence de la TSPLIB, la bibliothèque publique de problèmes de TSP, dont l'optimum est connu. Le plus proche voisin est 19 % au-dessus de cet optimum, et 2-opt descend à 7 %. Il s'arrête sur un minimum local : il ne garantit pas l'optimum.

TRANSITION
Mais un camion a une capacité. C'est le CVRP.

À SAVOIR
- Held-Karp (programmation dynamique) : cost[ensemble][k] = plus court chemin qui part du dépôt, visite exactement les clients de l'ensemble (codé en bits) et finit en k. Temps O(N² · 2^N), mémoire O(N · 2^N) : 1,8 Mo pour 15 points, environ 4,5 ms.
- berlin52 : 52 lieux de Berlin (Grötschel), optimum publié 7 542, relu sur le site TSPLIB. Distances euclidiennes arrondies à l'entier, comme TSPLIB, dans les unités du fichier (pas des mètres).
- Chiffres (B3) : berlin52, NN 8 980 (+19,1 %) en 1,2 µs ; NN + 2-opt 8 060 (+6,9 %) en 4,7 µs. Lyon, 10 tirages de 15 points (graines 42 à 51) : NN à 10,9 % en moyenne, 2-opt à 0,7 %, optimal 5 fois sur 10.

QUESTIONS PROBABLES
- « 2-opt donne-t-il l'optimum ? » → Non, il s'arrête sur un minimum local ; on mesure l'écart avec Held-Karp et berlin52.
- « Pourquoi Held-Karp seulement jusqu'à 15 points ? » → Temps en N² · 2^N et mémoire en N · 2^N : à 30 points, des dizaines de gigaoctets.
- « Pourquoi +6,9 % sur berlin52 mais 0,7 % sur Lyon ? » → 51 clients contre 14 : plus il y a de points, plus le 2-opt a de chances de rester bloqué loin de l'optimum.
-->

---

<!-- header: "06 · CVRP" -->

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

<!--
DIAPO 12 — CVRP : CLARKE & WRIGHT (partie 6, environ 1 min)

TEXTE ORAL
Chaque client a une demande, chaque camion une capacité. Clarke et Wright part d'un camion par client, en aller-retour. (Montrer le schéma.) Si un même camion enchaîne i et j, on évite le retour de i au dépôt et l'aller vers j, et on ajoute le trajet de i à j : c'est l'économie.
On trie les économies de la plus grande à la plus petite, et on fusionne dans cet ordre, si i et j sont au bout de deux tournées différentes et si la charge tient dans le camion.

À SAVOIR
- Économie : s(i, j) = d(0, i) + d(0, j) − d(i, j). Exemple : deux clients à 10 km du dépôt et à 1 km l'un de l'autre. Deux allers-retours font 40 km, une tournée 21 km : économie de 19 km. Grande pour des clients proches entre eux et loin du dépôt.
- Les trois conditions de fusion (src/vrp.c) : tournées différentes ; i et j en bout de tournée (un client au milieu a déjà ses deux voisins) ; charge totale ≤ capacité.
- Algorithme glouton : une fusion n'est jamais remise en cause. O(N² log N), dominé par le tri des économies. Version « parallèle » (la liste est parcourue une fois et on fusionne n'importe quelles tournées).
- Tournées en listes doublement chaînées ; on retourne une tournée si besoin pour coller la fin de l'une au début de l'autre (possible car la matrice est symétrique).
- Demandes : entiers de 1 à 10, graine 42 + 1 = 43 (avec la même graine que les points, la demande dépendait du numéro du nœud). Capacité par défaut 60. Flotte libre : le nombre de camions est un résultat.

QUESTIONS PROBABLES
- « Que se passe-t-il si i est au milieu d'une tournée ? » → La fusion est refusée : i a déjà deux voisins.
- « Le nombre de camions est-il imposé ? » → Non, on minimise la distance totale.
- « Pourquoi trier par économie décroissante ? » → On fait d'abord les regroupements qui font gagner le plus.
-->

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

<!--
DIAPO 13 — OR-OPT, VÉRIFICATIONS ET RÉSULTATS (partie 6, environ 45 s)

TEXTE ORAL
Or-opt améliore ensuite en déplaçant un à trois clients vers une meilleure place, dans la même tournée ou dans une autre. Chaque solution est vérifiée automatiquement : chaque client servi une fois, capacité respectée.
Sur l'instance publique A-n32-k5, l'optimum est 784. Clarke et Wright est à 7,4 % au-dessus, Or-opt à 5,5 %, avec 5 camions comme l'optimum, en quelques dizaines de microsecondes.

TRANSITION
On vous montre tout ça en direct.

À SAVOIR
- Or-opt (src/vrp.c, move_segment) : on prend un segment de 1 à 3 clients consécutifs et on essaie de le mettre ailleurs, dans la même tournée ou une autre, à l'endroit ou à l'envers. Gain = ce qu'on économise en le retirant − ce que coûte son insertion. On accepte si le gain dépasse 1e-9 fois la distance de départ et si le camion d'arrivée a la place. On recommence jusqu'à ce que plus rien ne bouge (minimum local). Une tournée vidée disparaît, ce qui supprime un camion.
- Pourquoi : Clarke & Wright est glouton ; Or-opt corrige les fusions maladroites et déplace des clients bloqués au milieu d'une tournée.
- vrp_check : chaque client servi exactement une fois, chaque tournée sous la capacité. Utilisé par les tests et par les benchmarks.
- A-n32-k5 (CVRPLIB, jeu A, Augerat 1995) : 31 clients, capacité 100, optimum publié 784 avec 5 véhicules, relu sur le site CVRPLIB. Distances euclidiennes arrondies à l'entier.
- Chiffres (B4) : C&W 842 (+7,4 %), 5 camions, 12,3 µs ; + Or-opt 827 (+5,5 %), 5 camions, 18,8 µs. test_vrp vérifie 842, 827 et 5 véhicules.

QUESTIONS PROBABLES
- « Or-opt peut-il changer un client de camion ? » → Oui, si le camion d'arrivée a la capacité.
- « 5,5 %, c'est bien ? » → Pour une heuristique constructive plus une amélioration locale, en quelques microsecondes, oui ; il faudrait une métaheuristique pour descendre plus bas.
-->

---

<!-- _class: lead -->

<!-- header: "07 · Démo" -->

# Démo

```sh
./demo.sh
```

1. Bellecour → gare Part-Dieu avec Dijkstra : 2 453 m, environ 1 600 nœuds traités
2. Même requête avec A\* : même distance, moins de 300 nœuds
3. Une tournée de 12 clients : 22,1 km, puis 17,8 km après 2-opt, pour un optimum à 17,2 km
4. 30 clients, camions de capacité 60 : 4 tournées, 33,6 km

<!--
DIAPO 14 — DÉMO (partie 7, environ 1 min 30)

AVANT : terminal déjà ouvert à la racine du dépôt, police agrandie, Docker lancé. Ne jamais supprimer build/ depuis le Mac. Lancer ./demo.sh, puis Entrée avant chaque étape.

TEXTE ORAL
Étape 1, Dijkstra, Bellecour vers gare Part-Dieu : De Bellecour à la gare Part-Dieu, Dijkstra trouve 2 453 mètres, en traitant environ 1 600 nœuds.
Étape 2, même requête avec A étoile : Avec A étoile, même distance, mais moins de 300 nœuds. Six fois moins.
Étape 3, TSP, 12 clients : 12 livraisons. Le plus proche voisin fait 22 kilomètres, 2-opt 17,8, et l'optimum exact 17,2. On est à 3,5 %.
Étape 4, CVRP, 30 clients : 30 livraisons, camions de capacité 60. 33,6 kilomètres en 4 tournées, calculées en quelques millisecondes.
Revenir aux diapos.

SI LA DÉMO PLANTE : ne pas chercher à corriger. Dire « on passe à la vidéo de la démo » et lancer la vidéo de secours.

À SAVOIR — SORTIES EXACTES ATTENDUES
- Étape 1 : lro path data/osm/lyon_4000/edges.csv 285 5135 → distance = 2453.35 m, nœuds traités = 1588.
- Étape 2 : même commande + --astar data/osm/lyon_4000/nodes.csv → même distance, nœuds traités = 272.
- Étape 3 : lro tsp data/osm/lyon_2000 --points 12 --seed 42 → NN 22138.31 m, 2-opt 17798.51 m, optimum 17202.67 m, écart 3,46 %.
- Étape 4 : lro cvrp data/osm/lyon_2000 --points 30 --capacity 60 --seed 42 → C&W 33957.34 m, Or-opt 33610.68 m, 4 véhicules.
- Nœuds 285 et 5135 : les plus proches de la place Bellecour et de la gare Part-Dieu.
- Les temps affichés sont une seule mesure (ordre de grandeur) ; les chiffres des diapos viennent des benchmarks. Les chiffres de la démo ne sont pas dans les CSV (configurations différentes), mais se reproduisent avec ./demo.sh.
- Tout tourne dans l'image Docker déjà construite, sans réseau.
-->

---

<!-- header: "08 · Bilan" -->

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

<!--
DIAPO 15 — BILAN : LE COMPROMIS QUALITÉ / TEMPS (partie 8, environ 30 s)

TEXTE ORAL
On a une chaîne complète, de la carte jusqu'aux tournées, testée et mesurée. Trois leçons : la structure de données change l'ordre de grandeur, une heuristique admissible accélère sans rien perdre, et une amélioration locale gagne beaucoup pour presque rien. (Montrer la figure.) Sur la vraie carte, c'est la matrice qui coûte : 63 millisecondes pour 200 clients, contre 0,15 pour la tournée.

À SAVOIR
- Leçon 1 (structure de données) : tas binaire, 57 fois plus rapide que la version O(V²) sur 5 344 nœuds.
- Leçon 2 (heuristique admissible) : A* garde l'optimalité et traite 23 % des nœuds.
- Leçon 3 (amélioration locale) : 2-opt, −10 % de longueur pour 3,4 µs de plus sur berlin52 ; Or-opt, de 842 à 827 sur A-n32-k5.
- Figure compromis.png : écart à l'optimum (vertical) selon le temps de calcul (horizontal, en µs, échelle log). Chaque flèche part de la méthode constructive (NN, C&W) vers l'amélioration (2-opt, Or-opt).
- Matrice : 63 ms pour 200 clients (B2) ; tournée TSP 0,15 ms, CVRP 1,4 ms (B3, B4).
- Attention au vocabulaire : « heuristique » désigne aussi NN, 2-opt et C&W, qui ne garantissent rien ; seule l'heuristique admissible d'A* garde l'optimalité.

QUESTIONS PROBABLES
- « Peut-on comparer TSP et CVRP sur la même figure ? » → Instances différentes : la figure montre surtout le même schéma, constructive puis amélioration.
- « Mesurer à la microseconde, c'est fiable ? » → Chaque mesure enchaîne les appels pendant au moins 1 ms, après échauffement, et on prend la médiane de 5.
-->

---

# Limites et suites

- Sens uniques ignorés ; distance et non temps de trajet
- Demandes synthétiques, pas de fenêtres horaires
- Minimum local pour 2-opt et Or-opt
- Suites : Contraction Hierarchies (Geisberger et al., 2008), vitesses OSM, recuit simulé

<!--
DIAPO 16 — LIMITES ET SUITES (partie 8, environ 20 s)

TEXTE ORAL
Nos limites : pas de sens uniques, la distance plutôt que le temps, des demandes simulées, et des minima locaux. Pour aller plus loin : les Contraction Hierarchies des GPS actuels, et le recuit simulé.

À SAVOIR
- Sens uniques : la structure C est orientée, il suffirait d'exporter chaque sens séparément ; mais la matrice deviendrait asymétrique et le gain du 2-opt ne se calculerait plus en 4 distances.
- Temps de trajet : il faudrait les vitesses OSM ; Haversine resterait admissible en divisant par la vitesse maximale.
- Contraction Hierarchies (Geisberger et al., 2008) : on prépare le graphe une fois en ajoutant des raccourcis, puis chaque requête explore très peu de nœuds. Utile pour la matrice (beaucoup de requêtes sur la même carte).
- Recuit simulé : une métaheuristique qui accepte parfois une solution moins bonne pour sortir des minima locaux.
-->

---

<!-- _class: lead -->
<!-- _paginate: false -->

<!-- header: "" -->

# Merci

Questions ?

<!--
DIAPO 17 — MERCI (partie 8)

TEXTE ORAL
Merci. On est prêts pour vos questions.

RÉPONSES EN 30 SECONDES
- Poids négatifs ? L'invariant tombe ; il faudrait Bellman-Ford ; nos poids sont des longueurs.
- Lazy deletion ? Pas de decrease-key dans un tas binaire ; on réinsère, toujours en E log V.
- Haversine admissible ? Une rue est au moins aussi longue que le vol d'oiseau ; consistante, donc pas de réouverture.
- A* toujours plus rapide ? Non, à 500 m il est un peu plus lent (2,7 contre 1,9 µs).
- Arrêt à la cible ? À la découverte, un meilleur chemin peut exister ; une fois figée, non.
- Longueurs modifiées ? Arrondis de 1e-10 m ; remontées d'au plus 1e-9 m pour garder A* exact.
- Graphe non orienté ? Matrice symétrique, gain du 2-opt en 4 distances.
- 2-opt optimal ? Non, minimum local ; on mesure avec Held-Karp et berlin52.
- Held-Karp limité à 15 ? N² · 2^N en temps, N · 2^N en mémoire.
- Économie de Clarke & Wright ? s(i, j) = d(0,i) + d(0,j) − d(i,j).
- Nombre de camions imposé ? Non, c'est un résultat.
- Comment savez-vous que c'est juste ? Oracle exhaustif, A* égal à Dijkstra, Held-Karp et berlin52, vrp_check, valgrind dans la CI.
- Mesures ? Même machine, -O2, CLOCK_MONOTONIC, 5 répétitions, médiane, graine 42.
- Reproductible ? Graine 42 (43 pour les demandes), cartes gelées et datées, image Docker commune.
- Pourquoi le C ? Imposé ; on gère la mémoire, pas de runtime qui brouille les temps.
- Tas binaire ? Arbre dans un tableau, minimum en case 0, ajout et retrait en log n.
- Liste d'adjacence ? Chaque nœud garde la liste de ses arêtes ; mémoire V + E au lieu de V².
-->

---

<!-- header: "Annexe" -->

# Annexe : tournée sur Lyon (12 clients)

<div class="wide"><img src="img/tsp_nn_2opt.png" alt="Tournée du plus proche voisin puis après 2-opt"></div>
<div class="note">R = 2 000 m, graine 42. Optimum (Held-Karp) : 17,2 km, le 2-opt est à +3,5 %. Le tracé suit les rues.</div>

<!--
ANNEXE — TOURNÉE SUR LYON (12 clients), à montrer si on pose une question sur le TSP

- C'est l'étape 3 de la démo : carte de 2 000 m, graine 42, 12 clients.
- Plus proche voisin 22,1 km, 2-opt 17,8 km, optimum Held-Karp 17,2 km : le 2-opt est à +3,5 %.
- Le tracé suit les vraies rues : entre deux clients, plus court chemin calculé sur le graphe (scripts/plot_route.py, à partir de lro --export).
- On voit les croisements de la tournée NN disparaître après 2-opt.
-->

---

# Annexe : tournées CVRP sur Lyon (30 clients)

<div class="wide"><img src="img/cvrp.png" alt="Quatre tournées CVRP" style="max-height:440px"></div>
<div class="note">R = 2 000 m, graine 42, capacité 60 : 4 véhicules</div>

<!--
ANNEXE — TOURNÉES CVRP SUR LYON (30 clients), à montrer si on pose une question sur le CVRP

- C'est l'étape 4 de la démo : carte de 2 000 m, graine 42 (43 pour les demandes), capacité 60.
- Clarke & Wright + Or-opt : 33,6 km en 4 tournées (une couleur par camion), toutes partent du dépôt (carré noir) et y reviennent.
- Chaque tournée est un secteur : Clarke & Wright regroupe des clients proches entre eux et loin du dépôt.
-->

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

<!--
ANNEXE — COMPLEXITÉS

- Dijkstra V1 O(V²) : V fois une recherche linéaire du minimum.
- Dijkstra avec tas O((V+E) log V) : chaque nœud sort une fois, chaque arête peut réinsérer un nœud, chaque opération du tas en log V.
- A* : même pire cas que Dijkstra (h = 0), beaucoup moins en pratique.
- Matrice O(N (V+E) log V) : un Dijkstra par point. Mémoire O(N²).
- Plus proche voisin O(N²). 2-opt et Or-opt O(N²) par passe (le nombre de passes n'est pas borné simplement).
- Held-Karp O(N² 2^N) en temps, O(N 2^N) en mémoire.
- Clarke & Wright O(N² log N), dominé par le tri des N(N−1)/2 économies ; mémoire O(N²).
-->

---

# Annexe : protocole de mesure

- Même machine (Apple M3 Pro, conteneur Linux aarch64), image Docker du projet, compilation `-O2`
- `CLOCK_MONOTONIC`, 5 répétitions, médiane
- Graine 42 (générateur maison) pour les points, les paires et les demandes
- Données OSM figées : date d'extraction et version d'OSMnx dans `meta.txt`
- Environnement détaillé dans `benchmarks/ENV.md`

<!--
ANNEXE — PROTOCOLE DE MESURE

- Même machine (Apple M3 Pro, conteneur Linux aarch64), image Docker du projet, compilation -O2 (benchmarks/ENV.md).
- CLOCK_MONOTONIC (horloge qui avance toujours), 5 répétitions, médiane (moins sensible qu'une moyenne à une mesure ratée).
- Mesures très courtes (TSP, CVRP) : chaque répétition enchaîne les appels pendant au moins 1 ms puis divise, après un appel d'échauffement ; l'horloge avance par pas d'environ 40 ns sous Docker sur Mac.
- Graine 42 (générateur maison xorshift64) pour les points, les paires et les demandes (43).
- Données OSM gelées et datées (meta.txt). Relancer : sh benchmarks/run.sh dans Docker (environ 15 s) ; les qualités sont identiques, seuls les temps bougent de quelques pourcents.
- Garde-fous : le programme s'arrête si deux algorithmes donnent des distances différentes ou si une solution est invalide.
-->
