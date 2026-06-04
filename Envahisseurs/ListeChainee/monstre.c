#include <stdio.h>
#include <string.h>
#include "monstre.h"
#include "../Graphique-2.0/libgraph.h"


#define CADENCE_DEPLACEMENT  10  // Nombre de tours de jeu avant chaque mouvement (vitesse)
#define TAILLE_CASE_GRILLE   40  // Largeur/Hauteur en pixels d'une case de la grille
#define MIN_COLONNE          0   // Bord gauche de la grille logique
#define MAX_COLONNE          19  // Bord droit (20 colonnes de 40px = 800px de large, donc de 0 à 19)

// Variables globales au module pour stocker les IDs des lutins (chargés dans le main)
static int l1a, l1b, l2a, l2b, l3a, l3b, lovni;
static int direction = 1; // 1 pour droite, -1 pour gauche

void initLutins(int m1a, int m1b, int m2a, int m2b, int m3a, int m3b, int ovni) {
    l1a = m1a; l1b = m1b;
    l2a = m2a; l2b = m2b;
    l3a = m3a; l3b = m3b;
    lovni = ovni;
}

void deplacerMonstres(Entite *monstres, int nb) {
    static int topChrono = 0;
    topChrono++;

    // On attend le bon nombre de frames avant de bouger les monstres
    if (topChrono < CADENCE_DEPLACEMENT) {
        return; 
    }
   
    topChrono = 0;
    int toucheBord = 0;

    // 1. Vérifier si un monstre va dépasser les bornes de l'écran au prochain coup
    for (int i = 0; i < nb; i++) {
        if (!monstres[i].actif) continue; // Un monstre mort ne peut pas toucher le bord
        
        int prochainX = monstres[i].colonne + direction;
        if (prochainX < MIN_COLONNE || prochainX > MAX_COLONNE) { 
            toucheBord = 1;
            break;
        }
    }

    // 2. Déplacer les monstres et changer leur frame d'animation (effet de marche)
    if (toucheBord) {
        direction = -direction; // On inverse le sens de déplacement
        for (int i = 0; i < nb; i++) {
            monstres[i].ligne++; // Ils descendent d'un cran
            monstres[i].frame = (monstres[i].frame == 0) ? 1 : 0;
        }
    } else {
        for (int i = 0; i < nb; i++) {
            monstres[i].colonne += direction; // Ils avancent horizontalement
            monstres[i].frame = (monstres[i].frame == 0) ? 1 : 0;
        }
    }
}

void afficherEntite(Entite e) {
    int idFinal = -1;

    // Choix du lutin selon la ligne (stockée dans e.lut sous forme de chaîne) et la frame actuelle
    if (strcmp(e.lut, "1") == 0) {
        idFinal = (e.frame == 0) ? l1a : l1b;
    } else if (strcmp(e.lut, "2") == 0) {
        idFinal = (e.frame == 0) ? l2a : l2b;
    } else if (strcmp(e.lut, "3") == 0) {
        idFinal = (e.frame == 0) ? l3a : l3b;
    } else {
        idFinal = lovni;
    }

   
    if (idFinal != -1) {
        afficherLutin(idFinal, e.colonne * TAILLE_CASE_GRILLE, e.ligne * TAILLE_CASE_GRILLE);
    }
}
int verifierVictoire(Entite monstres[], int nbMonstres) {
    for (int i = 0; i < nbMonstres; i++) {
        if (monstres[i].actif) {
            return 0; // Au moins un monstre est encore en vie
        }
    }
    return 1;
}

int verifierInvasion(Entite monstres[], int nbMonstres) {
   
    #define LIGNE_LIMITE_INVASION 12 

    for (int i = 0; i < nbMonstres; i++) {
        if (monstres[i].actif && monstres[i].ligne >= LIGNE_LIMITE_INVASION) {
            return 1; // Un monstre actif a franchi !
        }
    }
    return 0; 
}
