#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#define TAILLE_ID_VEHICULE 7
#define AGE_INCONNU 255


typedef struct Victime {
    int age;     
    int type;    
    int genre;
    int gravite;  
    struct Victime *suivant;
} Victime;


typedef struct Vehicule {
    char id[TAILLE_ID_VEHICULE]; 
    int trajet;          
    Victime *victimes;           
    struct Vehicule *suivant;
} Vehicule;


typedef struct NoeudAccident {
    long long cle;
    struct NoeudAccident *gauche;
    struct NoeudAccident *droit;
    Vehicule *vehicules;       
    int hauteur;         
} NoeudAccident;


int run_crash_data(char *chemin_csv);

#endif
