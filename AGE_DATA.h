#ifndef AGE_DATA_H
#define AGE_DATA_H

typedef struct {
    char age;
    int cond_homme;
    int cond_femme;
    int cond_autre;
    int pass_homme;
    int pass_femme;
    int pass_autre;
    int piet_homme;
    int piet_femme;
    int piet_autre;
    int autre_homme;
    int autre_femme;
    int autre_autre;
} StatsAge;

typedef struct Chainon {
    StatsAge valeur;
    struct Chainon *suivant;
} Chainon;


int run_age_data(char*chemin_csv);

#endif
