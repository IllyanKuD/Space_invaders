#include <stdio.h>
#include <string.h>
#include "monstre.h"
#include "../Graphique-2.0/libgraph.h"

// Variables globales pour stocker les IDs des lutins (chargés dans le main)
static int l1a, l1b, l2a, l2b, l3a, l3b, lovni;
static int direction = 1; // 1 pour droite, -1 pour gauche

void initLutins(int m1a, int m1b, int m2a, int m2b, int m3a, int m3b, int ovni) {
    l1a = m1a; l1b = m1b;
    l2a = m2a; l2b = m2b;
    l3a = m3a; l3b = m3b;
    lovni = ovni;
}

void deplacerMonstres(Entite *monstres, int nb) {
    int toucheBord = 0;

    // 1. Vérifier si un monstre touche le bord
    for (int i = 0; i < nb; i++) {
        int prochainX = monstres[i].colonne + direction;
        if (prochainX < 0 || prochainX > 19) { // 20 colonnes max sur l'écran
            toucheBord = 1;
            break;
        }
    }

    // 2. Déplacer et changer la frame d'animation
    if (toucheBord) {
        direction = -direction; // Inverser la direction
        for (int i = 0; i < nb; i++) {
            monstres[i].ligne++; // Descendre d'un cran
            // On change aussi la frame quand on descend
            monstres[i].frame = (monstres[i].frame == 0) ? 1 : 0;
        }
    } else {
        for (int i = 0; i < nb; i++) {
            monstres[i].colonne += direction;
            // Alterne l'image à chaque pas
            monstres[i].frame = (monstres[i].frame == 0) ? 1 : 0;
        }
    }
}

void afficherEntite(Entite e) {
    int idFinal = -1;

    // Choix du lutin selon la ligne (stockée dans e.lut) et la frame actuelle
    if (strcmp(e.lut, "1") == 0) {
        idFinal = (e.frame == 0) ? l1a : l1b;
    } else if (strcmp(e.lut, "2") == 0) {
        idFinal = (e.frame == 0) ? l2a : l2b;
    } else if (strcmp(e.lut, "3") == 0) {
        idFinal = (e.frame == 0) ? l3a : l3b;
    } else {
        idFinal = lovni;
    }

    // Affichage : on multiplie par 40 pour convertir la grille en pixels
    if (idFinal != -1) {
        afficherLutin(idFinal, e.colonne * 40, e.ligne * 40);
    }
}
