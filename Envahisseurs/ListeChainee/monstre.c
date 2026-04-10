#include "../Graphique-2.0/libgraph.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "plateau.h"
//gcc main.c libgraph.c -o monstre -lSDL2 -lSDL2_ttf
//gcc monstre.c ../Graphique-2.0/libgraph.c -o monstre -lSDL2 -lSDL2_ttf

static int direction = 1;  // ✔ privé au fichier
typedef struct Entite {
    int ligne;
    int colonne;
    char lut[10];
} Entite;

static int lutin1, lutin2, lutin3, lutinovni;

void initLutins(int id1, int id2, int id3, int idovni) {
    lutin1 = id1;
    lutin2 = id2;
    lutin3 = id3;
    lutinovni = idovni;
}

void afficherEntite(Entite e) {

    int id;

    if (strcmp(e.lut, "1") == 0)
        id = lutin1;
    else if (strcmp(e.lut, "2") == 0)
        id = lutin2;
    else if (strcmp(e.lut, "3") == 0)
        id = lutin3;
    else
        id = lutinovni;

    afficherLutin(id, e.colonne * 50, e.ligne * 50);
}

void deplacerMonstres(Entite *monstres, int nb) {

    int hit_border = 0;

    // vérifier bordure
    for (int i = 0; i < nb; i++) {
        if (monstres[i].colonne >= SIZE - 1 && direction == 1)
            hit_border = 1;
        if (monstres[i].colonne <= 0 && direction == -1)
            hit_border = 1;
    }

    if (hit_border)
        direction = -direction;

    // déplacer tous les monstres
    for (int i = 0; i < nb; i++) {
        monstres[i].colonne += direction;
    }
}
