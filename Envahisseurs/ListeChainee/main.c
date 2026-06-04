#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "bombe.h"
#include "monstre.h"
#include "vaisseau.h"
#include "../Graphique-2.0/libgraph.h"
#include "collisions.h"
#include "trool.h"
#include "god.h"
#include "score.h"
#include "message_fin.h"
// ========================
// CONSTANTES GLOBALES 
// ==============================
#define LARGEUR_ECRAN       800
#define HAUTEUR_ECRAN       600

#define NB_MONSTRES         30
#define MONSTRES_PAR_LIGNE  10
#define PROBA_TIR_MONSTRE   15  // Plus le nombre est grand, moins ils tirent vite

#define NB_BOUCLIERS        4 
#define HAUTEUR_BOUCLIERS   500
#define VIE_MAX_BOUCLIERS   3

#define DELAI_FRAME         35  // Gère la vitesse du jeu (ms)

// Positions de l'interface graphique (HUD)
#define SCORE_X             10
#define SCORE_Y             10
#define VIES_X              650
#define VIES_Y              10

// =========================================================================
// PROGRAMME PRINCIPAL
// =========================================================================
int main(void) {

    srand(time(NULL));

    // Initialisation de la fenêtre
    if (!creerSurface(LARGEUR_ECRAN, HAUTEUR_ECRAN, "Space Invaders Polytech_Lille")) {
        return 1;
    }
    
    // Initialisation du score
    int monScore;
    initialiserScore(&monScore);
    
    // =========================================
    // CHARGEMENT DES LUTINS
    // =========================================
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
    int lutinMissile = chargerLutin("../Lutins/invader_missile.bmp", -1); 
    
    // Initialisation interne du module monstre
    initLutins(lutin1_a, lutin1_b, lutin2_a, lutin2_b, lutin3_a, lutin3_b, lutinovni);

    // =========================================
    // INITIALISATION ENTITÉS
    // =========================================
    
    // 1. Les Monstres
    Entite monstres[NB_MONSTRES];
    for (int i = 0; i < NB_MONSTRES; i++) {
        monstres[i].ligne = i / MONSTRES_PAR_LIGNE;   
        monstres[i].colonne = i % MONSTRES_PAR_LIGNE; 
        monstres[i].frame = 0;
        monstres[i].actif = 1;
        // On nomme le lutin "1", "2" ou "3" selon la ligne
        snprintf(monstres[i].lut, sizeof(monstres[i].lut), "%d", (unsigned char)(monstres[i].ligne + 1));
    }

    // 2. Les Bombes
    Bombe *listeBombes = NULL; 

    // 3. Les Boucliers
    Bouclier boucliers[NB_BOUCLIERS] = {
      {100, HAUTEUR_BOUCLIERS, VIE_MAX_BOUCLIERS},
      {300, HAUTEUR_BOUCLIERS, VIE_MAX_BOUCLIERS},
      {500, HAUTEUR_BOUCLIERS, VIE_MAX_BOUCLIERS},
      {700, HAUTEUR_BOUCLIERS, VIE_MAX_BOUCLIERS}
    };
    
    // 4. Création et initialisation du vaisseau
    Vaisseau joueur;
    initVaisseau(&joueur, lutinVaisseau, LARGEUR_ECRAN, HAUTEUR_ECRAN);
    
    // Liste chaînée pour gérer les tirs du joueur
    Missile *listeMissiles = NULL; 

    // =========================================
    // BOUCLE DE JEU
    // =========================================
    evenement evt;
    char touche;
    int running = 1;
    
    while (running) {
        effacerSurface();

        // --- ÉTAPE 1 : LOGIQUE ---

        // Déplacement latéral des monstres
        deplacerMonstres(monstres, NB_MONSTRES);

        // Tir aléatoire des monstres basé sur la constante de cadence
        if (rand() % PROBA_TIR_MONSTRE == 0) {
           lancerBombe(&listeBombes, monstres, NB_MONSTRES); 
        }

        // Faire monter TOUS les tirs actifs du joueur
        actualiserMissiles(&listeMissiles);

        // Mise à jour de la position des bombes 
        actualiserBombes(&listeBombes);
        
        // Refroidissement du canon du vaisseau
        actualiserRecharge(&joueur);

        // Gestion collisions monstres
        gererCollisions(&listeMissiles, monstres, NB_MONSTRES, &monScore);

        // Gestion collisions vaisseau
        if (gererCollisionsVaisseau(&listeBombes, &joueur)) {
            if (god_mode_actif) {
                printf("[GOD MODE] Ouf ! Une bombe vous a traverse sans faire de degats.\n");
            } else {
                joueur.vies--; 
                printf("Aïe ! Vies restantes : %d\n", joueur.vies);
                
                if (joueur.vies <= 0) { ;
		    afficherMessageFin(FIN_DEFAITE_VIES, monScore);
                    running = 0; 
                }
            }
        }

        // Gestion collisions boucliers
        gererCollisionsBoucliers(&listeMissiles, &listeBombes, boucliers, NB_BOUCLIERS);
	//  Les monstres arrivent en bas
        if (running && verifierInvasion(monstres, NB_MONSTRES)) {
            afficherMessageFin(FIN_DEFAITE_INVASION, monScore);
            running = 0;
        }

        //   les monstres sont tués
        if (running && verifierVictoire(monstres, NB_MONSTRES)) {
            afficherMessageFin(FIN_VICTOIRE, monScore);
            running = 0;
        }
	
        // --- ÉTAPE 2 : AFFICHAGE ---

        // Dessin des monstres actifs
        for (int i = 0; i < NB_MONSTRES; i++) {
            if (monstres[i].actif) {
                afficherEntite(monstres[i]);
            }
        }
     
        // Dessin des missiles du joueur 
        Missile *m = listeMissiles;
        while (m != NULL) {
            afficherLutin(lutinMissile, m->x, m->y); 
            m = m->suivant; 
        }

        // Dessin des bombes des monstres
        Bombe *b = listeBombes;
        while (b != NULL) {
            afficherLutin(lutinBombe, b->x, b->y);
            b = b->suivant; 
        }

        // Dessin des boucliers encore en vie
        if (lutinBouclier >= 0) {
            for (int i = 0; i < NB_BOUCLIERS; i++) {
                if (boucliers[i].vie > 0) {
                    afficherLutin(lutinBouclier, boucliers[i].x, boucliers[i].y);
                }
            }
        }
       
        // Dessin du vaisseau du joueur
        afficherVaisseau(joueur);

        // Affichage des éléments du HUD (Score et Vies)
        afficherScore(monScore, SCORE_X, SCORE_Y);
        afficherVies(joueur, VIES_X, VIES_Y);
        
        // Rafraîchissement de l'écran et timing de la boucle
        majSurface();
        pauseIHM(DELAI_FRAME);

        // --- ÉTAPE 3 : ÉVÉNEMENTS ---
        lireEvenement(&evt, &touche);
        
        if (evt == quitter) {
            running = 0;
        } 
        else if (evt == touchePresse) {
	  //printf("Touche pressee : %c (Code ASCII: %d)\n", touche, touche);
            deplacerVaisseau(&joueur, touche, LARGEUR_ECRAN);
            
            // Gestion du tir (Espace ou code 0)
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

    // =========================================
    // NETTOYAGE FINAL
    // =========================================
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
