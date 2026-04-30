#include <stdlib.h>
#include "bombe.h"

void initBombes(Bombe *bombes) {
    for (int i = 0; i < MAX_BOMBES; i++) {
        bombes[i].active = 0;
    }
}

void lancerBombe(Bombe *bombes, Entite *monstres, int nbMonstres) {
    for (int i = 0; i < MAX_BOMBES; i++) {
        if (!bombes[i].active) {
            int m = rand() % nbMonstres;
            // On calcule la position en pixels pour que ça sorte du monstre
            bombes[i].x = monstres[m].colonne * 40;
            bombes[i].y = monstres[m].ligne * 40 + 40; // +40 pour apparaître sous le monstre
            bombes[i].active = 1;
            break; 
        }
    }
}

void actualiserBombes(Bombe *bombes) {
    for (int i = 0; i < MAX_BOMBES; i++) {
        if (bombes[i].active) {
            bombes[i].y += 20; // Vitesse de chute (ajuste à ta guise)
            if (bombes[i].y > 600) bombes[i].active = 0;
        }
    }
}
