/*
 * AGE_DATA.c
 * Construit une "pyramide des âges" des victimes d'accidents à partir du CSV
 *
 * Principe général :
 *   1. L'utilisateur choisit un genre, un type d'usager et un âge à surligner
 *   2. Le fichier CSV est lu ligne par ligne ; pour chaque victime on calcule
 *      son âge (année de l'accident - année de naissance)
 *   3. Les victimes sont comptées dans une liste chaînée triée par âge
 *      (un maillon par âge rencontré, contenant tous les compteurs)
 *   4. La liste est affichée sous forme d'histogramme en mode texte
 *      (une ligne par âge, avec des '#' proportionnels au pourcentage)
 */
#include <stdio.h>
#include <stdlib.h>
#include "AGE_DATA.h"
//taille maximum d'une ligne que l on va prendre 
#define TAILLE_LIGNE 512
//age maximum que l on prend 
#define AGE_MAX 120
//creation d'un nouveau chainon et l'initialise 
static Chainon *creation_chainon(char age) {
    Chainon *c = malloc(sizeof(Chainon));
    if (c == NULL) {
        return NULL;
    }
    c->valeur.age = age;
    c->valeur.cond_homme = 0;
    c->valeur.cond_femme = 0;
    c->valeur.cond_autre = 0;
    c->valeur.pass_homme = 0;
    c->valeur.pass_femme = 0;
    c->valeur.pass_autre = 0;
    c->valeur.piet_homme = 0;
    c->valeur.piet_femme = 0;
    c->valeur.piet_autre = 0;
    c->valeur.autre_homme = 0;
    c->valeur.autre_femme = 0;
    c->valeur.autre_autre = 0;
    c->suivant = NULL;
    return c;
}
//insere le chainon dans la liste chainnée trié 
static Chainon *inserer_trie(Chainon *tete, Chainon *nouveau) {
    if (tete == NULL || nouveau->valeur.age < tete->valeur.age) {
        nouveau->suivant = tete;
        return nouveau;
    }

    Chainon *courant = tete;
    while (courant->suivant != NULL && courant->suivant->valeur.age < nouveau->valeur.age) {
        courant = courant->suivant;
    }

    nouveau->suivant = courant->suivant;
    courant->suivant = nouveau;
    return tete;
}
//ajoute les information recupéré dans le fichier a nos parametre de la structure valeur 
static void ajouter_info(Chainon *c, int type, int genre) {
    if (c == NULL) {
        return;
    }
    if (type == 0) {
        if (genre == 1) c->valeur.autre_homme++;
        else if (genre == 2) c->valeur.autre_femme++;
        else c->valeur.autre_autre++;
        }
    if (type == 1) {
        if (genre == 1) c->valeur.cond_homme++;
        else if (genre == 2) c->valeur.cond_femme++;
        else c->valeur.cond_autre++;
    } else if (type == 2) {
        if (genre == 1) c->valeur.pass_homme++;
        else if (genre == 2) c->valeur.pass_femme++;
        else c->valeur.pass_autre++;
    } else if (type == 3) {
        if (genre == 1) c->valeur.piet_homme++;
        else if (genre == 2) c->valeur.piet_femme++;
        else c->valeur.piet_autre++;
    }
}

// libère un chainon 
static void liberer_liste(Chainon *tete) {
    while (tete != NULL) {
        Chainon *suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}
// boucle permettant de demander d ecrire un nombre compris entre certaines valeurs
static int lire_choix_borne( char *message, int min, int max) {
    int valeur;
    while (1) {
        printf("%s", message);
        if (scanf("%d", &valeur) == 1 && valeur >= min && valeur <= max) {
            return valeur;
        }
        int z;
        while ((z = getchar()) != '\n' && z != EOF) {}
        printf("Entree invalide. Veuillez saisir un entier entre %d et %d.\n", min, max);
    }
}

/* Compte les victimes d'un chaînon selon filtre_type et filtre_genre :
 * filtre_type  : 0 = tous, 1 = conducteur, 2 = passager, 3 = piéton , 4 = autre
 * filtre_genre : 0 = tous, 1 = homme, 2 = femme, 3 = autres
 */
static int compter_filtre(StatsAge *s, int filtre_type, int filtre_genre) {
    int total = 0;

    if (filtre_type == 0 || filtre_type == 1) {
        if (filtre_genre == 0 || filtre_genre == 1) total += s->cond_homme;
        if (filtre_genre == 0 || filtre_genre == 2) total += s->cond_femme;
        if (filtre_genre == 0 || filtre_genre == 3) total += s->cond_autre;
    }
    if (filtre_type == 0 || filtre_type == 2) {
        if (filtre_genre == 0 || filtre_genre == 1) total += s->pass_homme;
        if (filtre_genre == 0 || filtre_genre == 2) total += s->pass_femme;
        if (filtre_genre == 0 || filtre_genre == 3) total += s->pass_autre;
    }
    if (filtre_type == 0 || filtre_type == 3) {
        if (filtre_genre == 0 || filtre_genre == 1) total += s->piet_homme;
        if (filtre_genre == 0 || filtre_genre == 2) total += s->piet_femme;
        if (filtre_genre == 0 || filtre_genre == 3) total += s->piet_autre;
    }
    if (filtre_type == 0 || filtre_type == 4) {
        if (filtre_genre == 0 || filtre_genre == 1) total += s->autre_homme;
        if (filtre_genre == 0 || filtre_genre == 2) total += s->autre_femme;
        if (filtre_genre == 0 || filtre_genre == 3) total += s->autre_autre;
    }
    return total;
}

//permet de retourner le nb conducteurs, passager ,pieton ou autre en fonction des filtres 
static int somme_type_sur_filtre_genre(StatsAge* c,int a, int filtre_genre){
	if(a == 1){
		if(filtre_genre == 1){
		return c->cond_homme;
		}
		if(filtre_genre == 2){
		return c->cond_femme;
		}
		if(filtre_genre == 3){
		return c->cond_autre;
		}
		if(filtre_genre == 0){
		return c->cond_autre + c->cond_homme + c->cond_femme;
		}
		
	}
	if(a == 2){
		if(filtre_genre == 1){
		return c->pass_homme;
		}
		if(filtre_genre == 2){
		return c->pass_femme;
		}
		if(filtre_genre == 3){
		return c->pass_autre;
		}
		if(filtre_genre == 0){
		return c->pass_autre + c->pass_homme + c->pass_femme;
		}
		
	}
	if(a == 3){
		if(filtre_genre == 1){
		return c->piet_homme;
		}
		if(filtre_genre == 2){
		return c->piet_femme;
		}
		if(filtre_genre == 3){
		return c->piet_autre;
		}
		if(filtre_genre == 0){
		return c->piet_autre + c->piet_homme + c->piet_femme;
		}
	}
	if(a == 4){
		if(filtre_genre == 1){
		return c->autre_homme;
		}
		if(filtre_genre == 2){
		return c->autre_femme;
		}
		if(filtre_genre == 3){
		return c->autre_autre;
		}
		if(filtre_genre == 0){
		return c->autre_autre + c->autre_homme + c->autre_femme;
		}
	}
	return 0;
}
		
		
//permet un affichage plus simple 		
static char *libelle_genre(int g) {
    if (g == 0) return "TOUS";
    if (g == 1) return "HOMME";
    if (g == 2) return "FEMME";
    return "AUTRES";
}
// de meme que libelle genre 
static char *libelle_type(int t) {
    if (t == 0) return "TOUS";
    if (t == 1) return "CONDUCTEUR"; 
    if (t == 2) return "PASSAGER";
    if (t == 3) return "PIETON";
    return "AUTRE";
}
//affiche la pyramide des ages 
static void afficher_pyramide(Chainon *tete, int filtre_type, int filtre_genre, int age_cible,int inconnue) {
	//total des victimes 
    long total_global = 0;
    for (Chainon *c = tete; c != NULL; c = c->suivant) {
        total_global += compter_filtre(&c->valeur, filtre_type, filtre_genre);
    }
	//prend en compte les victimes inconnue aussi
    int a= inconnue;
    total_global+= a;
    printf("\n====================================================================\n");
    printf("PYRAMIDE DES AGES | GENRE : %s | TYPE : %s\n",
           libelle_genre(filtre_genre), libelle_type(filtre_type));
    printf("Total filtre : %lu victimes\n", total_global);
    printf("Nombre de cas inconnue : %d victimes\n", inconnue);
    printf("====================================================================\n");
	// si le total=0 alors aucxune victime ou pas de données
    if (total_global == 0) {
        printf("Aucune donnee correspondante pour ces filtres.\n");
        return;
    }
	//permet l affichage des #
    for ( Chainon *c = tete; c != NULL; c = c->suivant) {
        int nb = compter_filtre(&c->valeur, filtre_type, filtre_genre);
        double pct = (100.0 * (double)nb) / (double)total_global;
        int barres = (int)(pct / 0.5);
        if (barres > 80) {
            barres = 80;
        }
		// met un '>' devant l'age que la personne demande
        char marqueur = ((int)c->valeur.age == age_cible) ? '>' : ' ';
        printf("%c Age %3d ans | %6d (%5.2f%%) | ", marqueur, c->valeur.age, nb, pct);
        for (int i = 0; i < barres; i++) {
            putchar('#');
        }
		//Si le filtre type = 0 alors il faut afficher tt les types 
        if (filtre_type == 0) {
           int nb_cond = somme_type_sur_filtre_genre(&c->valeur, 1, filtre_genre);
           int nb_pass = somme_type_sur_filtre_genre(&c->valeur, 2, filtre_genre);
           int nb_piet = somme_type_sur_filtre_genre(&c->valeur, 3, filtre_genre);
           int nb_autre = somme_type_sur_filtre_genre(&c->valeur, 4, filtre_genre);
           printf("  [Cond:%d Pass:%d Piet:%d Autre:%d]", nb_cond, nb_pass, nb_piet, nb_autre);
        }

        putchar('\n');
    }
}
// fonction principale de AGE_DATA.c
int run_age_data(char *chemin_csv) {

    int inconnue=0;
	//pas de fichier a lire donc erreur 
    if (chemin_csv == NULL) {
        fprintf(stderr, "Erreur : chemin du fichier CSV manquant.\n");
        return -1;
    }
	//ouverture du fichier
    FILE *f = fopen(chemin_csv, "r");
    if (f == NULL) {
        perror("Erreur lors de l'ouverture du fichier CSV");
        return -1;
    }
	//demande les filtres et l age 
    int filtre_genre = lire_choix_borne(
        "\n====================================================================\n"
        "CHOISIR LE GENRE\n"
        "0: TOUS | 1: HOMME | 2: FEMME | 3: AUTRES\n"
        "Votre choix : ",
        0, 3
    );

    int filtre_type = lire_choix_borne(
        "\n====================================================================\n"
        "CHOISIR LE TYPE D'USAGER\n"
        "0: TOUS | 1: CONDUCTEUR | 2: PASSAGER | 3: PIETON | 4: AUTRE \n"
        "Votre choix : ",
        0, 4
    );

    int age_cible = lire_choix_borne(
        "\n====================================================================\n"
        "METTRE EN EVIDENCE UN AGE DANS LA PYRAMIDE (-1 pour aucun, 0 a 120)\n"
        "Votre choix : ",
        -1, AGE_MAX
    );
	
    Chainon *pliste = NULL;
    char ligne[TAILLE_LIGNE];
 	//ne pas lire la premiere ligne 
    if (fgets(ligne, sizeof(ligne), f) == NULL) {
        fprintf(stderr, "Erreur : fichier CSV vide ou illisible.\n");
        fclose(f);
        return -1;
    }
	//boucle pour lire le fichier verifier l age et appelle les autres fonction pour remplir la liste chainnée 
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        int annee = 0;
        int type = 0;
        int genre = 0;
        int birth = 0;

        if (sscanf(ligne, "%d;%*d;%*d;%*d;%d;%*d;%d;%d", &annee, &type, &genre, &birth) != 4) {
            continue;
        }
        if (annee < 2005 || annee > 2024 || type < 0 || type > 3) {
            continue;
        }
	if(birth< 1885 || birth>2024){
		inconnue++;
		continue;
		}
	
        int age_calc = annee - birth;
        if (age_calc < 0 || age_calc > AGE_MAX) {
            continue;
        }
        int age = age_calc;

        Chainon *courant = pliste;
        Chainon *trouve = NULL;
        while (courant != NULL) {
            if (courant->valeur.age == age) {
                trouve = courant;
                break;
            }
            courant = courant->suivant;
        }

        if (trouve == NULL) {
            Chainon *nouveau = creation_chainon(age);
            if (nouveau == NULL) {
                fprintf(stderr, "Erreur : allocation memoire impossible.\n");
                liberer_liste(pliste);
                fclose(f);
                return -1;
            }
            pliste = inserer_trie(pliste, nouveau);
            trouve = nouveau;
        }

        ajouter_info(trouve, type, genre);
    }

    fclose(f);
	//affichage et libération de la memoire 
    afficher_pyramide(pliste, filtre_type, filtre_genre, age_cible,inconnue);
    liberer_liste(pliste);

    return 0;
}
