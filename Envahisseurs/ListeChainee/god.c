#include <stdio.h>
#include "god.h"

// Initialisation de la variable globale
int god_mode_actif = 0;

void alternerGodMode(void) {
    god_mode_actif = !god_mode_actif;
    
    if (god_mode_actif) {
        printf("\n[CHEAT] GOD MODE ACTIVE ! Vous etes invincible.\n");
    } else {
        printf("\n[CHEAT] GOD MODE DESACTIVE ! Retour a la dure realite.\n");
    }
}
