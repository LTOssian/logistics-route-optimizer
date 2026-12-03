# 6. CVRP — plusieurs véhicules à capacité limitée

Orateur : à définir — 1 min 45 · Vocabulaire : [[glossaire]]

## Message clé

Clarke & Wright fusionne des allers-retours en tournées tant que la capacité le permet. Or-opt améliore ensuite en déplaçant de petits groupes de clients.

## Diapos

**Diapo 11 — Clarke & Wright (1964)**

- Départ : un aller-retour dépôt → client → dépôt par client.
- Économie de servir `i` et `j` dans la même tournée : `s(i, j) = d(0, i) + d(0, j) − d(i, j)`.
- On trie les économies par ordre décroissant et on fusionne deux tournées si `i` et `j` sont à leurs extrémités et que la charge totale ne dépasse pas Q.
- Complexité : `O(N² log N)` (le tri domine).
- Schéma : deux allers-retours fusionnés en une tournée.

**Diapo 12 — Or-opt, vérifications et résultats**

- Or-opt : déplacer un segment de 1 à 3 clients ailleurs, dans la même tournée ou dans une autre si la capacité le permet. On garde si la distance totale baisse.
- Objectif : distance totale minimale. Le nombre de véhicules est un résultat, pas une contrainte.
- Contrôles automatiques : chaque client servi une fois, capacité respectée, toutes les tournées partent du dépôt et y reviennent.
- Instance publique `A-n32-k5` (CVRPLIB) : optimum publié 784, avec 5 véhicules et des distances euclidiennes arrondies à l'entier. On calcule notre distance avec la même règle d'arrondi. Écart (benchmark B4) : Clarke & Wright 842, soit +7,4 %, puis 827 après Or-opt, soit +5,5 %, avec 5 véhicules dans les deux cas.
- Petit tableau B4 : C&W puis C&W + Or-opt (distance, véhicules, temps).

## Texte oral

Version de référence, à dire avec ses mots (texte de Faustine).

*[Diapo 11 — CVRP : Clarke & Wright (1964)]*

> Chaque client a une demande, chaque camion une capacité. Clarke et Wright part d'un camion par client, en aller-retour. *(Montrer le schéma.)* Si un même camion enchaîne i et j, on évite le retour de i au dépôt et l'aller vers j, et on ajoute le trajet de i à j : c'est l'économie.
>
> On trie les économies de la plus grande à la plus petite, et on fusionne dans cet ordre, si i et j sont au bout de deux tournées différentes et si la charge tient dans le camion.

*[Diapo 12 — Or-opt, vérifications et résultats]*

> Or-opt améliore ensuite en déplaçant un à trois clients vers une meilleure place, dans la même tournée ou dans une autre. Chaque solution est vérifiée automatiquement : chaque client servi une fois, capacité respectée.
>
> Sur l'instance publique A-n32-k5, l'optimum est 784. Clarke et Wright est à 7,4 % au-dessus, Or-opt à 5,5 %, avec 5 camions comme l'optimum, en quelques dizaines de microsecondes.

## À préparer

- [x] Schéma de l'économie : `figures/schema_economie.png` (diapo 11).
- [x] Tournées en couleurs sur Lyon : `figures/cvrp.png` (annexe).
- [x] Tableau B4 sur A-n32-k5 (diapo 12).

## À vérifier

- [ ] L'optimum de `A-n32-k5` (784, écrit dans le `COMMENT` du fichier) : à relire sur le site CVRPLIB et à dater dans `data/cvrplib/README.md` (#17). Le site n'a pas répondu depuis le réseau pro.
- [x] Paramètres par défaut : demandes entières entre 1 et 10, Q = 60, graine 42 (graine + 1 pour les demandes, voir #25).

## Transition

> On vous montre tout ça en direct.

