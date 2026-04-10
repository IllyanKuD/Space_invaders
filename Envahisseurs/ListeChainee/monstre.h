#ifndef MONSTRE_H
#define MONSTRE_H

#include <stdbool.h>

typedef struct Entite {
    int ligne;
    int colonne;
    char lut[10];
} Entite;
void initLutins(int id1, int id2, int id3, int idovni);
void afficherEntite(Entite e);
void deplacerMonstres(Entite *monstres, int nb);
#endif
