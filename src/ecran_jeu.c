#include "ecran_jeu.h"
#include "game_structures.h"
#include "tuile_operations.h"
#include "manette.h"
#include "zone.h"
#include <stdlib.h>
#include <stdio.h>

Joueur* init_joueurs(char** noms_joueurs, int nb_joueurs){
    // Allocation mémoire pour la liste de joueurs
    Joueur* liste_joueurs = malloc(nb_joueurs * sizeof(Joueur)) ;

    // Initialisation des joueurs
    for (int i = 0; i < nb_joueurs; i++) {
        liste_joueurs[i].id = i ;

        // Initialiser le nom du joueur
        int j = 0 ;
        while (noms_joueurs[i][j] != '\0') {
            liste_joueurs[i].nom[j] = noms_joueurs[i][j] ;
            j++ ;
        }
        liste_joueurs[i].nom[j] = '\0' ; // Ajouter un caractère de fin de chaîne

        // Initialiser le score et le nombre de meeples
        liste_joueurs[i].score = 0 ;
        liste_joueurs[i].meeples_restants = 7 ;
    }

    return liste_joueurs ;
}

Texture2D* InitImagesTuiles(){
    Texture2D* tilepack = (Texture2D*)malloc(24*sizeof(Texture2D)) ;
    char nom_fichier[26] ; // Taille de "data/images/tuiles/23.png", chaîne la plus longue possible + "\0"
    for (int i = 0; i<24; i++){
        sprintf(nom_fichier,"data/images/tuiles/%d.png", i+1) ;
        Image tmp = LoadImage(nom_fichier) ;
        tilepack[i] = LoadTextureFromImage(tmp) ;
        UnloadImage(tmp) ;
    }
    return tilepack ;
}

void CloseImagesTuiles(Texture2D* tilepack, int n){
    for (int i = 0; i<n; i++)
        UnloadTexture(tilepack[i]) ;
    free(tilepack) ;
}

bool Slide(Texture2D img,float zoom, int x_dep, int x_arrivee,int y_dep, int y_arrivee,float* t, float vitesse){

    if (*t < 1.0f) *t += vitesse ;
    if (*t > 1.0f) *t = 1.0f ;

    int x = x_dep + (int)((x_arrivee - x_dep) * (*t)) ;
    int y = y_dep + (int)((y_arrivee - y_dep) * (*t)) ;

    DrawTextureEx(img, (Vector2){x,y} , 0, zoom , WHITE) ;

    if (*t >= 1.0f)
        return true ;
    return false ;
}

void AnimationMelange(Texture2D image, int* etape_melange, int largeur_ecran, int hauteur_ecran, float* etat_etape, bool* etape_finie){
    if (*etape_melange == 1){
        *etape_finie = Slide(image,1,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2+50,hauteur_ecran/2,etat_etape+1,0.3f);
        if (*etape_finie)
            (*etape_melange)++ ;
    }
    else if (*etape_melange == 2){
        *etape_finie = Slide(image,1,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2,hauteur_ecran/2+50,etat_etape+2,0.3f);
        if (*etape_finie)
            (*etape_melange)++ ;
    }

    DrawTexture(image,largeur_ecran/2,hauteur_ecran/2,WHITE) ;
    DrawTexture(image,largeur_ecran/2,hauteur_ecran/2-15,WHITE) ;

    if (*etape_melange == 0){
        *etape_finie = Slide(image,1,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2,hauteur_ecran/2+50,etat_etape,0.3f) ;
        if (*etape_finie)
            (*etape_melange)++ ;
    }
    else if (*etape_melange == 3){
        *etape_finie = Slide(image,1,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2+50,hauteur_ecran/2,etat_etape+3,0.3f) ;
        if (*etape_finie)
            (*etape_melange)++ ;
    }
}

int DrawPhase1(int etape,int* etape_melange, float*t, int largeur_ecran, int hauteur_ecran, bool* first_time,Tuile* tile,Texture2D* pack, Texture2D verso){
    if (etape == 0){
        *etape_melange = 0 ;
        t[0] = t[1] = t[2] = t[3] = 0 ;
        etape = 1 ;
    }
    bool etape_finie = false ;
    AnimationMelange(verso,etape_melange, largeur_ecran, hauteur_ecran, t, &etape_finie) ;
    if (*etape_melange >= 4 && etape == 1){
        etape = 2 ;
        t[0] = 0 ;
    }
    if (etape == 2){
        if(Slide(verso,1,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2,hauteur_ecran+200,t,0.05f)){
            etape = 3 ;
            t[1] = 0 ;
        }
    }
    if (etape == 3){
        Slide(pack[tile->id - 1],3,largeur_ecran/2,largeur_ecran/2,hauteur_ecran+200,hauteur_ecran/2,t+1,0.05f) ;
        *first_time = true ;
    }
    return etape ;
}

int GererPhase1(int phase, int* step, int tour, Tuile** tuile_actuelle, Tuile* paquet, bool* first_time,Tuile*** grille){
    if ((IsMouseButtonPressed(MOUSE_LEFT_BUTTON) || IsGamepadButtonPressed(0,CROIX)) && *tuile_actuelle != NULL){
        phase = 2 ;
        if (phase == 1)
            *step = 0 ;
    }
    if (*step == 2 && *first_time == true){
        int offset = 0 ;
        while(tour + offset < NB_TUILES_TOTAL){
            *tuile_actuelle = piocher_tuile(paquet, tour + offset) ;
            if(posable(*tuile_actuelle, grille)) break ;
            offset++ ;
        }
        // swap pour mettre la tuile posable à l'index tour
        if(offset > 0){
            Tuile tmp = paquet[tour] ;
            paquet[tour] = paquet[tour + offset] ;
            paquet[tour + offset] = tmp ;
            *tuile_actuelle = piocher_tuile(paquet, tour) ;
        }
        *first_time = false ;

    }
    return phase ;
}

Vector2 BoardToScreen(int x, int y){
    return (Vector2){
        (x - TAILLE_GRILLE / 2) * TAILLE_IMAGE_TUILE + TAILLE_IMAGE_TUILE/2.0f,
        (y - TAILLE_GRILLE / 2) * TAILLE_IMAGE_TUILE + TAILLE_IMAGE_TUILE/2.0f
    } ;
}

Vector2 ScreenToBoard(Vector2 endroit){
    int x = (int)((endroit.x / TAILLE_IMAGE_TUILE) + TAILLE_GRILLE / 2) ;
    int y = (int)((endroit.y / TAILLE_IMAGE_TUILE) + TAILLE_GRILLE / 2) ;
    return (Vector2){x,y} ;
}

void AfficherTuilesPosees(Plateau* board, Texture2D* texture_pack){
    for (int y = 0; y < TAILLE_GRILLE; y++){
        for (int x = 0; x < TAILLE_GRILLE; x++){
                if (board->grille[y][x] != NULL){
                    Vector2 pos = BoardToScreen(x, y) ;
                    AfficherTuileTournee(texture_pack[board->grille[y][x]->id -1],pos,board->grille[y][x]->rota,WHITE) ;
            }
        }
    }
}

void PoserTuile(Tuile* tuile, Plateau* tableau, Vector2 position){
    Vector2 position_tab = ScreenToBoard(position) ;
    tableau->grille[(int)position_tab.y][(int)position_tab.x] = tuile ;
}

void AfficherTuileTournee(Texture2D tex, Vector2 destination, int rota, Color couleur){
    Rectangle source = { 0, 0, tex.width, tex.height };
    Rectangle dest = {destination.x,destination.y,TAILLE_IMAGE_TUILE,TAILLE_IMAGE_TUILE} ;
    Vector2 origin = {TAILLE_IMAGE_TUILE / 2,TAILLE_IMAGE_TUILE / 2} ;

    DrawTexturePro(tex, source, dest, origin, rota, couleur);
}

void AfficherJoueurs(Joueur* joueurs, int nombre_joueurs, int joueur_du_tour, int hauteur, int largeur){
    // Définir la taille des rectangles
    Vector2 taille_rectangle = {largeur * 0.2, hauteur * 0.1} ;

    // Afficher les rectangles et les noms des joueurs
    for (int i = 0; i < nombre_joueurs; i++){
        // Calculer la position des rectangles
        float x_pos = 0 ;
        float y_pos = 0 ;

        // Placement des rectangles en fonction du nombre de joueurs
        if (i == 0) {
            x_pos = largeur * 0.01 ;
            y_pos = hauteur * 0.01 ;
        } else if (i == 1) {
            x_pos = largeur * 0.5 - taille_rectangle.x / 2 ;
            y_pos = hauteur * 0.01;
        } else if (i == 2) {
            x_pos = largeur * 0.99 - taille_rectangle.x ;
            y_pos = hauteur * 0.01;
        } else if (i == 3) {
            x_pos = largeur * 0.01;
            y_pos = hauteur * 0.99 - taille_rectangle.y ;
        } else if (i == 4) {
            x_pos = largeur * 0.99 - taille_rectangle.x ;
            y_pos = hauteur * 0.99 - taille_rectangle.y ;
        }

        if (i == joueur_du_tour)
            DrawRectangle(x_pos - largeur*0.01 ,y_pos - hauteur*0.01 ,taille_rectangle.x + largeur*0.02, taille_rectangle.y + hauteur*0.02, WHITE) ;

        // Dessiner le rectangle avec la couleur LIGHTGREEN
        DrawRectangle(x_pos, y_pos, taille_rectangle.x, taille_rectangle.y, LIGHTGREEN) ;

        // Afficher le nom du joueur dans le coin supérieur gauche du rectangle
        int text_size = hauteur/42 ;  // Taille du texte (25px sur un écran 1080p)
        float text_x = x_pos + largeur/192 ; // 10px sur un écran 1080p
        float text_y = y_pos + hauteur/216 ; // 5px sur un écran 1080p
        DrawText(joueurs[i].nom, text_x, text_y, text_size, BLACK) ;

        // Afficher le score juste en dessous du nom
        char score_text[20] ;
        snprintf(score_text, sizeof(score_text), "Score: %d", joueurs[i].score) ;

        float score_x = x_pos + largeur/192 ;
        float score_y = text_y + text_size + hauteur/216 ;
        DrawText(score_text, score_x, score_y, text_size, BLACK) ;

        // Afficher le nombre de meeples restants juste en dessous du score
        char meeple_text[20] ;
        snprintf(meeple_text, sizeof(score_text), "Meeples restants: %d", joueurs[i].meeples_restants) ;

        float meeple_x = x_pos + largeur/192 ;
        float meeple_y = score_y + text_size + hauteur/216 ;
        DrawText(meeple_text, meeple_x, meeple_y, text_size, BLACK) ;
    }
}

bool autorisation_placer_meeple(Tuile* tuile, Joueur* joueur, Direction cote){

    if (tuile == NULL)
        return false ;

    if (joueur == NULL)
        return false ;

    if (cote < 0 || cote > CENTRE)
        return false ;

    if (joueur->meeples_restants < 1)
        return false ;

    Zone* zone = tuile->zone_cote[cote] ;

    if (zone == NULL)
        return false ;

    if (trouver_racine(zone) == NULL)
        return false ;

    zone = trouver_racine(zone) ;

    for(int i = 0 ; i < 5 ; i++){
        if(zone->meeples[i] > 0)
            return false ;
    }

    return true ;
}

bool PlacerMeeple(Tuile* tuile_placee, Joueur* joueur,Meeple* meeple_a_placer,int char_pressed,int mode_jeu,Vector2 XY){

    Zone* racine = NULL ;

    if (mode_jeu == MANETTE){

        // passer sans poser
        if (IsGamepadButtonPressed(0,SELECT))
            return true ;

        if (IsGamepadButtonPressed(0,DOWN) &&
            autorisation_placer_meeple(tuile_placee, joueur, BAS)){

            meeple_a_placer->position_interne = 'B' ;
            meeple_a_placer->localisation = XY ;
            meeple_a_placer->id_joueur = joueur->id ;

            racine = trouver_racine(tuile_placee->zone_cote[BAS]) ;
            if (racine != NULL){
                racine->meeples[joueur->id]++ ;
                meeple_a_placer->zone = racine ;
            }

            joueur->meeples_restants -- ;
            return true ;
        }

        if (IsGamepadButtonPressed(0,LEFT) &&
            autorisation_placer_meeple(tuile_placee, joueur, GAUCHE)){

            meeple_a_placer->position_interne = 'G' ;
            meeple_a_placer->localisation = XY ;
            meeple_a_placer->id_joueur = joueur->id ;

            racine = trouver_racine(tuile_placee->zone_cote[GAUCHE]) ;
            if (racine != NULL){
                racine->meeples[joueur->id]++ ;
                meeple_a_placer->zone = racine ;
            }

            joueur->meeples_restants -- ;
            return true ;
        }

        if (IsGamepadButtonPressed(0,UP) &&
            autorisation_placer_meeple(tuile_placee, joueur, HAUT)){

            meeple_a_placer->position_interne = 'H' ;
            meeple_a_placer->localisation = XY ;
            meeple_a_placer->id_joueur = joueur->id ;

            racine = trouver_racine(tuile_placee->zone_cote[HAUT]) ;
            if (racine != NULL){
                racine->meeples[joueur->id]++ ;
                meeple_a_placer->zone = racine ;
            }

            joueur->meeples_restants -- ;
            return true ;
        }

        if (IsGamepadButtonPressed(0,RIGHT) &&
            autorisation_placer_meeple(tuile_placee, joueur, DROITE)){

            meeple_a_placer->position_interne = 'D' ;
            meeple_a_placer->localisation = XY ;
            meeple_a_placer->id_joueur = joueur->id ;

            racine = trouver_racine(tuile_placee->zone_cote[DROITE]) ;
            if (racine != NULL){
                racine->meeples[joueur->id]++ ;
                meeple_a_placer->zone = racine ;
            }

            joueur->meeples_restants -- ;
            return true ;
        }

        if (IsGamepadButtonPressed(0,TOUCHE_L3) &&
            autorisation_placer_meeple(tuile_placee, joueur, CENTRE)){

            meeple_a_placer->position_interne = 'C' ;
            meeple_a_placer->localisation = XY ;
            meeple_a_placer->id_joueur = joueur->id ;

            racine = trouver_racine(tuile_placee->zone_cote[CENTRE]) ;
            if (racine != NULL){
                racine->meeples[joueur->id]++ ;
                meeple_a_placer->zone = racine ;
            }

            joueur->meeples_restants -- ;
            return true ;
        }
    }

    else {

        // passer sans poser
        if (IsKeyPressed(KEY_BACKSPACE))
            return true ;

        if ((char_pressed == 'z' || char_pressed == 'Z') &&
            autorisation_placer_meeple(tuile_placee, joueur, HAUT)){

            meeple_a_placer->position_interne = 'H' ;
            meeple_a_placer->localisation = XY ;
            meeple_a_placer->id_joueur = joueur->id ;

            racine = trouver_racine(tuile_placee->zone_cote[HAUT]) ;
            if (racine != NULL){
                racine->meeples[joueur->id]++ ;
                meeple_a_placer->zone = racine ;
            }

            joueur->meeples_restants -- ;
            return true ;
        }

        if ((char_pressed == 'q' || char_pressed == 'Q') &&
            autorisation_placer_meeple(tuile_placee, joueur, GAUCHE)){

            meeple_a_placer->position_interne = 'G' ;
            meeple_a_placer->localisation = XY ;
            meeple_a_placer->id_joueur = joueur->id ;

            racine = trouver_racine(tuile_placee->zone_cote[GAUCHE]) ;
            if (racine != NULL){
                racine->meeples[joueur->id]++ ;
                meeple_a_placer->zone = racine ;
            }

            joueur->meeples_restants -- ;
            return true ;
        }

        if ((char_pressed == 's' || char_pressed == 'S') &&
            autorisation_placer_meeple(tuile_placee, joueur, BAS)){

            meeple_a_placer->position_interne = 'B' ;
            meeple_a_placer->localisation = XY ;
            meeple_a_placer->id_joueur = joueur->id ;

            racine = trouver_racine(tuile_placee->zone_cote[BAS]) ;
            if (racine != NULL){
                racine->meeples[joueur->id]++ ;
                meeple_a_placer->zone = racine ;
            }

            joueur->meeples_restants -- ;
            return true ;
        }

        if ((char_pressed == 'd' || char_pressed == 'D') &&
            autorisation_placer_meeple(tuile_placee, joueur, DROITE)){

            meeple_a_placer->position_interne = 'D' ;
            meeple_a_placer->localisation = XY ;
            meeple_a_placer->id_joueur = joueur->id ;

            racine = trouver_racine(tuile_placee->zone_cote[DROITE]) ;
            if (racine != NULL){
                racine->meeples[joueur->id]++ ;
                meeple_a_placer->zone = racine ;
            }

            joueur->meeples_restants -- ;
            return true ;
        }

        if ((char_pressed == ' ') &&
            autorisation_placer_meeple(tuile_placee, joueur, CENTRE)){

            meeple_a_placer->position_interne = 'C' ;
            meeple_a_placer->localisation = XY ;
            meeple_a_placer->id_joueur = joueur->id ;

            racine = trouver_racine(tuile_placee->zone_cote[CENTRE]) ;
            if (racine != NULL){
                racine->meeples[joueur->id]++ ;
                meeple_a_placer->zone = racine ;
            }

            joueur->meeples_restants -- ;
            return true ;
        }
    }

    return false ;
}

Color AttribuerCouleur(int i){
    Color couleur = RED ;
    if (i == 1) couleur = BLUE ;
    else if (i == 2) couleur = DARKGREEN ;
    else if (i == 3) couleur = ORANGE ;
    else if (i == 4) couleur = WHITE ;
    return couleur ;
}

int AttribuerDirectionX(char direction, float zoom){
    if (direction == 'G') return (-1*(TAILLE_IMAGE_TUILE/5))*zoom ;
    if (direction == 'D') return (TAILLE_IMAGE_TUILE/5)*zoom ;
    return 0 ;
}

int AttribuerDirectionY(char direction, float zoom){
    if (direction == 'H') return (-1*(TAILLE_IMAGE_TUILE/5))*zoom ;
    if (direction == 'B') return (TAILLE_IMAGE_TUILE/5)*zoom ;
    return 0 ;
}

void MeepleDraw(Meeple** tab, int nb_pl, float zoom){
    for(int i = 0; i<nb_pl; i++){
        for (int j = 0; j < 7; j++){
            if (tab[i][j].position_interne != 'Z' && tab[i][j].position_interne != 'z'){
                Vector2 endroit = BoardToScreen(tab[i][j].localisation.x, tab[i][j].localisation.y) ;
                DrawCircle(endroit.x + AttribuerDirectionX(tab[i][j].position_interne, zoom),endroit.y + AttribuerDirectionY(tab[i][j].position_interne, zoom), 5.5*zoom, BLACK) ;
                DrawCircle(endroit.x + AttribuerDirectionX(tab[i][j].position_interne, zoom),endroit.y + AttribuerDirectionY(tab[i][j].position_interne, zoom), 5*zoom, AttribuerCouleur(i)) ;
            }
        }
    }
}

void FinTourZones(Tuile* tuile_actuelle, Joueur* liste_joueurs, int joueur_du_tour,int nb_pl, Meeple cible, Meeple** set_meeples){

    Zone* zones[5] = {
        trouver_racine(tuile_actuelle->zone_cote[HAUT]),
        trouver_racine(tuile_actuelle->zone_cote[BAS]),
        trouver_racine(tuile_actuelle->zone_cote[GAUCHE]),
        trouver_racine(tuile_actuelle->zone_cote[DROITE]),
        trouver_racine(tuile_actuelle->zone_cote[CENTRE])
    } ;

    for(int i = 0 ; i < 5 ; i++){
        if(zones[i] == NULL) continue ;

        bool deja_vue = false ;

        for(int j = 0 ; j < i ; j++){
            if(zones[i] == zones[j]){
                deja_vue = true ;
                break ;
            }
        }

        if(deja_vue) continue ;

        if(cible.position_interne != 'Z'){
            int indice = 0 ;
            for (;indice <7 && set_meeples[joueur_du_tour][indice].position_interne != 'Z'; indice++) ;
                if (zones[i] == cible.zone)
                    set_meeples[joueur_du_tour][indice] = cible ;
        }

        if(zones[i]->bords_ouverts <= 0 && zones[i]->type != TERRAIN_ABBAYE){
            int points = calcul_points(zones[i]) ;
            attribuer_points_et_meeples(zones[i],liste_joueurs,points,set_meeples,nb_pl) ;
        }
    }
}

Joueur DeclarerGagnant(Joueur* liste, int nb_pl){
    Joueur max_score = liste[0] ;
    for (int i = 0 ; i<nb_pl; i++){
        if (liste[i].score > max_score.score)
            max_score = liste[i] ;
    }
    return max_score ;
}

void DrawOutlinedText(const char* txt, int x, int y, int taille, Color couleur){
    DrawText(txt, x-1, y, taille, BLACK) ;
    DrawText(txt, x+1, y, taille, BLACK) ;
    DrawText(txt, x, y-1, taille, BLACK) ;
    DrawText(txt, x, y+1, taille, BLACK) ;
    DrawText(txt, x, y, taille, couleur) ;
}

#define BUTTON_WIDTH 32   // Largeur finale des boutons
#define BUTTON_HEIGHT 32  // Hauteur finale des boutons

#define BUTTON_WIDTH 32
#define BUTTON_HEIGHT 32
#define BUTTON_OFFSET 40  // distance depuis le centre de la tuile

void DrawPhase3(int mode, Vector2 coor, int largeur, float zoom, Tuile* tuile, Joueur* pl, Texture2D* PsButtons){
    if (mode == CLAVIER){
        // Clavier : inchangé
        if (autorisation_placer_meeple(tuile, pl, HAUT))
            DrawOutlinedText("Z", (int)coor.x-6, (int)(coor.y-TAILLE_IMAGE_TUILE/2+15), 20, YELLOW);

        if (autorisation_placer_meeple(tuile, pl, GAUCHE))
            DrawOutlinedText("Q", (int)(coor.x-TAILLE_IMAGE_TUILE/2+15), (int)coor.y-10, 20, YELLOW);

        if (autorisation_placer_meeple(tuile, pl, DROITE))
            DrawOutlinedText("D", (int)(coor.x+TAILLE_IMAGE_TUILE/2-20), (int)coor.y-10, 20, YELLOW);

        if (autorisation_placer_meeple(tuile, pl, BAS))
            DrawOutlinedText("S", (int)coor.x-6, (int)(coor.y+TAILLE_IMAGE_TUILE/2-30), 20, YELLOW);

        if (autorisation_placer_meeple(tuile, pl, CENTRE))
            DrawOutlinedText("esp", (int)coor.x-15, (int)coor.y-10, 18, YELLOW);

        DrawOutlinedText("backspace",(int)(coor.x+TAILLE_IMAGE_TUILE/2+20),(int)coor.y-10,18,YELLOW);
    }
    else {
        // Mode manette : centrage autour du centre de la tuile
        Vector2 center = coor;  // centre de la tuile

        if (autorisation_placer_meeple(tuile, pl, HAUT))
            DrawTexturePro(PsButtons[9],
                           (Rectangle){0,0,PsButtons[9].width, PsButtons[9].height},
                           (Rectangle){center.x, center.y - BUTTON_OFFSET, BUTTON_WIDTH, BUTTON_HEIGHT},
                           (Vector2){BUTTON_WIDTH/2, BUTTON_HEIGHT/2}, 0.0f, WHITE);

        if (autorisation_placer_meeple(tuile, pl, GAUCHE))
            DrawTexturePro(PsButtons[3],
                           (Rectangle){0,0,PsButtons[3].width, PsButtons[3].height},
                           (Rectangle){center.x - BUTTON_OFFSET, center.y, BUTTON_WIDTH, BUTTON_HEIGHT},
                           (Vector2){BUTTON_WIDTH/2, BUTTON_HEIGHT/2}, 0.0f, WHITE);

        if (autorisation_placer_meeple(tuile, pl, DROITE))
            DrawTexturePro(PsButtons[6],
                           (Rectangle){0,0,PsButtons[6].width, PsButtons[6].height},
                           (Rectangle){center.x + BUTTON_OFFSET, center.y, BUTTON_WIDTH, BUTTON_HEIGHT},
                           (Vector2){BUTTON_WIDTH/2, BUTTON_HEIGHT/2}, 0.0f, WHITE);

        if (autorisation_placer_meeple(tuile, pl, BAS))
            DrawTexturePro(PsButtons[1],
                           (Rectangle){0,0,PsButtons[1].width, PsButtons[1].height},
                           (Rectangle){center.x, center.y + BUTTON_OFFSET, BUTTON_WIDTH, BUTTON_HEIGHT},
                           (Vector2){BUTTON_WIDTH/2, BUTTON_HEIGHT/2}, 0.0f, WHITE);

        if (autorisation_placer_meeple(tuile, pl, CENTRE))
            DrawTexturePro(PsButtons[2],  // L3
                           (Rectangle){0,0,PsButtons[2].width, PsButtons[2].height},
                           (Rectangle){center.x, center.y, BUTTON_WIDTH, BUTTON_HEIGHT},
                           (Vector2){BUTTON_WIDTH/2, BUTTON_HEIGHT/2}, 0.0f, WHITE);

        DrawOutlinedText("select", (int)(center.x + BUTTON_OFFSET + 10), (int)center.y-10, 18, YELLOW);
    }
}