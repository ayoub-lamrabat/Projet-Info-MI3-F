/*
 * CRASH_DATA.c
 * ------------
 * Permet de consulter un accident précis (année + numéro d'accident) et d'afficher
 * ses véhicules et les victimes de chaque véhicule.
 *
 * Organisation des données (en mémoire) :
 *   - Un arbre AVL (arbre binaire de recherche équilibré) contient tous les accidents,
 *     classés par une clé unique calculée à partir de l'année et du collision_id.
 *   - Chaque accident (NoeudAccident) possède une liste chaînée de véhicules.
 *   - Chaque véhicule (Vehicule) possède une liste chaînée de victimes.
 *
 * Déroulement :
 *   1. Lecture du CSV et construction de l'arbre (charger_fichier).
 *   2. Menu interactif : l'utilisateur saisit année + numéro, l'accident est cherché
 *      dans l'arbre puis affiché (menu_consultation).
 *   3. Libération de toute la mémoire.
 */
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


//cherche si un vehicule existe si il n'existe pas il est créé et ajouté a la fin de la liste des vehicules 
static Vehicule *trouver_ou_creer_vehicule(NoeudAccident *acc, char *id, int trajet) {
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
    return nouveau;
}

//crée une victime et l ajoute a la fin de la liste des victimes d'un vehicule 
static int ajouter_victime(Vehicule *v, int age, int type, int genre, int gravite) {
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



//hauteur d'un noeud 
static int hauteur(NoeudAccident *n) {
    if (n == NULL) {
        return 0;
    }
    return n->hauteur;
}

//met a jour la hauteur d'un noeud 
static void maj_hauteur(NoeudAccident *n) {
    int hg = hauteur(n->gauche);
    int hd = hauteur(n->droit);
    if (hg > hd) {
        n->hauteur = 1 + hg;
    } else {
        n->hauteur = 1 + hd;
    }
}
//permet une rotation droite de l arbre pour le reequilibrer 
static NoeudAccident *rotation_droite(NoeudAccident *y) {
    NoeudAccident *x = y->gauche;
    y->gauche = x->droit;
    x->droit = y;
    maj_hauteur(y);
    maj_hauteur(x);
    return x;
}

//permet une rotation gauche de l arbre pour le reequilibrer 
static NoeudAccident *rotation_gauche(NoeudAccident *x) {
    NoeudAccident *y = x->droit;
    x->droit = y->gauche;
    y->gauche = x;
    maj_hauteur(x);
    maj_hauteur(y);
    return y;
}

//equilibre un arbre avec les fonctions hauteur rotation gauche et droite et retourne l arbre 
static NoeudAccident *equilibrer(NoeudAccident *n) {
    maj_hauteur(n);
    int desequilibre = hauteur(n->gauche) - hauteur(n->droit);

    if (desequilibre > 1) {
       
        if (hauteur(n->gauche->gauche) < hauteur(n->gauche->droit)) {
            n->gauche = rotation_gauche(n->gauche);
        }
        return rotation_droite(n);
    }
    if (desequilibre < -1) {
       
        if (hauteur(n->droit->droit) < hauteur(n->droit->gauche)) {
            n->droit = rotation_droite(n->droit);
        }
        return rotation_gauche(n);
    }
    return n;
}
//crée un noeud et l'initialise 
static NoeudAccident *creer_noeud( long long cle) {
    NoeudAccident *n = malloc(sizeof(NoeudAccident));
    if (n == NULL) {
        return NULL;
    }
    n->cle = cle;
    n->gauche = NULL;
    n->droit = NULL;
    n->vehicules = NULL;
    n->hauteur = 1;
    return n;
}

//insertion d un noeud dans un avl puis l equilibre si besoin 
static NoeudAccident *avl_inserer(NoeudAccident *racine,  long long cle, NoeudAccident **resultat) {
    if (racine == NULL) {
        *resultat = creer_noeud(cle);
        return *resultat;
    }
    if (cle == racine->cle) {
        *resultat = racine;
        return racine;
    }
    if (cle < racine->cle) {
        racine->gauche = avl_inserer(racine->gauche, cle, resultat);
    } else {
        racine->droit = avl_inserer(racine->droit, cle, resultat);
    }
    if (*resultat == NULL) {
        return racine;  
    }
    return equilibrer(racine);
}

//recherche la cle dans un avl 
static NoeudAccident *avl_rechercher(NoeudAccident *n,  long long cle) {
    while (n != NULL) {
        if (cle == n->cle) {
            return n;
        }
        if (cle < n->cle) {
            n = n->gauche;
        } else {
            n = n->droit;
        }
    }
    return NULL;
}

//libre la memoire de l'arbre pour chaque noeud ses victimes, ses vehivcules puis le noeud lui meme 
static void liberer_arbre(NoeudAccident *n) {
    if (n == NULL) {
        return;
    }
    liberer_arbre(n->gauche);               

    liberer_arbre(n->droit);

    Vehicule *v = n->vehicules;
    while (v != NULL) {
        Victime *vic = v->victimes;
        while (vic != NULL) {
            Victime *vic_suivante = vic->suivant;
            free(vic);
            vic = vic_suivante;
        }
        Vehicule *v_suivant = v->suivant;
        free(v);
        v = v_suivant;
    }
    free(n);
}


// regarde le fichier et remplit l AVL avec ce que l on a besoin retourne -1 si erreur 
static int charger_fichier(FILE *f, NoeudAccident **racine) {
    char ligne[TAILLE_LIGNE];
    int num_ligne = 1;

   
    long long derniere_cle = 0;
    NoeudAccident *dernier = NULL;

    if (fgets(ligne, sizeof(ligne), f) == NULL) {
        fprintf(stderr, "Erreur : fichier CSV vide ou illisible.\n");
        return -1;
    }

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        int annee, id_collision, type, gravite, genre, naissance, trajet;
        char id_vehicule[TAILLE_ID_VEHICULE];
        num_ligne++;

   
        if (sscanf(ligne, "%d;%d;%6[^;];%*d;%d;%d;%d;%d;%d",
                   &annee, &id_collision, id_vehicule, &type, &gravite, &genre, &naissance, &trajet) != 8) {
            fprintf(stderr, "Erreur ligne %d : format de ligne incorrect.\n", num_ligne);
            return -1;
        }
        if (annee < CRASH_ANNEE_MIN || annee > CRASH_ANNEE_MAX) {
            fprintf(stderr, "Erreur ligne %d : annee hors de %d-%d.\n", num_ligne, CRASH_ANNEE_MIN, CRASH_ANNEE_MAX);
            return -1;
        }
        if (id_collision < 0 || id_collision > ID_COLLISION_MAX) {
            fprintf(stderr, "Erreur ligne %d : collision_id invalide.\n", num_ligne);
            return -1;
        }

        if (type < 1 || type > 3) type = 0;
        if (gravite < 1 || gravite > 4) gravite = 0;
        if (genre != 1 && genre != 2) genre = 3;
        if (trajet < -1) trajet = -1;
        if (trajet > 100) trajet = 100;

        int age = annee - naissance;
        if (age < 0 || age > CRASH_AGE_MAX) {
            age = AGE_INCONNU;
        }

       
        long long cle = (long long)annee * MULTIPLICATEUR_ANNEE  +  (long long)id_collision;
        if (dernier == NULL || cle != derniere_cle) {
            NoeudAccident *noeud = NULL;
            *racine = avl_inserer(*racine, cle, &noeud);
            if (noeud == NULL) {
                fprintf(stderr, "Erreur : allocation memoire impossible.\n");
                return -1;
            }
            dernier = noeud;
            derniere_cle = cle;
        }

        Vehicule *v = trouver_ou_creer_vehicule(dernier, id_vehicule, trajet);
        if (v == NULL || ajouter_victime(v, age, type, genre, gravite) != 0) {
            fprintf(stderr, "Erreur : allocation memoire impossible.\n");
            return -1;
        }
    }
    return 0;
}


//pour un affichage plus simple 
static char *libelle_trajet(int t) {
    if (t == 1) return "Domicile - travail";
    if (t == 2) return "Domicile - ecole";
    if (t == 3) return "Courses";
    if (t == 4) return "Deplacement professionnel";
    if (t == 5) return "Loisirs";
    if (t >= 6) return "Autre";
    return "Non renseigne";
}
//pour un affichage plus simple 
static char *libelle_type(int t) {
    if (t == 1) return "Conducteur";
    if (t == 2) return "Passager";
    if (t == 3) return "Pieton";
    return "Autre";
}
//pour un affichage plus simple 
static char *libelle_genre(int g) {
    if (g == 1) return "Homme";
    if (g == 2) return "Femme";
    return "Autre / non releve";
}
//pour un affichage plus simple 
static char *libelle_gravite(int g) {
    if (g == 1) return "Indemne";
    if (g == 2) return "Tue";
    if (g == 3) return "Blesse grave";
    if (g == 4) return "Blesse leger";
    return "Inconnue";
}

//fonction qui affiche l accident 
static void afficher_accident(NoeudAccident *acc, int annee, int id_collision) {
    int nb_vehicules = 0;
    int nb_victimes = 0;

    for (Vehicule *v = acc->vehicules; v != NULL; v = v->suivant) {
        nb_vehicules++;
        for (Victime *vic = v->victimes; vic != NULL; vic = vic->suivant) {
            nb_victimes++;
        }
    }

    printf("\n====================================================================\n");
    printf("ACCIDENT %d - %08d\n", annee, id_collision);
    printf("%d vehicule(s) | %d victime(s)\n", nb_vehicules, nb_victimes);
    printf("====================================================================\n");

    for (Vehicule *v = acc->vehicules; v != NULL; v = v->suivant) {
        printf("\nVEHICULE %s | Trajet : %s\n", v->id, libelle_trajet(v->trajet));
        printf("--------------------------------------------------------------------\n");

        int numero = 1;
        for (Victime *vic = v->victimes; vic != NULL; vic = vic->suivant) {
            printf("  Victime %d : %s | %s | ", numero, libelle_type(vic->type), libelle_genre(vic->genre));
            if (vic->age == AGE_INCONNU) {
                printf("age inconnu | ");
            } else {
                printf("%3d ans     | ", vic->age);
            }
            printf("%s\n", libelle_gravite(vic->gravite));
            numero++;
        }
    }
}
//lit le choix que la personne rentre et si c est pas dans les valeur attendue alors il redemande 

static int lire_choix_borne(char *message, int min, int max) {
    int valeur;
    int resultat;

    while (1) {
        printf("%s", message);
        resultat = scanf("%d", &valeur);
        if (resultat == EOF) {
            return -1;
        }
        if (resultat == 1 && valeur >= min && valeur <= max) {
            return valeur;
        }
        int z;  
        while ((z = getchar()) != '\n' && z != EOF) {}
        printf("Entree invalide. Veuillez saisir un entier entre %d et %d.\n", min, max);
    }
}
// demande le numero de l accident et l année 
static void menu_consultation(NoeudAccident *racine) {
    printf("\n====================================================================\n");
    printf("CONSULTATION D'UN ACCIDENT\n");
    printf("====================================================================\n");

    while (1) {
        int annee = lire_choix_borne("\nAnnee de l'accident (2005 a 2024, 0 pour quitter) : ", 0, CRASH_ANNEE_MAX);
        if (annee <= 0) {
            break;   
        }
        if (annee < CRASH_ANNEE_MIN) {
            printf("Annee invalide : choisir enAtre %d et %d.\n", CRASH_ANNEE_MIN, CRASH_ANNEE_MAX);
            continue;
        }

        int id = lire_choix_borne("Numero de l'accident (collision_id) : ", 0, ID_COLLISION_MAX);
        if (id < 0) {
            break;
        }

        long long cle = (long long)annee * MULTIPLICATEUR_ANNEE +  (long long)id;
        NoeudAccident *acc = avl_rechercher(racine, cle);

        if (acc == NULL) {
            printf("\nAucun accident ne correspond a la recherche (annee %d, identifiant %d).\n", annee, id);
        } else {
            afficher_accident(acc, annee, id);
        }
    }
    printf("\nFin de la consultation.\n");
}

//fontion principale de CRASH_DATA.c
int run_crash_data(char *chemin_csv) {
    //verification que le fichier est bien la 
    if (chemin_csv == NULL) {
        fprintf(stderr, "Erreur : chemin du fichier CSV manquant.\n");
        return -1;
    }
    //ouvre le fichier 
    FILE *f = fopen(chemin_csv, "r");
    if (f == NULL) {
        perror("Erreur lors de l'ouverture du fichier CSV");
        return -1;
    }
    //prend le fichier le lit et remplit l AVL
    NoeudAccident *racine = NULL;
    if (charger_fichier(f, &racine) != 0) {
        fclose(f);
        return -1;   
    }
    fclose(f);

    if (racine == NULL) {
        fprintf(stderr, "Erreur : le fichier CSV ne contient aucun accident.\n");
        return -1;
    }
    // demande les infos pour la consultation 
    menu_consultation(racine);

    liberer_arbre(racine);
    return 0;
}
