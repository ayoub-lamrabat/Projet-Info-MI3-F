#ifndef AGE_DATA_H
#define AGE_DATA_H

typedef struct {
    unsigned char age;
    unsigned int cond_homme;
    unsigned int cond_femme;
    unsigned int cond_autre;
    unsigned int pass_homme;
    unsigned int pass_femme;
    unsigned int pass_autre;
    unsigned int piet_homme;
    unsigned int piet_femme;
    unsigned int piet_autre;
} StatsAge;

typedef struct Chainon {
    StatsAge valeur;
    struct Chainon *suivant;
} Chainon;

/**
 * Charge les données du CSV dans une liste chaînée triée par âge,
 * applique les filtres de genre et de type d'usager, et affiche la
 * pyramide des âges (pourcentages par âge).
 * Retourne 0 en cas de succès, -1 en cas d'erreur.
 */
int run_age_data(const char *chemin_csv);

#endif
