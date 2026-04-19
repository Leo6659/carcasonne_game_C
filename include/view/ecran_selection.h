#ifndef SELECTION
#define SELECTION
#include "raylib.h"
#include "view/button.h"
#include "view/button_struct.h"
#include <stdlib.h>

typedef struct ecran_select{
    Texture2D background ;
    Music OST ;
    Rectangle textAreas[5] ;
    char pl_selected[2] ;
    int nb_pl ;
} ecran_select ;

ecran_select CreerEcranSelect(int largeur, int hauteur) ;
void GererJoueurs(ecran_select* screen, Vector2 souris, int frame,int caractere_presse) ;
int Entrer_Joueurs(ecran_select* thisScreen, char** joueurs, int* erreur, char key, Vector2 souris) ;
void EntrerJoueurs_Draw(ecran_select* SelectScreen,char** joueurs, int error, int frame_num, Vector2 souris) ;

#endif