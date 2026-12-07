#ifndef CRASHDATA_H
#define CRASHDATA_H
#define TAILLE_ID_VEHICULE 7
typedef struct Victime {
    int age;     
    int type;    
    int  genre;   
    int gravite; 
    struct Victime *suivant;
} Victime;


typedef struct Vehicule {
    int id[TAILLE_ID_VEHICULE];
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


#endif
