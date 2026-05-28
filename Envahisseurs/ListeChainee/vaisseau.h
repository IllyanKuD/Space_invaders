#ifndef VAISSEAU_H
#define VAISSEAU_H

// Plus besoin de MAX_MISSILES ! La seule limite est la cadence de tir du vaisseau.

// Structure pour le tir du joueur (version liste chaînée)
typedef struct Missile {
    int x;
    int y;
    struct Missile *suivant; // Pointeur vers le missile suivant
} Missile;

// Structure du vaisseau (Inchangée)
typedef struct {
    int x;           
    int y;           
    int vitesse;     
    int idLutin;     
    int cadence;     // Temps d'attente (cooldown)
    int recharge;    // Compteur interne de recharge (descend à 0)
} Vaisseau;

// Fonctions du vaisseau
void initVaisseau(Vaisseau *v, int idLutin, int xMax, int yMax);
void deplacerVaisseau(Vaisseau *v, char touche, int xMax);
void afficherVaisseau(Vaisseau v);
void actualiserRecharge(Vaisseau *v);

// Fonctions des missiles (mises à jour pour la liste chaînée)
void lancerMissileRafale(Missile **liste, Vaisseau *v);
void actualiserMissiles(Missile **liste);

#endif
