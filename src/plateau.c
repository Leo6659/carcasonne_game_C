#include <stdlib.h>
#include "raylib.h"
#include "tuile_operations.h"
#include "zone.h"

Plateau* init_plateau(){
    Plateau *plateau_jeu = (Plateau*)malloc(sizeof(Plateau));
    if(plateau_jeu == NULL) return NULL ; // on sait jamais si ya plus d espace sur l'ordi meme si voila quoi
    plateau_jeu -> grille = (Tuile***)malloc(TAILLE_GRILLE*sizeof(Tuile**)) ;
    for(int i = 0 ; i < TAILLE_GRILLE ; i++){
        plateau_jeu -> grille[i] = (Tuile**)malloc(TAILLE_GRILLE*sizeof(Tuile*));
    }
    for(int i = 0 ; i < TAILLE_GRILLE ; i++){
        for(int y = 0 ; y < TAILLE_GRILLE ; y++){
            plateau_jeu -> grille[i][y] = NULL ;
        }
    }
    return plateau_jeu ;
}

void desallouer_plateau(Plateau** plateau_jeu){
  // Passe 1 : désallouer uniquement les zones
  for(int i = 0; i < TAILLE_GRILLE; i++)
    for(int y = 0; y < TAILLE_GRILLE; y++)
      if((*plateau_jeu)->grille[i][y] != NULL){
          Tuile* tuile = (*plateau_jeu)->grille[i][y] ;
          (*plateau_jeu)->grille[i][y] = NULL ;
          desallouer_zones_tuile(tuile, *plateau_jeu);
      }

  // Passe 2 : désallouer la grille
  for(int i = 0; i < TAILLE_GRILLE; i++)
    free((*plateau_jeu)->grille[i]);
  free((*plateau_jeu)->grille);
  free(*plateau_jeu);
  *plateau_jeu = NULL;
}