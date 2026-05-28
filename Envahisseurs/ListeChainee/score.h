#ifndef SCORE_H
#define SCORE_H

// Initialise le score à 0
void initialiserScore(int *score);

// Ajoute des points au score
void ajouterPoints(int *score, int points);

// Affiche le score à l'écran aux coordonnées (x, y)
void afficherScore(int score, int x, int y);

#endif
