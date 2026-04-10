#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "generation_monstre.h"
#include "plateau.h"

void genererMonstres(Entite *monstres, int nb) {

    int plateau_temp[SIZE][SIZE];

    // init tableau temporaire pour éviter doublons
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            plateau_temp[i][j] = 0;
        }
    }

    int ligne = 0; // ligne du haut

    for (int i = 0; i < nb; i++) {

        int col;

        // éviter doublons
        do {
            col = rand() % SIZE;
        } while (plateau_temp[ligne][col] == 1);

        plateau_temp[ligne][col] = 1;

        monstres[i].ligne = ligne;
        monstres[i].colonne = col;

        int type = rand() % 4;

        if (type == 0) strcpy(monstres[i].lut, "1");
        else if (type == 1) strcpy(monstres[i].lut, "2");
        else if (type == 2) strcpy(monstres[i].lut, "3");
        else strcpy(monstres[i].lut, "ovni");
    }
}
