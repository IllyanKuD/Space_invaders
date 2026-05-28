#include "vaisseau.h"
#include "../Graphique-2.0/libgraph.h"
#include <stdlib.h>
// ==========================================
//          FONCTIONS DU VAISSEAU
// ==========================================

void initVaisseau(Vaisseau *v, int idLutin, int xMax, int yMax) {
    v->idLutin = idLutin;
    v->vitesse = 15;                     
    v->x = xMax / 2 - 20;                
    v->y = yMax - 60;                    
    
    // Réglage de la cadence de tir en rafale (plus le chiffre est bas, plus ça tire vite)
    v->cadence = 10;     
    v->recharge = 0;    
}

void deplacerVaisseau(Vaisseau *v, char touche, int xMax) {
    if ((touche == 'g' || touche == 'G') && v->x > 0) {
        v->x -= v->vitesse;
    }
    if ((touche == 'd' || touche == 'D') && v->x < xMax - 40) {
        v->x += v->vitesse;
    }
}

void afficherVaisseau(Vaisseau v) {
    afficherLutin(v.idLutin, v.x, v.y);
}

// Diminue le compteur de recharge à chaque tour de jeu
void actualiserRecharge(Vaisseau *v) {
    if (v->recharge > 0) {
        v->recharge--;
    }
}

// ==========================================
//          FONCTIONS DES MISSILES
// ==========================================

void lancerMissileRafale(Missile **liste, Vaisseau *v) {
    // 1. On vérifie si le vaisseau a le droit de tirer (compteur de recharge à 0)
    if (v->recharge > 0) {
        return; 
    }

    // 2. Allocation dynamique d'un nouveau missile
    Missile *nouveau = malloc(sizeof(Missile));
    if (nouveau == NULL) return; // Sécurité mémoire

    // Coordonnées de départ (centré par rapport au vaisseau, à ajuster selon ton BMP)
    nouveau->x = v->x + 14; 
    nouveau->y = v->y - 10;
    
    // 3. Insertion en tête de la liste chaînée
    nouveau->suivant = *liste;
    *liste = nouveau;

    // 4. On réenclenche le cooldown du vaisseau
    v->recharge = v->cadence;
}

void actualiserMissiles(Missile **liste) {
    Missile *courant = *liste;
    Missile *precedent = NULL;

    while (courant != NULL) {
        courant->y -= 12; // Le missile monte vers le haut de l'écran

        // Si le missile sort de l'écran (y < 0)
        if (courant->y < 0) {
            Missile *aSupprimer = courant;
            
            if (precedent == NULL) {
                // On supprime la tête de liste
                *liste = courant->suivant;
                courant = *liste;
            } else {
                // On court-circuite l'élément à supprimer
                precedent->suivant = courant->suivant;
                courant = courant->suivant;
            }
            
            free(aSupprimer); // Libération de la mémoire !
        } else {
            // On avance normalement dans la liste
            precedent = courant;
            courant = courant->suivant;
        }
    }
}
