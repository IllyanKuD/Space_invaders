#ifndef COLLISIONS_H
#define COLLISIONS_H

#include "vaisseau.h"
#include "monstre.h"

// Détecte si des missiles du joueur touchent des monstres actifs
void gererCollisions(Missile tirs[], int tailleTirs, Entite monstres[], int nbMonstres);

#endif
