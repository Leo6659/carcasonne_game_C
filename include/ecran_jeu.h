#ifndef GAME_SCREEN
#define GAME_SCREEN
#include "button.h"
#include "game_structures.h"
// Initialise les joueurs
Joueur* init_joueurs(char** noms_joueurs, int nb_joueurs) ;

// Animation pour glisser un Sprite de depart vers arrivée
bool Slide(Texture2D img,float zoom, int x_dep, int x_arrivee,int y_dep, int y_arrivee,float* t, float vitesse) ;

// Affiche le mélange des Tuiles
void AnimationMelange(Texture2D image, int* etape_melange, int largeur_ecran, int hauteur_ecran, float* etat_etape, bool* etape_finie) ;

// Linke les IDs des Tuiles à un Tableau de Texture2D de taille 24
Texture2D* InitImagesTuiles() ;

// Free et ferme un set de Texture2D de taille n
void CloseImagesTuiles(Texture2D* tilepack,int n) ;

// Affiche la phase 1 (pioche) d'un tour de Carcassonne, return la step de la phase
int DrawPhase1(int etape,int* etape_melange, float*t, int largeur_ecran, int hauteur_ecran, bool* first_time,Tuile* tile,Texture2D* pack, Texture2D verso) ;

// Donne des coordonnées en pixels pour un tableau[y][x]
Vector2 BoardToScreen(int x, int y) ;

// Trouve l'endroit du tableau le plus proche de là où pointe la souris
Vector2 ScreenToBoard(Vector2 endroit) ;

// Affiche le board avec toutes les tuiles déjà posées
void AfficherTuilesPosees(Plateau* board, Texture2D* texture_pack) ;

// Affiche une tuile tounée (ou pas), clarification de DrawTexturePro
void AfficherTuileTournee(Texture2D tex, Vector2 destination, int rota, Color couleur) ;

// Met la Tuile sur le Plateau
void PoserTuile(Tuile* tuile, Plateau* tableau, Vector2 position) ;

// Affiche tous les joueurs et leurs infos à l'écran
void AfficherJoueurs(Joueur* joueurs, int nombre_joueurs, int hauteur, int largeur) ;

#endif