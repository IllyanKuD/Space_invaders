#include <stdlib.h>
#include "bombe.h"

#define HAUTEUR_ECRAN           600
#define VITESSE_BOMBE           10

// Gestion de la grille et du centrage de la bombe sous le monstre
#define TAILLE_CASE_GRILLE      40  // Largeur/Hauteur d'une case de la grille de monstres
#define DECALAGE_CENTRE_X       16  // Ajustement X pour centrer le tir
#define DECALAGE_DEPART_Y       32  // Ajustement Y pour faire apparaître la bombe sous le monstre


void lancerBombe(Bombe **liste, Entite monstres[], int nbMonstres) {
    // 1. Choisir un monstre vivant au hasard
    int index = rand() % nbMonstres;
    if (!monstres[index].actif) return; // Si le monstre est mort, il ne tire pas

    // 2. Créer une nouvelle bombe 
    Bombe *nouvelle = malloc(sizeof(Bombe));
    if (nouvelle == NULL) return; 

    // Coordonnées de départ calculées proprement sans valeurs magiques
    nouvelle->x = (monstres[index].colonne * TAILLE_CASE_GRILLE) + DECALAGE_CENTRE_X; 
    nouvelle->y = (monstres[index].ligne * TAILLE_CASE_GRILLE) + DECALAGE_DEPART_Y;
    
    // 3. Insérer en tête de liste chaînée
    nouvelle->suivant = *liste;
    *liste = nouvelle;
}

void actualiserBombes(Bombe **liste) {
    Bombe *courant = *liste;
    Bombe *precedent = NULL;

    while (courant != NULL) {
        courant->y += VITESSE_BOMBE; // La bombe descend selon la constante de vitesse

        // Si la bombe sort de l'écran (bas de la fenêtre)
        if (courant->y > HAUTEUR_ECRAN) {
            Bombe *aSupprimer = courant;
            
            if (precedent == NULL) {
                // On supprime la tête de liste
                *liste = courant->suivant;
                courant = *liste;
            } else {
                // On raccorde le précédent au suivant
                precedent->suivant = courant->suivant;
                courant = courant->suivant;
            }
            
            free(aSupprimer); // Libération mémoire !
        } else {
            precedent = courant;
            courant = courant->suivant;
        }
    }
}
