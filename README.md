# Projet-Info-MI3-F
# Crash Tech

Projet en C – Pré-ING2 CY Tech, 2026-2027

Ce programme permet de voir des statistiques sur les accidents de la route en France entre 2005 et 2024. Les données viennent de l'Observatoire National de la Sécurité Routière (ONISR).

**Auteurs :** Anthony TAILLARD , Ayoub LAMRABAT , Thomas PELLETIER 

## Compilation

Il faut avoir `gcc` et `make`.

Pour compiler :

```
make
```

Pour supprimer les fichiers créés par la compilation :

```
make clean
```

## Lancer le programme

```
./crashTech
```

Un menu s'affiche. Il faut taper 1, 2 ou 3 pour choisir ce qu'on veut voir.

## Les fichiers de données

Le programme lit des fichiers CSV qui doivent être dans le même dossier que le programme :

- `cy_crash_tech_small_shuffled.csv` pour le choix 1
- `cy_crash_tech_big_sorted.csv` pour les choix 2 et 3

Dans ces fichiers, chaque ligne correspond à une victime et les colonnes sont séparées par des `;`.

## Les trois choix du menu

### Choix 1 : statistiques par année

On tape une année entre 2005 et 2024. Le programme affiche :

- le nombre d'accidents
- le nombre d'indemnes
- le nombre de tués
- le nombre de blessés graves
- le nombre de blessés légers

### Choix 2 : statistiques par âge

Le programme affiche une pyramide des âges (le pourcentage de victimes pour chaque âge). Il pose trois questions :

1. Le genre : 0 = tous, 1 = homme, 2 = femme, 3 = autres
2. Le type de personne : 0 = tous, 1 = conducteur, 2 = passager, 3 = piéton, 4 = autre
3. Un âge à mettre en évidence : un nombre de 0 à 120, ou -1 pour ne pas en choisir

Par exemple, pour voir les femmes qui étaient piétonnes, on choisit genre 2 puis type 3.

### Choix 3 : chercher un accident

On tape l'année puis le numéro de l'accident (`collision_id`). Le programme affiche :

- les véhicules de l'accident et leur type de trajet
- pour chaque véhicule, les victimes avec leur âge, leur genre et leur gravité

Si l'accident n'existe pas, le programme le dit. On peut faire plusieurs recherches. Pour quitter, on tape 0 comme année.

## Fichiers du projet

- `main.c` : le menu principal
- `YEAR_DATA.c` et `YEAR_DATA.h` : choix 1 (année)
- `AGE_DATA.c` et `AGE_DATA.h` : choix 2 (âge)
- `CRASH_DATA.c` et `CRASH_DATA.h` : choix 3 (accident)
- `Makefile` : pour compiler le projet

## Structures de données utilisées

- **Année** : un tableau de 20 cases, une case par année.
- **Âge** : une liste chaînée, un maillon par âge.
- **Accident** : un AVL où chaque nœud est un accident. Chaque accident contient une liste chaînée de véhicules, et chaque véhicule contient une liste chaînée de victimes.

Toute la mémoire allouée est libérée à la fin du programme. Si une erreur arrive (fichier introuvable par exemple), le programme affiche un message et s'arrête.

## Limitations

- Les noms des fichiers CSV sont écrits directement dans le code.
- 

## Bonus

- Choix 2 : on peut mettre en évidence un âge dans la pyramide.
-
