#ifndef BOMBE_H
#define BOMBE_H

#include "monstre.h"

// La structure devient un maillon d'une liste chaînée
typedef struct Bombe {
    int x;
    int y;
    struct Bombe *suivant; // Pointeur vers la bombe suivante
} Bombe;

// Les nouvelles fonctions pour gérer la liste
void lancerBombe(Bombe **liste, Entite monstres[], int nbMonstres);
void actualiserBombes(Bombe **liste);

#endif
