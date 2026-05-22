#include "vaisseau.h"
#include "../Graphique-2.0/libgraph.h"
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

// Initialise tout le tableau de missiles à l'état inactif
void initMissiles(Missile tirs[], int taille) {
    for (int i = 0; i < taille; i++) {
        tirs[i].x = 0;
        tirs[i].y = 0;
        tirs[i].actif = 0;
    }
}

// Cherche un missile libre dans le chargeur et l'active
void lancerMissileRafale(Missile tirs[], int taille, Vaisseau *v) {
    // On ne vérifie le chargeur que si le canon est refroidi
    if (v->recharge == 0) {
        for (int i = 0; i < taille; i++) {
            if (!tirs[i].actif) { // On a trouvé un emplacement de balle libre !
                tirs[i].actif = 1;
                tirs[i].x = v->x + 16; 
                tirs[i].y = v->y - 10; 
                
                v->recharge = v->cadence; // On enclenche le cooldown
                break; // On quitte la boucle pour ne tirer qu'UN SEUL missile d'un coup
            }
        }
    }
}

// Fait monter TOUS les missiles actifs vers le haut de l'écran
void actualiserMissiles(Missile tirs[], int taille) {
    for (int i = 0; i < taille; i++) {
        if (tirs[i].actif) {
            tirs[i].y -= 20; // Vitesse de montée du missile (ajuste si besoin)
            
            // Si le missile sort de l'écran, il redevient disponible dans le chargeur
            if (tirs[i].y < 0) {
                tirs[i].actif = 0;
            }
        }
    }
}
