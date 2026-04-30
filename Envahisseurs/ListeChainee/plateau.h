#ifndef PLATEAU_H
#define PLATEAU_H

#define SIZE 20  // taille globale du plateau

// Allocation du tableau
int **alloc_tab(void);

// Initialisation à 0
void init(int **tab);

// Affichage du tableau
void print(int **tab);

// Libération mémoire
void free_tab(int **tab);

#endif
