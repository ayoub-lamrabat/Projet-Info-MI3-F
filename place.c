#include <stdio.h>
#include <stdlib.h>
#include "place.h"

#define TAILLE_LIGNE 512
#define GRAVITE_TUE 2
#define PLACE_PASSAGER_AVANT 2
//fonction principale de place.c
int run_place_du_mort(char *chemin_csv) {
	if (chemin_csv == NULL) {
	printf("Erreur : chemin du fichier CSV manquant.\n");
	return -1;
	}
	//ouvre le fichier 
	FILE *f = fopen(chemin_csv, "r");
	if (f == NULL) {
	printf("Erreur : impossible d'ouvrir le fichier CSV '%s'.\n", chemin_csv);
	return -1;
	}

    char ligne[TAILLE_LIGNE];

    //ne prend pas la premiere ligne 
    if (fgets(ligne, sizeof(ligne), f) == NULL) {
        printf("Erreur : fichier CSV vide ou illisible.\n");
        fclose(f);
        return -1;
    }

    int total_morts = 0;
    int morts_passager_avant = 0;
	//recupere les données ligne par ligne 
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        int place = 0;
        int gravite = 0;

        
        if (sscanf(ligne, "%*d;%*[^;];%*[^;];%d;%*d;%d", &place, &gravite) != 2) {
            continue;
        }
	
        if (gravite == GRAVITE_TUE) {
            total_morts++;
            if (place == PLACE_PASSAGER_AVANT) {
                morts_passager_avant++;
            }
        }
    }

    fclose(f);
	//affiche les infos de la place du mort et affiche le pourcentage de passager avant mort 
    printf("\n====================================================================\n");
    printf("PLACE DU MORT\n");
    printf("====================================================================\n");

    if (total_morts == 0) {
        printf("Aucune personne decedee dans le fichier.\n");
        return 0;
    }

    
    float morts_f = morts_passager_avant;
    float total_f = total_morts;
    float pct = 100 * morts_f / total_f;
    printf("Personnes decedees         : %d\n", total_morts);
    printf("Dont passagers avant       : %d\n", morts_passager_avant);
    printf("Pourcentage passager avant : %.2f%%\n", pct);

    return 0;
}
