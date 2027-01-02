# Simulateur Stage 2+ E85

Ouvrez [stage2-simulator.html](stage2-simulator.html) dans Chrome, Edge ou Firefox. Le fichier fonctionne en local,
sans serveur, sans installation et sans connexion à la voiture. Le script [stage2-simulator.js](stage2-simulator.js)
contient les valeurs, les seuils et les scénarios.

![Simulateur Stage 2+](images/stage2-simulator.png)

## Ce que le simulateur reproduit

Les quatre écrans de la page Stage 2+ du NBT :

1. **Synthèse** : températures d'admission et d'huile, correction maximale des six cylindres, pression turbo,
   lambda et pression rail.
2. **Carburant et allumage** : pression d'alimentation basse, température carburant, lambda cible, avance
   d'allumage, correction lambda et adaptation lambda.
3. **Températures et pression** : huile de boîte, eau, tension batterie, air de suralimentation, température
   batterie et pression d'huile.
4. **Contexte moteur** : vitesse, température extérieure, régime, niveau d'huile, débit d'air et débit carburant.

Chaque curseur modifie la même lecture que celle demandée au calculateur. La pastille et le texte indiquent si la
valeur est dans la plage, à surveiller ou hors plage. Une valeur sans cible reste blanche. Le témoin **présent** de
chaque ligne permet de simuler un capteur ou une cible absente : la carte affiche alors `--` et reste blanche.

Le panneau de gauche ne montre que les réglages utiles à l'écran actif. La cible lambda est accessible sur les
écrans 1 et 2, car elle sert à juger la lambda sur le premier et s'affiche sur le second.

## Scénarios prêts à l'emploi

| Bouton | Ce qu'il montre |
|---|---|
| **WOT sain** | toutes les valeurs suivies sont dans les plages |
| **WOT limite** | chaque contrôle coloré passe en orange |
| **WOT hors plage** | chaque contrôle coloré passe en rouge |
| **Pompe BP faible** | pression carburant basse, lambda trop pauvre, rail bas et trims élevés |
| **Ralenti** | lambda volontairement non jugée sous 0,50 bar de suralimentation |
| **Capteurs absents** | cibles et capteurs manquants, tirets et couleurs neutres |

Les scénarios ne remplacent pas une cartographie : les valeurs sont des exemples pour vérifier l'affichage et les
seuils. Un réglage réel doit venir du tuner et du comportement de la voiture.

## Adresse directe

Le simulateur accepte deux paramètres dans l'URL :

- `ecran=1` à `ecran=4` pour ouvrir directement un écran ;
- `scenario=sain`, `limite`, `hors-plage`, `panne-bp`, `ralenti` ou `absent`.

Exemple :

```text
stage2-simulator.html?scenario=limite&ecran=2
```

## Valeurs et limites

Les conversions et les sources sont dans le [tableau des valeurs](../apps/dpf/README.md#values-and-their-sources).
Les seuils sont dans la section [Stage 2 and Stage 2+ checks](../apps/dpf/README.md#stage-2-and-stage-2-checks).
Ils sont identiques à ceux du programme embarqué et restent indicatifs : ils dépendent du carburant, du matériel et de
la cartographie.

Les deux corrections lambda viennent des facteurs DME `5806` et `5807`, affichés en pourcentage autour de 1,00. Ce ne
sont pas les paramètres OBD génériques STFT/LTFT. La teneur en éthanol et le retard d'allumage par cylindre ne sont
pas exposés par un simple DID `22` sur ce profil MEVD172Y : le simulateur ne les invente pas.

Sur le NBT, la pression carburant basse est arrondie à 0,1 bar et la lambda cible est affichée à deux décimales. Le
simulateur montre la valeur précise du curseur à côté de la carte.

## Vérifications

Le modèle JavaScript est vérifié sans navigateur :

```sh
node tools/test/stage2_simulator.js
```

Le rendu a aussi été contrôlé avec Chromium en mode sans interface, notamment avec les scénarios `limite` et
`absent`. Les tests C++ et le test du panneau restent la vérification du programme et des images embarquées :

```sh
tools/test/run_host_tests.sh
python3 -I apps/dpf/panel/test_panel.py
```

Le simulateur ne communique jamais avec le véhicule. Il ne remplace ni un essai routier ni la vérification des
échelles avec un outil de diagnostic.
