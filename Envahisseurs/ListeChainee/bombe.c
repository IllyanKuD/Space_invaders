#include <stdlib.h>
#include "bombe.h"

void lancerBombe(Bombe **liste, Entite monstres[], int nbMonstres) {
    // 1. Choisir un monstre vivant au hasard
    int index = rand() % nbMonstres;
    if (!monstres[index].actif) return; // Si le monstre est mort, il ne tire pas

    // 2. Créer une nouvelle bombe (Allocation dynamique)
    Bombe *nouvelle = malloc(sizeof(Bombe));
    if (nouvelle == NULL) return; // Sécurité si le PC n'a plus de mémoire

    // Coordonnées de départ (basées sur la grille du monstre)
    nouvelle->x = (monstres[index].colonne * 40) + 16; 
    nouvelle->y = (monstres[index].ligne * 40) + 32;
    
    // 3. Insérer en tête de liste chaînée
    nouvelle->suivant = *liste;
    *liste = nouvelle;
}

void actualiserBombes(Bombe **liste) {
    Bombe *courant = *liste;
    Bombe *precedent = NULL;

    while (courant != NULL) {
        courant->y += 10; // La bombe descend

        // Si la bombe sort de l'écran (bas de la fenêtre 600px)
        if (courant->y > 600) {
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
