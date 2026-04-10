#ifndef GAME_SCREEN
#define GAME_SCREEN
#include "button.h"
// Animation pour glisser un Sprite de depart vers arrivée
bool Slide(Texture2D img,float zoom, int x_dep, int x_arrivee,int y_dep, int y_arrivee,float* t, float vitesse) ;
// Affiche le mélange des Tuiles
void AnimationMelange(Texture2D image, int* etape_melange, int largeur_ecran, int hauteur_ecran, float* etat_etape, bool* etape_finie);
// Linke les IDs des Tuiles à un Tableau de Texture2D de taille 24
Texture2D* InitImagesTuiles() ;
// Free et ferme un set de Texture2D de taille n
void CloseImagesTuiles(Texture2D* tilepack,int n) ;
#endif