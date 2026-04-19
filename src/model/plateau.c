#include <stdlib.h>
#include "raylib.h"
#include "model/game_structures.h"

Plateau*  init_plateau(){
    Plateau *plateau_jeu = (Plateau*)malloc(sizeof(Plateau));
    if(plateau_jeu == NULL) return NULL ; //on sait jamais si ya plus d espace sur l'ordi meme si voila quoi
    plateau_jeu -> grille = (Tuile***)malloc(TAILLE_GRILLE*sizeof(Tuile**)) ;
    for(int i = 0 ; i < TAILLE_GRILLE ; i++)
    {
        plateau_jeu -> grille[i] = (Tuile**)malloc(TAILLE_GRILLE*sizeof(Tuile*));
    }
    for(int i = 0 ; i < TAILLE_GRILLE ; i++)
    {
        for(int y = 0 ; y < TAILLE_GRILLE ; y++)
        {
            plateau_jeu -> grille[i][y] = NULL ;
        }
    }
    return plateau_jeu ;
}

void desallouer_plateau(Plateau  **plateau_jeu)
{
  for(int i = 0; i < TAILLE_GRILLE; i++) {
    for(int y= 0 ; y < TAILLE_GRILLE; y++)
      if((*plateau_jeu)->grille[i][y] != NULL)
	free((*plateau_jeu)->grille[i][y]);
    free((*plateau_jeu)->grille[i]);
  }
  free((*plateau_jeu)->grille);
  free(*plateau_jeu);
  *plateau_jeu = NULL;
}