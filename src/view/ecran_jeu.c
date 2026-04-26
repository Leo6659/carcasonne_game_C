#include "view/ecran_jeu.h"

bool Slide(Texture2D img,int x_dep, int x_arrivee,int y_dep, int y_arrivee,float* t, float vitesse){  // retourne si l'animation est finie ou non
    
    if (*t < 1.0f) *t += vitesse ;  // vitesse est un nombre compris entre 0 et 1, t augmente à chq frame de vitesse
    if (*t > 1.0f) *t = 1.0f ;

    int x = x_dep + (int)((x_arrivee - x_dep) * (*t)) ; // par conséquant, on se rapproche d'arrivée à chq frame de machin%
    int y = y_dep + (int)((y_arrivee - y_dep) * (*t)) ;

    DrawTexture(img, x, y, WHITE) ;

    if (*t == 1) return true ;
    return false ;
}
