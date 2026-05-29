#ifndef VAISSEAU_H
#define VAISSEAU_H

// Structure pour le tir du joueur 
typedef struct Missile {
    int x;
    int y;
    struct Missile *suivant; // Pointeur vers le missile suivant
} Missile;

// Structure du vaisseau
typedef struct {
    int x;           
    int y;           
    int vitesse;     
    int idLutin;     
    int cadence;     // Temps d'attente (cooldown)
    int recharge;    // Compteur interne de recharge (descend à 0)
    int vies;       
} Vaisseau;

// Fonctions du vaisseau
void initVaisseau(Vaisseau *v, int idLutin, int xMax, int yMax);
void deplacerVaisseau(Vaisseau *v, char touche, int xMax);
void afficherVaisseau(Vaisseau v);
void actualiserRecharge(Vaisseau *v);
void afficherVies(Vaisseau v, int x, int y); 

// Fonctions des missiles 
void lancerMissileRafale(Missile **liste, Vaisseau *v);
void actualiserMissiles(Missile **liste);

#endif
