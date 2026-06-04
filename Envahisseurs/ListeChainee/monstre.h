#ifndef MONSTRE_H
#define MONSTRE_H

#include <stdbool.h>

typedef struct Entite {
    int ligne;
    int colonne;
    char lut[10];
    int frame;
  int actif;
} Entite;
void initLutins(int m1a, int m1b, int m2a, int m2b, int m3a, int m3b, int ovni);
void afficherEntite(Entite e);
void deplacerMonstres(Entite *monstres, int nb);
int verifierVictoire(Entite monstres[], int nbMonstres);
int verifierInvasion(Entite monstres[], int nbMonstres);

#endif
