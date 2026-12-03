# Soutenance — base de travail

Soutenance notée de 15 minutes, en français, avec démo live. Ce dossier sert de base pour le texte oral et les diapos (les diapos elles-mêmes sont sur la branche `presentation`).

Chaque note suit le même format :

- **Message clé** : la phrase que le prof doit retenir.
- **Diapos** : le contenu des diapos de la partie.
- **Texte oral** : brouillon à réécrire avec nos mots.
- **À préparer** : schémas, chiffres, captures.

Tous les chiffres viennent des benchmarks (phase 7, `benchmarks/results/` sur `main`). On n'écrit aucun chiffre qui ne sort pas de ces fichiers.

## Déroulé (cible 11 min 15, marge pour les transitions et les imprévus)

| # | Partie | Diapos | Durée | Fin à |
|---|---|---|---|---|
| 1 | [[01_probleme\|Problème et modélisation]] | 1–2 | 1:00 | 1:00 |
| 2 | [[02_donnees_osm\|Des données OSM au graphe]] | 3–4 | 1:00 | 2:00 |
| 3 | [[03_dijkstra\|Dijkstra]] | 5–7 | 2:00 | 4:00 |
| 4 | [[04_astar\|A\*]] | 8–9 | 1:15 | 5:15 |
| 5 | [[05_tsp\|Matrice et TSP]] | 10–11 | 1:45 | 7:00 |
| 6 | [[06_cvrp\|CVRP]] | 12–13 | 1:45 | 8:45 |
| 7 | [[07_demo\|Démo live]] | 14 | 1:30 | 10:15 |
| 8 | [[08_conclusion\|Bilan, limites]] | 15–17 | 1:00 | 11:15 |

Les durées sont celles du texte oral de Faustine (une section « Texte oral » par note), qui sert de référence pour les répétitions.

Contrainte du cours (Algorithmie Comparative) : **tous les membres doivent connaître tout le projet**. Le professeur peut interroger n'importe qui sur n'importe quelle partie. Présenter ce qu'on a codé ne suffit donc pas : chacun doit savoir expliquer les huit parties, le code (voir [[code]]) et les chiffres.

Orateurs : à définir. Les parties sont réparties pour l'oral, mais chacun prépare aussi celles des autres. Les résultats sont montrés dans la partie de chaque algorithme ; le protocole et le détail des mesures sont dans [[annexe_benchmarks]] (diapos d'annexe, pour les questions).

Questions du prof : voir [[questions_jury]]. Vocabulaire : [[glossaire]]. Explication du code : [[code]].

## Fil rouge

Une entreprise livre N clients depuis un entrepôt à Lyon. On part de la carte réelle et on remonte étage par étage :

```
OpenStreetMap -> graphe -> plus court chemin -> matrice (N+1) x (N+1) -> tournée (TSP) -> tournées multi-véhicules (CVRP)
```

Chaque étage utilise le précédent. C'est ce qui structure la présentation et le code.

## Règles pour les diapos

- Une idée par diapo, 3 à 5 puces maximum.
- Un schéma ou une courbe vaut mieux qu'un paragraphe.
- Pas de code complet : au plus 10 lignes (la boucle de Dijkstra, le gain 2-opt).
- Chaque complexité annoncée doit pouvoir être justifiée à l'oral.
- Chaque orateur passe la parole au suivant par une phrase de transition (notée en fin de note).
