#ifndef YEARDATA_H
#define YEARDATA_H

//structure des données de chaque case du tableau 
typedef struct{
	int nb_accident;
	int indemnes;
	int tues;
	int blesse_grave;
	int blesse_leger;
	} Yeardata ;


//fonction usuelle 
int max(int a, int b);
void initialiser_tab(Yeardata *tab);
int tabinfos(char *chemin_csv);  // fonction qui sera dans le main 
void pire_meilleure_annee(Yeardata *tab);
#endif
