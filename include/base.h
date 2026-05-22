#ifndef BASE
#define BASE

#include "raylib.h"
#include "button.h"
#include "manette.h"

// Initialise une app
void init_app(char* name, int w, int h, int fps) ;
// Toggle la Musique en appuyant sur ²
bool PlayPauseMusic(Music musique, bool state) ;
// Retourne x% d'un nombre
int PourcentageDeNombre(int nombre, int pourcentage) ;
// Controle la Camera (touches directionnelles pour bouger, +/- pour Zoomer)
void CameraControls(Camera2D* camera, char key_pressed, int hauteur_ecran, int largeur_ecran) ;
// Controle la Camera à la manettr
void CameraControlsManette(Camera2D* camera, manette controller, int hauteur_ecran, int largeur_ecran) ;
// Désalloue un bouton
void Close_button(button bt) ;
// Ferme les Boutons Ps
void ClosePsButtonsTexture(Texture2D* PsButtons) ;
// Ferme l'app
void Close() ;

#endif