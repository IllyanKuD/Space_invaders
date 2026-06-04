
#include "message_fin.h"
#include <stdio.h>

void afficherMessageFin(TypeFin type, int score) {
    printf("\n=========================================\n");
    
    switch (type) {
        case FIN_VICTOIRE:
            printf("         FÉLICITATIONS : GAGNÉ !         \n");
            printf("     Vous avez repoussé l'invasion !     \n");
            break;
        case FIN_DEFAITE_VIES:
            printf("       DÉFAITE : VAISSEAU DÉTRUIT        \n");
            printf("    Vous avez épuisé toutes vos vies...  \n");
            break;
        case FIN_DEFAITE_INVASION:
            printf("           DÉFAITE : INVASION !          \n");
            printf("   Les monstres ont envahi la Terre...   \n");
            break;
    }
    
    printf("         Score final : %d points         \n", score);
    printf("=========================================\n");
}
