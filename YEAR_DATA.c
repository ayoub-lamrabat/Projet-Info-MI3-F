#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include "YEAR_DATA.h"

#define NB_ANNEE 20
#define PREMIERE_ANNEE 2005

//initialise le tableau
void initialiser_tab(Yeardata *tab){
	for(int i=0;i<NB_ANNEE;i++){
		tab[i].nb_accident=0;
		tab[i].indemnes=0;
		tab[i].tues=0;
		tab[i].blesse_grave=0;
		tab[i].blesse_leger=0;
		}
	}
//fonction pour faire le max entre 2 valeurs
int max(int a, int b){
	return (a>b) ? a : b ;
}
// permet de savoir quelle est la pire année et la meilleur en fonction de chaque gravité ou du nombre de mort 
void pire_meilleure_annee(Yeardata *tab){
	int pire_acc=0, meil_acc=0;
	int pire_tues=0, meil_tues=0;
	int pire_grave=0, meil_grave=0;
	int pire_indem=0, meil_indem=0;
	int pire_leger=0, meil_leger=0;

	for(int i=1;i<NB_ANNEE;i++){
		if(tab[i].nb_accident > tab[pire_acc].nb_accident) pire_acc=i;
		if(tab[i].nb_accident < tab[meil_acc].nb_accident) meil_acc=i;

		if(tab[i].tues > tab[pire_tues].tues) pire_tues=i;
		if(tab[i].tues < tab[meil_tues].tues) meil_tues=i;

		if(tab[i].blesse_grave > tab[pire_grave].blesse_grave) pire_grave=i;
		if(tab[i].blesse_grave < tab[meil_grave].blesse_grave) meil_grave=i;
	
		if(tab[i].blesse_leger > tab[pire_leger].blesse_leger) pire_leger=i;
		if(tab[i].blesse_leger < tab[meil_leger].blesse_leger) meil_leger=i;


		if(tab[i].indemnes < tab[pire_indem].indemnes) pire_indem=i;
		if(tab[i].indemnes > tab[meil_indem].indemnes) meil_indem=i;
}

	printf("\n==================================================================== \n");
	printf("PIRE ET MEILLEURE ANNEE \n");
	printf("==================================================================== \n");

	printf("ACCIDENTS :\n");
	printf(" Pire annee : %d (%d accidents)\n", PREMIERE_ANNEE+pire_acc, 			tab[pire_acc].nb_accident);
	printf(" Meilleure annee : %d (%d accidents)\n\n", PREMIERE_ANNEE+meil_acc, 	tab[meil_acc].nb_accident);

	printf("TUES :\n");
	printf(" Pire annee : %d (%d tues)\n", PREMIERE_ANNEE+pire_tues, tab[pire_tues].tues);
	printf(" Meilleure annee : %d (%d tues)\n\n", PREMIERE_ANNEE+meil_tues, tab[meil_tues].tues);

	printf("BLESSES GRAVES :\n");
	printf(" Pire annee : %d (%d blesses graves)\n", PREMIERE_ANNEE+pire_grave, tab[pire_grave].blesse_grave);
	printf(" Meilleure annee : %d (%d blesses graves)\n\n", PREMIERE_ANNEE+meil_grave, tab[meil_grave].blesse_grave);

	printf("BLESSES LEGERS :\n");
	printf(" Pire annee : %d (%d blesses legers)\n", PREMIERE_ANNEE+pire_leger, tab[pire_leger].blesse_leger);
	printf(" Meilleure annee : %d (%d blesses legers)\n\n", PREMIERE_ANNEE+meil_leger, tab[meil_leger].blesse_leger);

	printf("INDEMNES :\n");
	printf(" Pire annee : %d (%d indemnes)\n", PREMIERE_ANNEE+pire_indem, tab[pire_indem].indemnes);
	printf(" Meilleure annee : %d (%d indemnes)\n", PREMIERE_ANNEE+meil_indem, tab[meil_indem].indemnes);
}
//fonction principale de YEAR_DATA.c 
int tabinfos(char *chemin_csv){
	int annee ;
	int anneechoix ;
	int severite ;
	int coliden ;
	FILE * f = NULL ;
	f = fopen(chemin_csv, "r");
	if (f == NULL) {
		fprintf(stderr, "Erreur : impossible d'ouvrir '%s'\n", chemin_csv);
		return 1;
	}
	//initialise le tab 
	Yeardata tab [NB_ANNEE];
	initialiser_tab(tab) ;
	char ligne[256] ;
	//ne prend pas la premiere ligne 
	fgets(ligne, sizeof (ligne),f) ;
	//recupere les informations et les range dans le tab par age 
	while(fgets(ligne, sizeof(ligne), f) !=NULL){
	if (sscanf(ligne, "%d;%d;%*[^;];%*d;%*d;%d",&annee, &coliden, &severite ) != 3 || (severite != 1 && severite !=2 && severite != 3 && severite != 4)){
	continue ;
	}
	
	if (annee >= 2005 && annee <= 2024){
	int i= annee-2005 ;
	tab[i].nb_accident = max(tab[i].nb_accident , coliden) ;
	
	if(severite == 1){
	tab[i].indemnes++ ;
	}
	if(severite == 2){
	tab[i].tues++ ;
	}
	if(severite == 3){
	tab[i].blesse_grave++ ;
	}
	if(severite == 4){
	tab[i].blesse_leger++ ;
	}
	}
	}
	
	//demande l année avec une boucle 
	printf("==================================================================== \n");
	printf("CHOISIR UNE ANNEE ENTRE 2005 ET 2024 : \n");
	printf("==================================================================== \n");
	int ret;
	while (1) {
		ret = scanf("%d", &anneechoix);
		if (ret == 1 && anneechoix >= 2005 && anneechoix <= 2024) {
		break;
		}
		int z;
		while ((z = getchar()) != '\n' && z != EOF) {}
		printf("CHOISIR UNE ANNEE ENTRE 2005 ET 2024 : \n");
	}
	//trouve la position dans le tableau et afiche les données de cette année 
	int pos = anneechoix - 2005;
	printf("nombre accident sur l annee %d : %d \n ", anneechoix ,tab[pos].nb_accident);
	printf("nombre d indemnes sur l annee %d : %d \n", anneechoix ,tab[pos].indemnes);
	printf("nombre de tues sur l annee %d : %d \n", anneechoix ,tab[pos].tues);
	printf("nombre de blesse grave sur l annee %d : %d \n", anneechoix ,tab[pos].blesse_grave);
	printf("nombre de blesse leger sur l annee %d : %d \n", anneechoix ,tab[pos].blesse_leger);
int rep;
	//demande a la personne si elle veut savoir la pire et la meilleur annee pour tout 
do{
	printf("\nVoulez-vous afficher la pire et la meilleure annee ? (1 = oui, 0 = non) : ");
	if(scanf("%d", &rep) != 1){
	int z;
	while ((z = getchar()) != '\n' && z != EOF) {}
	rep = -1;
}
}while(rep != 0 && rep != 1);

	if(rep == 1){
	pire_meilleure_annee(tab);
}

return 0;
}
