#include <stdio.h>
#include <stdlib.h>
#include "YEAR_DATA.h"
#include "AGE_DATA.h"
#include "CRASH_DATA.h"
#include "place.h"
int main(int argc, char *argv[]){
	if (argc != 2){
		printf("Usage : %s fichier.csv \n", argv[0]);
		return 1;
	}
	char *fichier = argv[1];		//le fichier csv est donne en argument
	printf("==================================================================== \n");
	printf("CHOISIR LE TYPE DE STATISTIQUE : \n");
	printf("==================================================================== \n");
	printf(" 1 : statistiques d'accidents par année   \n");
	printf(" 2 : statistiques par rapport à l’âge des personnes impliquées dans les accidents  \n");
	printf(" 3 : données liées à un accident qui sera recherché par son année et son collision_id  \n");
	printf(" 4 : place du mort  \n");
	printf("==================================================================== \n");
	int a;
	
	while(scanf("%d",&a) != 1|| (a !=1 && a != 2 && a != 3 && a !=4)){
	printf("entrez soit 1 soit 2 soit 3 soit 4\n");
	int c;
	while ((c= getchar()) != '\n' && c != EOF){}
	}
	if (a== 1){
		tabinfos(fichier);		//fichier annee 
	}
	if (a==2){
		run_age_data(fichier);		//fichier age
	}
	if (a==3){
		run_crash_data(fichier);		//crash data
	}
	if (a==4){
		run_place_du_mort(fichier);		//place du mort
	}
	return 1;
}
