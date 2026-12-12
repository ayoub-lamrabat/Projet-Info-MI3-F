# Crash Tech

Projet de C, pré-ING2 CY Tech 2026-2027.
Anthony TAILLARD, Ayoub LAMRABAT, Thomas PELLETIER

Le programme lit le fichier csv des accidents de la route en France (2005-2024) et affiche des stats.
## Contenu
```
YEAR_DATA.c
YAER_DATA.H
AGE_DATA.c
AGE_DATA.h
CRASH_DATA.c
CRASH_DATA.h
place.c
place.h
```
## Compiler

```
make
```

Pour supprimer les fichiers créés : `make clean`

## Lancer

On donne le mode puis le fichier csv :

```
./crashTech YEAR_DATA data.csv
./crashTech AGE_DATA data.csv
./crashTech CRASH_DATA data.csv
./crashTech place data.csv
```

On peut mettre plusieurs modes à la suite, le fichier csv est toujours le dernier argument :

```
./crashTech YEAR_DATA AGE_DATA CRASH_DATA place data.csv
```

## Les modes

YEAR_DATA : on choisit une année entre 2005 et 2024, ça affiche le nombre d'accidents, d'indemnes, de tués, de blessés graves et de blessés légers. Ensuite on peut afficher la pire et la meilleure année (1 pour oui, 0 pour non).

AGE_DATA : pyramide des âges. Le programme demande le genre (0 tous, 1 homme, 2 femme, 3 autre), puis le type de personne (0 tous, 1 conducteur, 2 passager, 3 piéton, 4 autre), puis un âge à repérer dans la pyramide (0 à 120, ou -1 pour aucun).

CRASH_DATA : on donne l'année et le collision_id d'un accident, ça affiche les véhicules et leurs victimes. Taper 0 comme année pour quitter.

place : pourcentage de morts qui étaient passager avant.

## Bonus

- pire et meilleure année dans YEAR_DATA
- mode place
