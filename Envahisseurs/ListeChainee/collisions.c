#include "collisions.h"
#include "score.h" 
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define LARGEUR_MONSTRE 40
#define HAUTEUR_MONSTRE 40

#define LARGEUR_MISSILE 6
#define HAUTEUR_MISSILE 12

#define LARGEUR_VAISSEAU 32
#define HAUTEUR_VAISSEAU 32
#define LARGEUR_BOMBE 6
#define HAUTEUR_BOMBE 12

#define LARGEUR_BOUCLIER 40
#define HAUTEUR_BOUCLIER 40 

static int verifierBoiteCollision(int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2) {
    return (x1 < x2 + w2 &&
            x1 + w1 > x2 &&
            y1 < y2 + h2 &&
            y1 + h1 > y2);
}

// =========================================================================
// 1. MISSILES JOUEUR VS MONSTRES (Mis à jour avec le score !)
// =========================================================================
void gererCollisions(Missile **listeMissiles, Entite monstres[], int nbMonstres, int *score) {
    Missile *courant = *listeMissiles;
    Missile *precedent = NULL;

    while (courant != NULL) {
        int missileDetruit = 0;

        for (int i = 0; i < nbMonstres; i++) {
            if (monstres[i].actif) {
                int mx = monstres[i].colonne * 40;
                int my = monstres[i].ligne * 40;

                if (verifierBoiteCollision(courant->x, courant->y, LARGEUR_MISSILE, HAUTEUR_MISSILE,
                                           mx, my, LARGEUR_MONSTRE, HAUTEUR_MONSTRE)) { 
                    
                    monstres[i].actif = 0;    // Le monstre meurt
                    ajouterPoints(score, 10); // 💥 AJOUT : +10 points dans ton module score !
                    missileDetruit = 1;       // Le missile disparaît
                    break;                 
                }
            }
        }

        if (missileDetruit) {
            Missile *aSupprimer = courant;
            if (precedent == NULL) {
                *listeMissiles = courant->suivant;
                courant = *listeMissiles;
            } else {
                precedent->suivant = courant->suivant;
                courant = courant->suivant;
            }
            free(aSupprimer);
        } else {
            precedent = courant;
            courant = courant->suivant;
        }
    }
}

// =========================================================================
// 2. MISSILES ET BOMBES VS BOUCLIERS
// =========================================================================
void gererCollisionsBoucliers(Missile **listeMissiles, Bombe **listeBombes, Bouclier boucliers[], int nbBoucliers) {
    
    // --- SECTION A : MISSILES JOUEUR VS BOUCLIERS ---
    Missile *mCourant = *listeMissiles;
    Missile *mPrecedent = NULL;
    while (mCourant != NULL) {
        int mDetruit = 0;
        for (int j = 0; j < nbBoucliers; j++) {
            int bx = boucliers[j].x;
            int by = boucliers[j].y;

            if (boucliers[j].vie > 0 && verifierBoiteCollision(mCourant->x, mCourant->y, LARGEUR_MISSILE, HAUTEUR_MISSILE, 
                                                               bx, by, LARGEUR_BOUCLIER, HAUTEUR_BOUCLIER)) {
                boucliers[j].vie--; 
                mDetruit = 1;       
                break;
            }
        }
        if (mDetruit) {
            Missile *aSupprimer = mCourant;
            if (mPrecedent == NULL) { *listeMissiles = mCourant->suivant; mCourant = *listeMissiles; }
            else { mPrecedent->suivant = mCourant->suivant; mCourant = mCourant->suivant; }
            free(aSupprimer);
        } else { mPrecedent = mCourant; mCourant = mCourant->suivant; }
    }

    // --- SECTION B : BOMBES MONSTRES VS BOUCLIERS ---
    Bombe *bCourant = *listeBombes;
    Bombe *bPrecedent = NULL;
    while (bCourant != NULL) {
        int bDetruit = 0;
        for (int j = 0; j < nbBoucliers; j++) {
            int bx = boucliers[j].x;
            int by = boucliers[j].y;

            if (boucliers[j].vie > 0 && verifierBoiteCollision(bCourant->x, bCourant->y, LARGEUR_BOMBE, HAUTEUR_BOMBE, 
                                                               bx, by, LARGEUR_BOUCLIER, HAUTEUR_BOUCLIER)) {
                boucliers[j].vie--; 
                bDetruit = 1;       
                break;
            }
        }
        if (bDetruit) {
            Bombe *aSupprimer = bCourant;
            if (bPrecedent == NULL) { *listeBombes = bCourant->suivant; bCourant = *listeBombes; }
            else { bPrecedent->suivant = bCourant->suivant; bCourant = bCourant->suivant; }
            free(aSupprimer);
        } else { bPrecedent = bCourant; bCourant = bCourant->suivant; }
    }
}

// =========================================================================
// 3. BOMBES VS JOUEUR
// =========================================================================
int gererCollisionsVaisseau(Bombe **listeBombes, Vaisseau *joueur) {
    Bombe *courant = *listeBombes;
    Bombe *precedent = NULL;

    while (courant != NULL) {
        if (verifierBoiteCollision(courant->x, courant->y, LARGEUR_BOMBE, HAUTEUR_BOMBE,
                                   joueur->x, joueur->y, LARGEUR_VAISSEAU, HAUTEUR_VAISSEAU)) {
            
            Bombe *aSupprimer = courant;
            if (precedent == NULL) {
                *listeBombes = courant->suivant;
            } else {
                precedent->suivant = courant->suivant;
            }
            
            free(aSupprimer); 
            return 1; 
        }

        precedent = courant;
        courant = courant->suivant;
    }
    return 0;
}
