#ifndef ZONES
#define ZONES
#include "game_structures.h"
#include "tuile_validation.h"
#include <stdlib.h>

Zone* init_zone(TypeTerrain type) ;
void zone_interne_tuile(Tuile* tuile_piochee) ;
Zone* trouver_racine(Zone* zone_a_chercher_parent) ;
void fusion_zones(Zone* zone1 , Zone* zone2) ;
int calcul_points(Zone* racine) ;
void attribuer_points_et_meeples(Zone* racine,Joueur* liste_joueur,int points_zones, Meeple** tab, int nombre_joueurs) ;
void cote_reel(Tuile* tuile) ;
void initialiser_liste_abbayes(ListeAbbayes* liste);
void abbaye_pose(ListeAbbayes* liste , int x , int y , Zone* zone_a_attribuer, Meeple cible, Meeple** set_meeples, int indice, int proprio) ;
void attribuer_points_abbaye(ListeAbbayes* liste,Tuile*** grille,Joueur* liste_joueur, Meeple** meeples, int nombre_joueurs) ;
void desallouer_zones_tuile(Tuile* tuile, Plateau* plateau);
#endif