#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "bombe.h"
#include "plateau.h"
#include "monstre.h"
#include "vaisseau.h"
#include "../Graphique-2.0/libgraph.h"
#include "collisions.h"
#include "trool.h"
#include "god.h"
#include "score.h"
#define NB_MONSTRES 30
#define NB_BOUCLIERS 4 
int main(void) {

    srand(time(NULL));

    // Initialisation de la fenêtre
    if (!creerSurface(800, 600, "Space Invaders Polytech_Lille")) {
        return 1;
    }
    //Initialisation score
    int monScore;
    initialiserScore(&monScore);
    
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
    
    int lutinVaisseau = chargerLutin("../Lutins/invader_canon.bmp", -1);
    int lutinMissile = chargerLutin("../Lutins/invader_bombe.bmp", -1); 
    
    // Initialisation interne 
    initLutins(lutin1_a, lutin1_b, lutin2_a, lutin2_b, lutin3_a, lutin3_b, lutinovni);

    // =========================
    // INITIALISATION ENTITÉS
    // =========================
    
    // 1. Les Monstres
    Entite monstres[NB_MONSTRES];
    for (int i = 0; i < NB_MONSTRES; i++) {
        monstres[i].ligne = i / 10;   // 0, 1 ou 2
        monstres[i].colonne = i % 10; // 0 à 9
        monstres[i].frame = 0;
	monstres[i].actif = 1;
        // On nomme le lutin "1", "2" ou "3" selon la ligne
        snprintf(monstres[i].lut, sizeof(monstres[i].lut), "%d", (unsigned char)(monstres[i].ligne + 1));
    }

    // 2. Les Bombes
 Bombe *listeBombes = NULL; 

    // 3. Les Boucliers
    Bouclier boucliers[NB_BOUCLIERS] = {
      {100, 500, 3},
      {300, 500, 3},
      {500, 500, 3},
      {700, 500, 3}
    };
    // 4. Création et initialisation du vaisseau et de son chargeur
    Vaisseau joueur;
    initVaisseau(&joueur, lutinVaisseau, 800, 600);
    
    // Tableau pour gérer la rafale
   Missile *listeMissiles = NULL; 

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

        // Tir aléatoire des monstres
        if (rand() % 15 == 0) {
           lancerBombe(&listeBombes, monstres, NB_MONSTRES); 
        }

        // Faire monter TOUS les tirs actifs du joueur
        actualiserMissiles(&listeMissiles);

        // Mise à jour de la position des bombes 
        actualiserBombes(&listeBombes);
        
        // Refroidissement du canon du vaisseau
        actualiserRecharge(&joueur);

	// Gestion collisions montres

	gererCollisions(&listeMissiles, monstres,NB_MONSTRES, &monScore);


	// Gestion collisions vaisseau
      
        
	if (gererCollisionsVaisseau(&listeBombes, &joueur)) {
	  if (god_mode_actif) {
	    // Le missile nous touche mais on ne meurt pas !
	    printf("[GOD MODE] Ouf ! Une bombe vous a traverse sans faire de degats.\n");
	  } else {
	    // Comportement normal : mort instantanée
	    printf("GAME OVER\n");
	    running = 0; 
	  }
        }
	// Gestion collisions boucliers
        gererCollisionsBoucliers(&listeMissiles, &listeBombes, boucliers, NB_BOUCLIERS);


        // --- ÉTAPE 2 : AFFICHAGE ---

        // Dessin des monstres}
        for (int i = 0; i < NB_MONSTRES; i++) {
	    if (monstres[i].actif) {
		afficherEntite(monstres[i]);
	      }
	    }
	 
        // Dessin des missiles du joueur 
       Missile *m = listeMissiles;
while (m != NULL) {
    afficherLutin(lutinMissile, m->x, m->y); // 
    m = m->suivant; // On passe au missile suivant
}

        // Dessin des bombes
       Bombe *b = listeBombes;
        while (b != NULL) {
            afficherLutin(lutinBombe, b->x, b->y);
            b = b->suivant; // On passe à la suivante
        }

        // Dessin des boucliers
        if (lutinBouclier >= 0) {
            for (int i = 0; i < NB_BOUCLIERS; i++) {
                if (boucliers[i].vie > 0) {
                    afficherLutin(lutinBouclier, boucliers[i].x, boucliers[i].y);
                }
            }
        }
       
        // Dessin du vaisseau du joueur
        afficherVaisseau(joueur);

	// Affiche le score en haut à gauche à la position X=10, Y=10
	afficherScore(monScore, 10, 10); 
        // On rafraîchit l'écran UNE SEULE fois une fois tout dessiné
        majSurface();
        pauseIHM(35);

        // --- ÉTAPE 3 : ÉVÉNEMENTS ---
        lireEvenement(&evt, &touche);
        
        if (evt == quitter) {
            running = 0;
        } 
        else if (evt == touchePresse) {
            printf("Touche pressee : %c (Code ASCII: %d)\n", touche, touche);
            deplacerVaisseau(&joueur, touche, 800);
            
            // Gestion du tir en rafale (Espace ou code 0)
            if (touche == 0 || touche == ' ') {
                lancerMissileRafale(&listeMissiles, &joueur);
            }
            
            if (touche == 'q' || touche == 'Q') {
                running = 0;
            }
	    if (touche == 't' || touche == 'T') {
                trool();
            }
	    // Activation / Désactivation du God Mode
            if (touche == 'y' || touche == 'Y') {
                alternerGodMode();
            }
        }
    }

    // =========================
    // NETTOYAGE FINAL
    // =========================
    Bombe *courant = listeBombes;
    while (courant != NULL) {
        Bombe *aSupprimer = courant;
        courant = courant->suivant; 
        free(aSupprimer);           
    }
    listeBombes = NULL;            

    
    nettoyerLutins(); 
    fermerSurface(); 
    
    return 0;
}
