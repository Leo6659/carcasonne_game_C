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

// Gère toute la phase 1 d'un tour de Carcassonne
int GererPhase1(int phase, int* step,int tour, Tuile** tuile_actuelle, Tuile* paquet, bool* first_time,Tuile*** grille) ;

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

// Pose un meeple sur une zone de la tuile courante (z,q,s,d,espace ou croix,triangle,carre,rond,L3), return true si l'opération est finie
bool PlacerMeeple(Tuile* tuile_placee, Joueur* joueur,Meeple* meeple_a_placer,int char_pressed,int mode_jeu,Vector2 XY) ;

// Affiche tous les joueurs et leurs infos à l'écran
void AfficherJoueurs(Joueur* joueurs, int nombre_joueurs, int joueur_du_tour, int hauteur, int largeur) ;

// Vérifie si on a le droit de placer un meeple sur un côté spécifique de la tuile
bool autorisation_placer_meeple(Tuile* tuile, Joueur* joueur, Direction cote) ;

// Fait la fin d'un tour
void FinTourZones(Tuile* tuile_actuelle, Joueur* liste_joueurs, int joueur_du_tour,int nb_pl, Meeple cible, Meeple** set_meeples) ;

// Retourne une petite valeur pour le décalage X
int AttribuerDirectionX(char direction, float zoom) ;

// Retourne une petite valeur pour le décalage Y
int AttribuerDirectionY(char direction, float zoom) ;

// Affiche les Meeples déjà posés
void MeepleDraw(Meeple** tab, int nb_pl, float zoom) ;

// dessine les endoroits où on peut placer les meeples
void DrawPhase3(int mode, Vector2 coor, int largeur, float zoom, Tuile* tuile, Joueur* pl, Texture2D* PsButtons) ;

// Retourne le joueur qui a gagné
Joueur DeclarerGagnant(Joueur* liste, int nb_pl) ;

#endif