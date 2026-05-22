#include "collisions.h"

#define LARGEUR_MONSTRE 32
#define HAUTEUR_MONSTRE 32
#define LARGEUR_MISSILE 6
#define HAUTEUR_MISSILE 12

// Fonction interne : Renvoie 1 si deux rectangles se chevauchent, 0 sinon
static int verifierBoiteCollision(int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2) {
    return (x1 < x2 + w2 &&
            x1 + w1 > x2 &&
            y1 < y2 + h2 &&
            y1 + h1 > y2);
}

void gererCollisions(Missile tirs[], int tailleTirs, Entite monstres[], int nbMonstres) {
    for (int i = 0; i < tailleTirs; i++) {
        // On ne teste que les missiles qui volent
        if (tirs[i].actif) {
            
            for (int j = 0; j < nbMonstres; j++) {
                // On ne teste que les monstres encore vivants
                if (monstres[j].actif) {
                    int monstreX = monstres[j].colonne * 40;
                    int monstreY = monstres[j].ligne * 40;
                    
                    // Vérification du crash avec les bonnes coordonnées en pixels
                    if (verifierBoiteCollision(tirs[i].x, tirs[i].y, LARGEUR_MISSILE, HAUTEUR_MISSILE,
                                               monstreX, monstreY, LARGEUR_MONSTRE, HAUTEUR_MONSTRE)) {
                        
                        tirs[i].actif = 0;     // Le missile disparaît
                        monstres[j].actif = 0;  // Le monstre meurt !
                        
                        break; // Ce missile a touché, on passe au suivant
                    }
                }
            }
            
        }
    }
}
