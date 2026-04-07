#include <stdio.h>
#include <stdbool.h>
#include "libgraph.h"

int main(int argc, char *argv[]) {
    // 1. Initialisation
    if (!creerSurface(800, 600, "Apparition / Disparition")) {
        return 1;
    }

    // 2. Chargement du monstre
    // int monLutin = chargerLutin("../Lutins/invader_monstre1_1.bmp", -1);
    int monLutin = chargerLutin("../Lutins/images.bmp", -1);

    evenement evt;
    char touche;
    bool running = true;
    int x=0; int y=0;
    // 3. Boucle de clignotement
    while (running) {
        x = rand() % 700; // Position X aléatoire entre 0 et 700
	y = rand() % 500; // Position Y aléatoire entre 0 et 500
        // --- ÉTAPE 1 : APPARAÎTRE ---
        effacerSurface();           
        if (monLutin >= 0) {
            afficherLutin(monLutin, x, y); 
        }
        majSurface();               
        
        // --- ÉTAPE 2 : ATTENDRE (Monstre visible) ---
        pauseIHM(1000);             

        // --- ÉTAPE 3 : DISPARAÎTRE ---
        effacerSurface();            
        majSurface();              
        
        // --- ÉTAPE 4 : ATTENDRE (Écran vide) ---
        pauseIHM(1000);            

        // On vérifie si l'utilisateur veut quitter
        lireEvenement(&evt, &touche);
        if (evt == quitter || (evt == touchePresse && touche == 'q')) {
            running = false;
        }
        
        // La boucle repart à l'étape 1 : RE-APPARAÎTRE
    }

    // 4. Nettoyage
    nettoyerLutins();
    fermerSurface();

    return 0;
}
