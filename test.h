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


int run_age_data(const char *chemin_csv);

#endif
