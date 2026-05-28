#ifndef COLLISIONS_H
#define COLLISIONS_H

#include "monstre.h" 
#include "bombe.h"
#include "vaisseau.h"

// 🛡️ REAJOUT : La structure Bouclier qui manquait au compilateur
typedef struct {
    int x;
    int y;
    int vie;
} Bouclier;

// Prototypes des fonctions de collision
void gererCollisions(Missile **listeMissiles, Entite monstres[], int nbMonstres, int *score);

void gererCollisionsBoucliers(Missile **listeMissiles, Bombe **listeBombes, Bouclier boucliers[], int nbBoucliers);

int gererCollisionsVaisseau(Bombe **listeBombes, Vaisseau *joueur);

#endif
