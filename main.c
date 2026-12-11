#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "YEAR_DATA.h"
#include "AGE_DATA.h"
#include "CRASH_DATA.h"
#include "place.h"
int main(int argc, char *argv[]){
	if (argc < 3){
		printf("Il faut quelque chose de ce type pour utiliser les commandes : %s YEAR_DATA ou AGE_DATA ou CRASH_DATA ou place fichier.csv \n", argv[0]);
		return 1;
	}
	char *fichier = argv[argc-1];		//le fichier csv est toujours le dernier argument
	int i;
	for (i = 1; i < argc-1; i++){
		if (strcmp(argv[i], "YEAR_DATA") == 0){
			tabinfos(fichier);		//fichier annee
		}
		else if (strcmp(argv[i], "AGE_DATA") == 0){
			run_age_data(fichier);		//fichier age
		}
		else if (strcmp(argv[i], "CRASH_DATA") == 0){
			run_crash_data(fichier);	//crash data
		}
		else if (strcmp(argv[i], "place") == 0){
			run_place_du_mort(fichier);	//place du mort
		}
		else{
			printf("Mode inconnu : %s \n", argv[i]);
		}
	}
	return 1;
}
