# Décisions

## Semaine 1 : répartition du travail

**Problème :** comment nous répartir le travail à deux ?

**Option A :** un responsable par module (règles, écran, tests, rapprochement).

**Option B :** tout faire ensemble, semaine par semaine, sans responsable fixe.

**Choix :** option A.

**Raison :** chacun sait ce dont il répond, et on peut montrer la part de chacun dans le rapport.

## Semaine 4 : boutons dessinés à la main ou widgets NKGui pour le premier écran

**Le problème.** L'écran doit montrer l'état réel du modèle et permettre de saisir
des opérations. L'énoncé demande NKGui (formulaire, tableau), mais je n'avais ni les
en-têtes de NKGui ni ceux de NkCanvasGuiApp : seulement le cours sur NKCanvas
(fenêtre, événements, formes, texte).

**Option A : attendre les en-têtes de NKGui** et construire directement le
formulaire de saisie et le tableau. Avantage : conforme à l'énoncé final.
Inconvénient : impossible d'écrire du code sans connaître l'API, avec le risque de
n'avoir aucun écran cette semaine.

**Option B : un premier écran avec NkRenderWindow**, des boutons dessinés avec
DrawFilledRect dont je teste le clic moi-même, et le clavier (D, R, T, U, C).
Avantage : tout est documenté dans le cours, et l'écran montre déjà l'état réel du
modèle. Inconvénient : pas de champ de saisie (les montants sont fixes : 20 000,
30 000, 10 000) et pas de vrai tableau.

**Le choix.** Option B.

**La raison.** Elle donne un écran qui fonctionne dès cette semaine : il compile avec
Jenga, il affiche les deux caisses et la liste des opérations, et il m'a permis de
faire ma première mesure du temps d'image (4446 images, moyenne 16,80 ms). Comme la
logique est séparée de l'écran (dossier regle/ sans aucune dépendance au kit),
remplacer les boutons par des widgets NKGui plus tard ne touchera pas au modèle.

**Conséquence.** Les boutons à montant fixe seront remplacés par un formulaire et un
tableau NKGui dès que j'aurai les en-têtes du module.
