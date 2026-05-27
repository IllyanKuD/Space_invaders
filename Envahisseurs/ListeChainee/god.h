#ifndef GOD_H
#define GOD_H

// L'utilisation de 'extern' permet de partager cette variable avec le main.c
extern int god_mode_actif;

// Fonction pour activer/désactiver le God Mode (Bascule/Toggle)
void alternerGodMode(void);

#endif
