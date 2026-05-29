#include "vaisseau.h"
#include "../Graphique-2.0/libgraph.h"
#include <stdlib.h>
#include <stdio.h> 
#define VITESSE_VAISSEAU        15
#define CADENCE_TIR_INITIALE    5   // Plus le chiffre est bas, plus ça tire vite
#define VIES_INITIALES          3

#define LARGEUR_VAISSEAU        40  // Largeur du sprite en pixels
#define DISTANCE_BAS_ECRAN      60  // Positionnement vertical du vaisseau

#define TAILLE_BUFFER_VIES      20  // Taille du buffer pour "VIES: X"

#define DECALAGE_MISSILE_X      14  // Ajustement pour centrer le missile sur le canon
#define DECALAGE_MISSILE_Y      10  // Ajustement pour créer le missile juste au-dessus du vaisseau
#define VITESSE_MISSILE         12  // Vitesse de montée du missile
#define BORD_SUPERIEUR_ECRAN    0   // Limite haute pour détruire le missile

static int idLutinVies = -1;
static int anciennesVies = -1;

//          FONCTIONS DU VAISSEAU


void initVaisseau(Vaisseau *v, int idLutin, int xMax, int yMax) {
    v->idLutin = idLutin;
    v->vitesse = VITESSE_VAISSEAU;                   
    v->x = (xMax / 2) - (LARGEUR_VAISSEAU / 2); // Centrage dynamique parfait              
    v->y = yMax - DISTANCE_BAS_ECRAN;                  
     
    v->cadence = CADENCE_TIR_INITIALE;    
    v->recharge = 0;   
    
    v->vies = VIES_INITIALES;    
    
    // Sécurité : On réinitialise les statiques si on relance une partie
    idLutinVies = -1;
    anciennesVies = -1;
}

void deplacerVaisseau(Vaisseau *v, char touche, int xMax) {
    if ((touche == 'g' || touche == 'G') && v->x > 0) {
        v->x -= v->vitesse;
    }
    // Empêche le vaisseau de dépasser le bord droit de l'écran
    if ((touche == 'd' || touche == 'D') && v->x < xMax - LARGEUR_VAISSEAU) {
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

// Fonction pour gérer l'affichage de tes vies
void afficherVies(Vaisseau v, int x, int y) {
    char texte[TAILLE_BUFFER_VIES];
    
    // 1. Si le lutin de texte n'existe pas encore, on le génère en BLANC
    if (idLutinVies == -1) {
        sprintf(texte, "VIES: %d", v.vies);
        idLutinVies = lutinTexte(texte, COULEUR_BLANC);
        anciennesVies = v.vies;
    }
    // 2. Si le joueur a été touché, on met à jour le texte
    else if (v.vies != anciennesVies) {
        sprintf(texte, "VIES: %d", v.vies);
        changerLutinTexte(texte, COULEUR_BLANC, idLutinVies);
        anciennesVies = v.vies;
    }
    
    // 3. On plaque le lutin à l'écran aux coordonnées transmises
    afficherLutin(idLutinVies, x, y);
}


//          FONCTIONS DES MISSILES


void lancerMissileRafale(Missile **liste, Vaisseau *v) {
    // 1. On vérifie si le vaisseau a le droit de tirer (compteur de recharge à 0)
    if (v->recharge > 0) {
        return; 
    }

    // 2. Allocation dynamique d'un nouveau missile
    Missile *nouveau = malloc(sizeof(Missile));
    if (nouveau == NULL) return; // Sécurité mémoire

    // Coordonnées de départ basées sur les constantes de décalage
    nouveau->x = v->x + DECALAGE_MISSILE_X; 
    nouveau->y = v->y - DECALAGE_MISSILE_Y;
    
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
        courant->y -= VITESSE_MISSILE; // Le missile monte selon la constante de vitesse

        // Si le missile sort de l'écran par le haut
        if (courant->y < BORD_SUPERIEUR_ECRAN) {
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
