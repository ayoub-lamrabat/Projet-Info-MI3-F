#ifndef AGEDATA_H
#define AGEDATA_H




typedef struct chainon
{
  Agedata valeur;
	struct chainon* suivant;
} Chainon;

typedef struct{
int age;
int conducteur;
int passager;
int pieton;
int autre_type;
int homme;
int femme;
int autre_genre;
}Agedata

#endif
