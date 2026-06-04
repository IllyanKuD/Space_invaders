#ifndef MESSAGE_FIN_H
#define MESSAGE_FIN_H

typedef enum {
    FIN_VICTOIRE,
    FIN_DEFAITE_VIES,
    FIN_DEFAITE_INVASION
} TypeFin;

// Prototype de la fonction d'affichage
void afficherMessageFin(TypeFin type, int score);

#endif
