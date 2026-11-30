# 6. CVRP — plusieurs véhicules à capacité limitée

Orateur : à définir — 2 min · Vocabulaire : [[glossaire]]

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

> Avec plusieurs camions, il faut décider qui livre qui. L'heuristique de Clarke et Wright part d'une solution absurde : un camion par client, qui fait l'aller-retour. Ensuite on se demande combien on économise si un même camion enchaîne deux clients i et j : on évite un retour et un aller, et on ajoute le trajet de i à j. On trie ces économies et on fusionne les tournées dans cet ordre, tant que le camion n'est pas plein.
>
> Ensuite Or-opt déplace des petits groupes de un à trois clients vers une meilleure position. Les demandes des clients sont tirées au hasard avec une graine fixe, pour que les résultats soient reproductibles. On vérifie automatiquement que chaque client est servi une fois et que la capacité est respectée.

## À préparer

- [x] Schéma de l'économie : `figures/schema_economie.png` (diapo 11).
- [x] Tournées en couleurs sur Lyon : `figures/cvrp.png` (annexe).
- [x] Tableau B4 sur A-n32-k5 (diapo 12).

## À vérifier

- [ ] L'optimum de `A-n32-k5` (784, écrit dans le `COMMENT` du fichier) : à relire sur le site CVRPLIB et à dater dans `data/cvrplib/README.md` (#17). Le site n'a pas répondu depuis le réseau pro.
- [x] Paramètres par défaut : demandes entières entre 1 et 10, Q = 60, graine 42 (graine + 1 pour les demandes, voir #25).

## Transition

> Plutôt que d'autres chiffres, on vous montre l'outil en direct.
