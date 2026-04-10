#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "plateau.h"
#include "monstre.h"
#include "../Graphique-2.0/libgraph.h"

#define NB_MONSTRES 30

int main() {

    srand(time(NULL));

    if (!creerSurface(800, 600, "Monstres")) {
        return 1;
    }

    // =========================
    // LUTINS (chargés une seule fois)
    // =========================
    int lutin1 = chargerLutin("../Lutins/invader_monstre1_1.bmp", -1);
    int lutin2 = chargerLutin("../Lutins/invader_monstre2_1.bmp", -1);
    int lutin3 = chargerLutin("../Lutins/invader_monstre3_1.bmp", -1);
    int lutinovni = chargerLutin("../Lutins/invader_ovni.bmp", -1);

    initLutins(lutin1, lutin2, lutin3, lutinovni);

    // =========================
    // MONSTRES
    // =========================
    Entite monstres[NB_MONSTRES];

    for (int i = 0; i < NB_MONSTRES; i++) {

        // 3 lignes
        monstres[i].ligne = i / 10;

        // moitié gauche seulement
        monstres[i].colonne = rand() % (SIZE / 2);

        int type = rand() % 4;

        if (type == 0) strcpy(monstres[i].lut, "1");
        else if (type == 1) strcpy(monstres[i].lut, "2");
        else if (type == 2) strcpy(monstres[i].lut, "3");
        else strcpy(monstres[i].lut, "ovni");
    }

    // =========================
    // BOUCLE DE JEU
    // =========================
    evenement evt;
    char touche;
    int running = 1;

    while (running) {

        effacerSurface();

        // mouvement global
        deplacerMonstres(monstres, NB_MONSTRES);

        // affichage
        for (int i = 0; i < NB_MONSTRES; i++) {
            afficherEntite(monstres[i]);
        }

        majSurface();
        pauseIHM(200);

        lireEvenement(&evt, &touche);
        if (evt == quitter || (evt == touchePresse && touche == 'q')) {
            running = 0;
        }
    }

    fermerSurface();
    return 0;
}
