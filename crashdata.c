#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CRASH_DATA.h"

#define TAILLE_LIGNE 512

#define CRASH_ANNEE_MIN 2005
#define CRASH_ANNEE_MAX 2024
#define CRASH_AGE_MAX 120
#define ID_COLLISION_MAX 99999999            
#define MULTIPLICATEUR_ANNEE 100000000


 Vehicule *trouver_ou_creer_vehicule(NoeudAccident *acc, char *id, int trajet) {
    Vehicule *courant = acc->vehicules;
    Vehicule *dernier = NULL;

    while (courant != NULL) {
        if (strcmp(courant->id, id) == 0) {
            if (courant->trajet <= 0 && trajet > 0) {
                courant->trajet = trajet;
            }
            return courant;
        }
        dernier = courant;
        courant = courant->suivant;
    }

    Vehicule *nouveau = malloc(sizeof(Vehicule));
    if (nouveau == NULL) {
        return NULL;
    }
    strcpy(nouveau->id, id);
    nouveau->trajet = trajet;
    nouveau->victimes = NULL;
    nouveau->suivant = NULL;
    if (dernier == NULL) {
        acc->vehicules = nouveau;
    } else {
        dernier->suivant = nouveau;
    }

 int ajouter_victime(Vehicule *v, int age, int type, int genre, int gravite) {
    Victime *nouvelle = malloc(sizeof(Victime));
    if (nouvelle == NULL) {
        return -1;
    }
    nouvelle->age = age;
    nouvelle->type = type;
    nouvelle->genre = genre;
    nouvelle->gravite = gravite;
    nouvelle->suivant = NULL;

    if (v->victimes == NULL) {
        v->victimes = nouvelle;
    } else {
        Victime *courant = v->victimes;
        while (courant->suivant != NULL) {
            courant = courant->suivant;
        }
        courant->suivant = nouvelle;
    }
    return 0;
 }
int hauteur(NoeudAccident *n) {
    if (n == NULL) {
        return 0;
    }
    return n->hauteur;
}

 void maj_hauteur(NoeudAccident *n) {
    int hg = hauteur(n->gauche);
    int hd = hauteur(n->droit);
    if (hg > hd) {
        n->hauteur = 1 + hg;
    } else {
        n->hauteur =1 + hd;
    }
}


AVL* creerAVL(int e){
	AVL* new=malloc(sizeof(AVL));
	if(new==NULL){
		exit(1);}
	new->valeur=e;
	new->fg=NULL;
	new->fd=NULL;
	new->eq=0;
	return new;
}

AVL* rotationGauche(AVL* a){
  
    AVL* pivot = a->fd; 
    int eq_a = a->eq, eq_p = pivot->eq;

    a->fd = pivot->fg; 
    pivot->fg = a;    
    a->eq = eq_a - max(eq_p, 0) - 1;
    pivot->eq = min3(eq_a - 2, eq_a + eq_p - 2, eq_p - 1);

    return pivot; 
}

AVL* rotationDroite(AVL* a){
  
    AVL* pivot = a->fg; 
    int eq_a = a->eq, eq_p = pivot->eq;

    a->fg = pivot->fd; 
    pivot->fd = a;    
    a->eq = eq_a - min(eq_p, 0) + 1;
    pivot->eq = max3(eq_a + 2, eq_a + eq_p + 2, eq_p + 1);

    return pivot; 
}

AVL* doubleRotationGauche(AVL* a){
  
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}

AVL* doubleRotationDroite(AVL* a){
    
  a->fg = rotationGauche(a->fg);
  return rotationDroite(a);
}

AVL* equilibrerAVL(AVL* a){
  
    if (a->eq >= 2){ 
        if (a->fd->eq >= 0){
            return rotationGauche(a); 
        }
        else{
            return doubleRotationGauche(a);
        }
    }
    else if (a->eq <= -2){ 
        if (a->fg->eq <= 0){
            return rotationDroite(a); 
        }
        else{
            return doubleRotationDroite(a); 
        }
    }
    return a; 
}

AVL* insertionAVL(AVL* a, int e, int *h)
{
    if (a == NULL){    
        *h = 1; 
        return creerAVL(e);
    }
    else if (e < a->value){ 
        a->fg = insertionAVL(a->fg, e, h);
        *h = -*h; // Inverse l'impact de la hauteur
    }
    else if (e > a->value) { 
        a->fd = insertionAVL(a->fd, e, h);
    }
    else{ 
        *h = 0;
        return a;
    }
    if (*h != 0) {
        a->eq += *h;
        a = equilibrerAVL(a);
        if (a->eq == 0){
            *h = 0;
          }
        else{
            *h = 1;
        }
    }
    return a;
}


