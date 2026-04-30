
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "bombe.h"
#include "plateau.h"
#include "monstre.h"
#include "../Graphique-2.0/libgraph.h"

#define NB_MONSTRES 30
#define NB_BOUCLIERS 4 

int main(void) {

    srand(time(NULL));

    // Initialisation de la fenêtre
    if (!creerSurface(800, 600, "Space Invaders - Monstres et Boucliers")) {
        return 1;
    }

    // =========================
    // CHARGEMENT DES LUTINS
    // =========================
    int lutin1_a = chargerLutin("../Lutins/invader_monstre1_1.bmp", -1);
    int lutin1_b = chargerLutin("../Lutins/invader_monstre1_2.bmp", -1);

    int lutin2_a = chargerLutin("../Lutins/invader_monstre2_1.bmp", -1);
    int lutin2_b = chargerLutin("../Lutins/invader_monstre2_2.bmp", -1);

    int lutin3_a = chargerLutin("../Lutins/invader_monstre3_1.bmp", -1);
    int lutin3_b = chargerLutin("../Lutins/invader_monstre3_2.bmp", -1);
    
    int lutinovni = chargerLutin("../Lutins/invader_ovni.bmp", -1);
    int lutinBouclier = chargerLutin("../Lutins/invader_bouclier.bmp", -1); 
    int lutinBombe = chargerLutin("../Lutins/invader_bombe.bmp", -1);

    // Initialisation interne de tes monstres (pour l'affichage)
    initLutins(lutin1_a, lutin1_b, lutin2_a, lutin2_b, lutin3_a, lutin3_b, lutinovni);
    // =========================
    // INITIALISATION ENTITÉS
    // =========================
    
    // 1. Les Monstres
    Entite monstres[NB_MONSTRES];
    for (int i = 0; i < NB_MONSTRES; i++) {
        monstres[i].ligne = i / 10;   // 0, 1 ou 2
        monstres[i].colonne = i % 10;// 0 à 9
	monstres[i].frame = 0;
        // On nomme le lutin "1", "2" ou "3" selon la ligne
        snprintf(monstres[i].lut, sizeof(monstres[i].lut), "%d", (unsigned char)(monstres[i].ligne + 1));
    }

    // 2. Les Bombes
    Bombe bombes[MAX_BOMBES];
    initBombes(bombes);

    // 3. Les Boucliers
    int xBoucliers[] = {100, 300, 500, 700};
    int yBoucliers = 500;

    // =========================
    // BOUCLE DE JEU
    // =========================
    evenement evt;
    char touche;
    int running = 1;

    while (running) {
        effacerSurface();

        // --- ÉTAPE 1 : LOGIQUE ---

        // Déplacement latéral des monstres
        deplacerMonstres(monstres, NB_MONSTRES);

        // Tir aléatoire : 1 chance sur 15 à chaque tour (ajuste pour la difficulté)
        if (rand() % 15 == 0) {
            lancerBombe(bombes, monstres, NB_MONSTRES);
        }

        // Mise à jour de la position des bombes (chute)
        actualiserBombes(bombes);

        // --- ÉTAPE 2 : AFFICHAGE ---

        // Dessin des monstres
        for (int i = 0; i < NB_MONSTRES; i++) {
            afficherEntite(monstres[i]);
        }
    
        // Dessin des bombes
        for (int i = 0; i < MAX_BOMBES; i++) {
            if (bombes[i].active) {
                afficherLutin(lutinBombe, bombes[i].x, bombes[i].y);
            }
        }

        // Dessin des boucliers
        if (lutinBouclier >= 0) {
            for (int i = 0; i < NB_BOUCLIERS; i++) {
                afficherLutin(lutinBouclier, xBoucliers[i], yBoucliers);
            }
        }

        majSurface();
        pauseIHM(300); // Réduit à 100 pour plus de fluidité

        // --- ÉTAPE 3 : ÉVÉNEMENTS ---
        lireEvenement(&evt, &touche);
        if (evt == quitter || (evt == touchePresse && touche == 'q')) {
            running = 0;
        }
    }

    // =========================
    // NETTOYAGE FINAL
    // =========================
    nettoyerLutins(); 
    fermerSurface(); 
    
    return 0;
}
