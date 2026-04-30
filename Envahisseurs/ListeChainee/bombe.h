#ifndef BOMBE_H
#define BOMBE_H

#include "monstre.h"

#define MAX_BOMBES 10

typedef struct {
    int x, y;    // Position précise en pixels pour une chute fluide
    int active;  // 1 si elle tombe, 0 si elle est disponible pour un nouveau tir
} Bombe;

void initBombes(Bombe *bombes);
void lancerBombe(Bombe *bombes, Entite *monstres, int nbMonstres);
void actualiserBombes(Bombe *bombes);

#endif
