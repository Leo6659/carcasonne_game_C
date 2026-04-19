#ifndef ACCEUIL
#define ACCEUIL

#include "raylib.h"
#include "view/button.h"
typedef struct home{
    Texture2D background ;
    Music OST ;
    button Play ;
    Rectangle tPlay ;
    Rectangle tRegle ;
    button Regles ;
} ecran_acceuil ;

ecran_acceuil CreerEcranAcceuil(int largeur, int hauteur) ;
void DessinerEcranAcceuil(ecran_acceuil* screen, Vector2 souris) ;
int CheckAcceuil(ecran_acceuil* screen) ;

#endif