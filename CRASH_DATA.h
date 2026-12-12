#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#define TAILLE_ID_VEHICULE 7
#define AGE_INCONNU 255

//structure de la victime 
typedef struct Victime {
    int age;     
    int type;    
    int genre;
    int gravite;  
    struct Victime *suivant;
} Victime;

// structure du vehicule 
typedef struct Vehicule {
    char id[TAILLE_ID_VEHICULE]; 
    int trajet;          
    Victime *victimes;           
    struct Vehicule *suivant;
} Vehicule;

//structure d'un noeud de l AVL
typedef struct NoeudAccident {
    long long cle;
    struct NoeudAccident *gauche;
    struct NoeudAccident *droit;
    Vehicule *vehicules;       
    int hauteur;         
} NoeudAccident;

//fonction qui sera dans le main 
int run_crash_data(char *chemin_csv);

#endif
