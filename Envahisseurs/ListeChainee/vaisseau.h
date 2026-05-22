#ifndef VAISSEAU_H
#define VAISSEAU_H

#define MAX_MISSILES 5  // Nombre maximum de tirs simultanés à l'écran

// Structure pour le tir du joueur
typedef struct {
    int x;
    int y;
    int actif; // 1 si le missile est à l'écran, 0 sinon
} Missile;

// Structure du vaisseau
typedef struct {
    int x;           
    int y;           
    int vitesse;     
    int idLutin;     
    int cadence;     // Temps d'attente  (cooldown)
    int recharge;    // Compteur interne de recharge (descend à 0)
} Vaisseau;

// Fonctions du vaisseau
void initVaisseau(Vaisseau *v, int idLutin, int xMax, int yMax);
void deplacerVaisseau(Vaisseau *v, char touche, int xMax);
void afficherVaisseau(Vaisseau v);
void actualiserRecharge(Vaisseau *v);

// Fonctions du chargeur de missiles
void initMissiles(Missile tirs[], int taille);
void lancerMissileRafale(Missile tirs[], int taille, Vaisseau *v);
void actualiserMissiles(Missile tirs[], int taille);

#endif
