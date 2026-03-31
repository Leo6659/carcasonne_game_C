#ifndef SELECTION
#define SELECTION
#include "raylib.h"
#include "button.h"
#include "button_struct.h"
#include <stdlib.h>

typedef struct ecran_select{
    Texture2D background ;
    Music OST ;
    char pl_selected[2] ;
    int nb_pl ;
} ecran_select ;

ecran_select CreerEcranSelect(int largeur, int hauteur) ;
void GererJoueurs(ecran_select* screen, Vector2 souris, int frame) ;

#endif