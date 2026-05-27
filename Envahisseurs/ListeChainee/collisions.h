#ifndef COLLISIONS_H
#define COLLISIONS_H

#include "vaisseau.h"
#include "monstre.h"
#include "bombe.h"

typedef struct {
    int x;
    int y;
    int vie; // Nombre de tirs qu'il peut encaisser avant de disparaître
} Bouclier;
// Détecte si des missiles du joueur touchent des monstres actifs
void gererCollisions(Missile tirs[], int tailleTirs, Entite monstres[], int nbMonstres);

// Renvoie 1 si le vaisseau est touché, 0 sinon
int gererCollisionsVaisseau(Bombe bombes[], int maxBombes, Vaisseau *joueur);
// Gère les impacts sur les boucliers (tirs joueur ET bombes monstres)
void gererCollisionsBoucliers(Missile tirs[], int tailleTirs, Bombe bombes[], int maxBombes, Bouclier boucliers[], int nbBoucliers);

#endif
