#include "collisions.h"

#define LARGEUR_MONSTRE 32
#define HAUTEUR_MONSTRE 32
#define LARGEUR_MISSILE 6
#define HAUTEUR_MISSILE 12

#define LARGEUR_VAISSEAU 32
#define HAUTEUR_VAISSEAU 32
#define LARGEUR_BOMBE 6
#define HAUTEUR_BOMBE 12

#define LARGEUR_BOUCLIER 40
#define HAUTEUR_BOUCLIER 32

// Fonction interne : Renvoie 1 si deux rectangles se chevauchent, 0 sinon
static int verifierBoiteCollision(int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2) {
    return (x1 < x2 + w2 &&
            x1 + w1 > x2 &&
            y1 < y2 + h2 &&
            y1 + h1 > y2);
}

void gererCollisions(Missile tirs[], int tailleTirs, Entite monstres[], int nbMonstres) {
    for (int i = 0; i < tailleTirs; i++) {
        // On ne teste que les missiles qui volent
        if (tirs[i].actif) {
            
            for (int j = 0; j < nbMonstres; j++) {
                // On ne teste que les monstres encore vivants
                if (monstres[j].actif) {
                    int monstreX = monstres[j].colonne * 40;
                    int monstreY = monstres[j].ligne * 40;
                    
                    // Vérification du crash avec les bonnes coordonnées en pixels
                    if (verifierBoiteCollision(tirs[i].x, tirs[i].y, LARGEUR_MISSILE, HAUTEUR_MISSILE,
                                               monstreX, monstreY, LARGEUR_MONSTRE, HAUTEUR_MONSTRE)) {
                        
                        tirs[i].actif = 0;     // Le missile disparaît
                        monstres[j].actif = 0;  // Le monstre meurt !
                        
                        break; // Ce missile a touché, on passe au suivant
                    }
                }
            }
            
        }
    }
}

int gererCollisionsVaisseau(Bombe bombes[], int maxBombes, Vaisseau *joueur) {
    for (int i = 0; i < maxBombes; i++) {
        // On ne teste que les bombes qui tombent 
        if (bombes[i].active) {
            
            // Vérification du crash entre la bombe i et le vaisseau
            if (verifierBoiteCollision(bombes[i].x, bombes[i].y, LARGEUR_BOMBE, HAUTEUR_BOMBE,
                                       joueur->x, joueur->y, LARGEUR_VAISSEAU, HAUTEUR_VAISSEAU)) {
                
                bombes[i].active = 0; // 
                
                printf("BIM ! Le vaisseau a ete touche !\n");
                
                return 1;             }
        }
    }
    return 0; // Aucune bombe n'a touché le vaisseau 
}


void gererCollisionsBoucliers(Missile tirs[], int tailleTirs, Bombe bombes[], int maxBombes, Bouclier boucliers[], int nbBoucliers) {
    
    // JOUEUR 
    for (int i = 0; i < tailleTirs; i++) {
        if (tirs[i].actif) {
            for (int j = 0; j < nbBoucliers; j++) {
                // On ne teste que les boucliers encore entiers (vie > 0)
                if (boucliers[j].vie > 0) {
                    if (verifierBoiteCollision(tirs[i].x, tirs[i].y, LARGEUR_MISSILE, HAUTEUR_MISSILE,
                                               boucliers[j].x, boucliers[j].y, LARGEUR_BOUCLIER, HAUTEUR_BOUCLIER)) {
                        
                        tirs[i].actif = 0;       // Le missile du joueur est arrêté
                        boucliers[j].vie--;     // Le bouclier subit des dégâts obligatoires (attention à ne pas tirer sur tes propres protections !)
                        break;
                    }
                }
            }
        }
    }

    // 2 MONSTRES
    for (int i = 0; i < maxBombes; i++) {
        if (bombes[i].active) {
            for (int j = 0; j < nbBoucliers; j++) {
                if (boucliers[j].vie > 0) {
                    if (verifierBoiteCollision(bombes[i].x, bombes[i].y, LARGEUR_BOMBE, HAUTEUR_BOMBE,
                                               boucliers[j].x, boucliers[j].y, LARGEUR_BOUCLIER, HAUTEUR_BOUCLIER)) {
                        
                        bombes[i].active = 0;    // La bombe du monstre explose sur le bouclier
                        boucliers[j].vie--;     // Le bouclier encaisse et perd 1 PV
                        break;
                    }
                }
            }
        }
    }
}
