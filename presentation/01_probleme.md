# 1. Problème et modélisation

Orateur : à définir — 1 min · Vocabulaire : [[glossaire]]

## Message clé

Planifier des livraisons revient à enchaîner quatre problèmes de graphes classiques, chacun construit sur le précédent.

## Diapos

**Diapo 1 — Titre**

- Optimisation de tournées logistiques
- Noms complets des trois membres, nom du cours, date

**Diapo 2 — Le problème et sa modélisation**

- Un entrepôt, N clients avec une demande, des camionnettes de capacité Q.
- Trois questions : quel chemin entre deux adresses ? dans quel ordre livrer ? quel client dans quel camion ?
- Schéma : OpenStreetMap → graphe → plus court chemin → matrice → TSP → CVRP.
- Graphe G = (V, E) : intersections et rues, poids = longueur en mètres.

## Texte oral

Version de référence, à dire avec ses mots (texte de Faustine).

*[Diapo 1 — Titre]*

> Bonjour. Nous sommes Louisan, Sofia et Faustine, et on va vous présenter notre projet : l'optimisation de tournées de livraison sur le vrai réseau routier de Lyon.

*[Diapo 2 — Le problème et sa modélisation]*

> Une entreprise livre des clients depuis un entrepôt. Elle doit répondre à trois questions : par où passer entre deux adresses, dans quel ordre livrer, et quel client mettre dans quel camion.
>
> On modélise la ville comme un graphe : les intersections sont les nœuds, les rues sont les arêtes, avec leur longueur en mètres. *(Montrer le schéma.)* Puis on monte quatre étages, chacun construit sur le précédent : le plus court chemin, la matrice des distances entre clients, la tournée d'un véhicule, le TSP, et la répartition sur plusieurs véhicules, le CVRP.
>
> Ces deux derniers problèmes sont NP-difficiles : on utilise des heuristiques, et on mesure leur écart à l'optimum.

## À préparer

- [x] Schéma du pipeline : fait directement dans la diapo 2 (boîtes HTML).
- [x] Carte de la zone avec le dépôt et 30 clients : `figures/zone_clients.png` sur `main` (pas encore dans les diapos, à ajouter si on a la place).

## Transition

> Avant tout, il nous faut un graphe.

