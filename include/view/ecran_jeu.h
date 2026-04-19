#ifndef GAME_SCREEN
#define GAME_SCREEN
#include "view/button.h"
bool Slide(Texture2D img,int x_dep, int x_arrivee,int y_dep, int y_arrivee,float* t, float vitesse) ;
void AnimationMelange(Texture2D image, int* etape_melange, int largeur_ecran, int hauteur_ecran, float* etat_etape, bool* etape_finie) ;
#endif