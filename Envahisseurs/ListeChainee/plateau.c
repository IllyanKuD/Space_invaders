#include <stdio.h>
#include <stdlib.h>

#define SIZE 10  // variable globale pour la taille du plateau

// Allocation
int **alloc_tab() {
    int **tab = malloc(SIZE * sizeof(int *));
    if (!tab) return NULL;

    for (int i = 0; i < SIZE; i++) {
        tab[i] = malloc(SIZE * sizeof(int));
        if (!tab[i]) return NULL;
    }
    return tab;
}

// Initialisation
void init(int **tab) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            tab[i][j] = 0;
        }
    }
}

// Affichage
void print(int **tab) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", tab[i][j]);
        }
        printf("\n");
    }
}

// FREE
void free_tab(int **tab) {
    for (int i = 0; i < SIZE; i++) {
        free(tab[i]);
    }
    free(tab);
}


