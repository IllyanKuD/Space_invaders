#include "score.h"
#include <stdio.h>
#include <stdlib.h>

#include "../Graphique-2.0/libgraph.h" 

#define TAILLE_BUFFER_SCORE 50  // Taille suffisante pour stocker "SCORE: XXXXX"

// Variables statiques pour garder en mémoire le lutin du score d'une image à l'autre
static int idLutinScore = -1;
static int ancienScore = -1;

void initialiserScore(int *score) {
    if (score != NULL) {
        *score = 0;
    }
    idLutinScore = -1;
    ancienScore = -1;
}

void ajouterPoints(int *score, int points) {
    if (score != NULL) {
        *score += points;
    }
}

void afficherScore(int score, int x, int y) {
    char texte[TAILLE_BUFFER_SCORE]; 
    
    // 1. Si le lutin n'existe pas encore (premier affichage), on le crée 
    if (idLutinScore == -1) {
        sprintf(texte, "SCORE: %d", score);
      
        idLutinScore = lutinTexte(texte, COULEUR_BLANC); 
        ancienScore = score;
    }
    // 2. Si le score a changé, on met à jour le texte 
    else if (score != ancienScore) {
        sprintf(texte, "SCORE: %d", score);
        changerLutinTexte(texte, COULEUR_BLANC, idLutinScore);
        ancienScore = score;
    }
    
    // 3. On affiche le lutin à l'écran
    afficherLutin(idLutinScore, x, y);
}
