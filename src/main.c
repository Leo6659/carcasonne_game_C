#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "tuile_parseur.h"
#include "tuile_operations.h"
#include "tuile_validation.h"
#include "base.h"
#include "acceuil.h"
#include "ecran_selection.h"
#include "text.h"
#include "ecran_jeu.h"
#include "manette.h"
#include "raylib.h"
#include "sriraman.h"
#include "zone.h"
#include "meeple.h"

typedef enum {homeMenu = 0, playOptions, game} ecran ;

int main(){

    // Initialisation de la base de l'application
        init_app("Carcassonne", 0,0, 60) ; // démarre en plein écran
        srand(time(NULL)) ;
        SetMouseCursor(MOUSE_CURSOR_ARROW) ;
        int frame_num = 0 ;

        int hauteur = GetScreenHeight() ;
        int largeur = GetScreenWidth() ;

        bool pause = false ;

        Vector2 souris = {0,0} ;
        Vector2 case_board = {0,0} ;
        Vector2 pos = {0,0} ;

        ecran screen = homeMenu ;

    // Initialisation de l'écran d'acceuil
        ecran_acceuil HomeScreen = CreerEcranAcceuil(largeur, hauteur) ;

    // Initialisation des Variables nécessaires pour la séléction des joueurs
        ecran_select SelectScreen = CreerEcranSelect(largeur, hauteur) ;
        int error = 0 ;
        int tmp = 2 ;

    // Initialisation des Joueurs
        char* joueurs[5];
        for (int i = 0; i < 5; i++) {
            joueurs[i] = malloc(18) ;
            sprintf(joueurs[i], "joueur %d", i+1) ;
        }
        bool joueurs_initialises = false ;
        Joueur* liste_joueurs = NULL ;

    // Initialisation de l'écran Secret
        int konami = 0 ;
        int selection = rand()%11 ;

    // Initialisation de l'écran de jeu
        Camera2D camera = { 0 } ;
        camera.offset = (Vector2){ largeur/2.0f, hauteur/2.0f } ; // Initialise la Camera au milieu
        camera.target = (Vector2){ TAILLE_IMAGE_TUILE/2, TAILLE_IMAGE_TUILE/2 } ;
        camera.rotation = 0.0f ;
        camera.zoom = 2.0f ;

        int tour = 1 ;
        int joueur_du_tour = 0 ;

        Vector2 souris_monde = (Vector2){0,0} ;

        Tuile* paquet = (Tuile*)malloc(NB_TUILES_TOTAL*sizeof(Tuile)) ; // initialisation pioche
        parser_charger_tuiles_csv("data/tuiles_base_simplifiees.csv",paquet) ;

        Texture2D* texture_pack = InitImagesTuiles() ;

        Plateau* board = init_plateau() ;

        board->grille[TAILLE_GRILLE / 2][TAILLE_GRILLE / 2] = piocher_tuile(paquet, 0) ; // Set la tuile de départ qui est en 1er dans le .csv
        int id_zone_meeple = 0 ;
        zone_interne_tuile(board->grille[TAILLE_GRILLE / 2][TAILLE_GRILLE / 2]) ; // init la zone de la tuile de départ
        Tuile* tuile_actuelle = NULL ;
        tuile_melanger_tableau(paquet) ;

        //Création des Variables nécessaires pour l'animation de mélange des tuiles
            Image t_verso = LoadImage("data/images/tuiles/Back.png") ;
            Texture2D verso = LoadTextureFromImage(t_verso) ;
            float t[4] = {0,0,0,0} ;
            int etape_melange = 0 ;
            int step = 0 ; // step reset l'animation de mélange
            bool first_time = true ;

        // Initialisation des phases d'un tour :
            int phase = 1 ; // Phase 1 : Pioche, Phase 2 : Poser Tuile
        // Création des variables nécessaires pour rendre la Phase 2 du tour jouable :
            int wait = 0 ;
        // Création du tableau de meepples
            Meeple** set_meeples = InitTabloMeeple() ;
            Meeple cible = {0} ;

    // Manette
        manette controller = InitGamepad() ;
        int mode = CLAVIER ;

        int initialise = 0 ;
        int X_pose = 0 ;
        int Y_pose = 0 ;

    ListeAbbayes liste_abbayes ;
    initialiser_liste_abbayes(&liste_abbayes);
    while(!WindowShouldClose()){
        mode = SwitchClavierManette(mode) ;
        AdaptCursor(mode) ;

        if (mode == CLAVIER)
            souris = GetMousePosition() ;
        int key = GetCharPressed() ; // Gère la saisie au clavier de tout le code

//Controller
        switch (screen) {
            case homeMenu:
                UpdateMusicStream(HomeScreen.OST) ;
                pause = PlayPauseMusic(HomeScreen.OST, pause) ;
                screen = (ecran)CheckAcceuil(&HomeScreen) ;
                if (mode == MANETTE)
                    CheckAcceuilManette(&souris, largeur, hauteur) ;

                break;

            case playOptions:
                if (mode == MANETTE)
                    tmp = GererJoueursManette(&SelectScreen,tmp) ;
                UpdateMusicStream(SelectScreen.OST) ;
                pause = PlayPauseMusic(SelectScreen.OST, pause) ;
                if (mode == CLAVIER)
                    screen = (ecran)EntrerJoueurs(&SelectScreen, joueurs, &error, key, souris) ;
                else screen = (ecran)EntrerJoueursManette(&SelectScreen, konami) ;
                break;

            case game:
                joueur_du_tour = (tour-1) % SelectScreen.nb_pl ;

                if (!joueurs_initialises){
                    liste_joueurs = init_joueurs(joueurs, SelectScreen.nb_pl) ;
                    joueurs_initialises = true ;
                }

                if (phase == 1){
                    phase = GererPhase1(phase,&step,tour,&tuile_actuelle,paquet,&first_time) ;
                }

                else if (phase == 2){
                    if (mode == MANETTE)
                            CameraControlsManette(&camera,controller,hauteur,largeur) ;
                    else
                        CameraControls(&camera,key,hauteur,largeur) ;

                    if ((mode == CLAVIER && (key == 'r' || key == 'R')) ||
                        (mode == MANETTE && IsGamepadButtonPressed(0,TOUCHE_L3)))
                            tuile_pivoter_horaire(tuile_actuelle) ;

                    Vector2 case_board = ScreenToBoard(souris_monde) ; // Renvoie l'endroit pointé par la souris vers une case de tableau
                    if((IsMouseButtonPressed(MOUSE_LEFT_BUTTON)
                        || IsGamepadButtonPressed(0,CROIX) || IsGamepadButtonPressed(0,ROND)) &&
                        validation_placement_autorise(board->grille, tuile_actuelle, case_board.x, case_board.y) && wait >= 5){
                            PoserTuile(tuile_actuelle,board,souris_monde) ;
                            wait = 0 ;
                            X_pose = case_board.x ;
                            Y_pose = case_board.y ;
                            phase = 3 ;
                        }
                }
                else if (phase == 3){
                    if (!initialise){
                        zone_interne_tuile(tuile_actuelle) ;
                        initialise = true ;
// debug : pour l'instant on dirait qu'il y a que les blasons comme pb
for(int i = 0; i < 4; i++){
    printf("cote[%d] = %d\n", i, tuile_actuelle->cotes[i]);
}
printf("HAUT :%d\n", tuile_actuelle->zone_cote[HAUT]->type) ;
printf("BAS :%d\n", tuile_actuelle->zone_cote[BAS]->type) ;
printf("GAUCHE :%d\n", tuile_actuelle->zone_cote[GAUCHE]->type) ;
printf("DROITE :%d\n\n", tuile_actuelle->zone_cote[DROITE]->type) ;
printf("MILIEU :%d\n\n", tuile_actuelle->zone_cote[CENTRE]->type) ;
                    }

                    if (X_pose > 0 && board->grille[Y_pose][X_pose - 1] != NULL){
                        fusion_zones(
                            tuile_actuelle->zone_cote[GAUCHE],
                            board->grille[Y_pose][X_pose - 1]->zone_cote[DROITE]
                        ) ;
                    }

                    if (X_pose < TAILLE_GRILLE - 1 &&
                        board->grille[Y_pose][X_pose + 1] != NULL){
                        fusion_zones(
                            tuile_actuelle->zone_cote[DROITE],
                            board->grille[Y_pose][X_pose + 1]->zone_cote[GAUCHE]
                        ) ;
                    }

                    if (Y_pose > 0 &&
                        board->grille[Y_pose - 1][X_pose] != NULL)
                    {
                        fusion_zones(
                            tuile_actuelle->zone_cote[HAUT],
                            board->grille[Y_pose - 1][X_pose]->zone_cote[BAS]
                        ) ;
                    }

                    if (Y_pose < TAILLE_GRILLE - 1 &&
                        board->grille[Y_pose + 1][X_pose] != NULL)
                    {
                        fusion_zones(
                            tuile_actuelle->zone_cote[BAS],
                            board->grille[Y_pose + 1][X_pose]->zone_cote[HAUT]
                        ) ;
                    }

                    Vector2 Localisation = (Vector2){X_pose, Y_pose} ;
                    cible = InitMeeple(Localisation, 'Z', joueur_du_tour, tuile_actuelle->zone_cote[CENTRE]) ;

                    if (PlacerMeeple(tuile_actuelle,(Joueur*)(liste_joueurs+joueur_du_tour), &cible ,key ,mode, Localisation)){

                        FinTourZones(tuile_actuelle,liste_joueurs,joueur_du_tour,SelectScreen.nb_pl,cible,set_meeples) ;

for (int i = 0; i<5; i++){ // debug
    printf("joueur %d :", i+1) ;
    for (int j = 0; j<7; j++){
        printf("%c ", set_meeples[i][j].position_interne) ;
    }
    printf("\n") ;
}

                        if (tuile_actuelle->zone_cote[CENTRE]->type == TERRAIN_ABBAYE &&
                            tuile_actuelle->zone_cote[CENTRE]->meeples[joueur_du_tour] > 0) {

                            abbaye_pose(&liste_abbayes, X_pose, Y_pose, tuile_actuelle->zone_cote[CENTRE], cible, set_meeples, 6 - liste_joueurs[joueur_du_tour].meeples_restants,joueur_du_tour);
                        }
                        else{

                        }
                        attribuer_points_abbaye(&liste_abbayes, board->grille, liste_joueurs,set_meeples, SelectScreen.nb_pl);
                        wait = 0 ;
                        step = 1 ;
                        phase = 1 ;
                        tour ++ ;
                        initialise = false ;
                        tuile_actuelle = NULL ;
                    }
                }

            default:
                break;
        }

//View
        BeginDrawing() ;

        switch (screen){
            case homeMenu:
                DessinerEcranAcceuil(&HomeScreen, souris) ;
                break;

            case playOptions:
                GererJoueurs(&SelectScreen,souris,frame_num,key) ;
                EntrerJoueurs_Draw(&SelectScreen,joueurs, error, frame_num, souris) ;

                if (KonamiCode(&konami))
                    EcranSecret(selection) ;
                break ;

            case game :
                ClearBackground(BROWN) ;
                // phase 1 (pioche)
                if (phase == 1){
                    step = DrawPhase1(step,&etape_melange,t,largeur,hauteur,&first_time,tuile_actuelle,texture_pack,verso) ;
                }
                if (phase >= 2){
                    if (mode == MANETTE)
                        UpdateManette(&controller) ;
                    if (tour < NB_TUILES_TOTAL){
                        // Lance la caméra
                        BeginMode2D(camera) ;

                        if (mode == CLAVIER) souris_monde = GetScreenToWorld2D(souris, camera) ;
                        if (mode == MANETTE){
                            if (IsGamepadButtonPressed(0,HAUT))
                                souris_monde = BoardToScreen(ScreenToBoard(souris_monde).x, ScreenToBoard(souris_monde).y-1) ;
                            if (IsGamepadButtonPressed(0,BAS))
                                souris_monde = BoardToScreen(ScreenToBoard(souris_monde).x, ScreenToBoard(souris_monde).y+1) ;
                            if (IsGamepadButtonPressed(0,GAUCHE))
                                souris_monde = BoardToScreen(ScreenToBoard(souris_monde).x-1, ScreenToBoard(souris_monde).y) ;
                            if (IsGamepadButtonPressed(0,DROITE))
                                souris_monde = BoardToScreen(ScreenToBoard(souris_monde).x+1, ScreenToBoard(souris_monde).y) ;
                        }

                        wait++ ;

                        AfficherTuilesPosees(board, texture_pack) ;
                        MeepleDraw(set_meeples, SelectScreen.nb_pl, camera.zoom) ;

                        case_board = ScreenToBoard(souris_monde) ; // Renvoie l'endroit pointé par la souris vers une case de tableau
                        pos = BoardToScreen(case_board.x, case_board.y) ;

                        // Affiche la tuile là où elle serait dans le tableau
                            // Transparent si c'est possible
                            if (phase == 2){
                                if (validation_placement_autorise(board->grille,tuile_actuelle,case_board.x,case_board.y))
                                    AfficherTuileTournee(texture_pack[tuile_actuelle->id-1],pos,tuile_actuelle->rota,TRANSPARENT) ;
                                // Transparent-Rouge sinon
                                else
                                AfficherTuileTournee(texture_pack[tuile_actuelle->id-1],pos,tuile_actuelle->rota,RED_TRANSPARENT) ;
                            }
                            EndMode2D() ;

                            AfficherJoueurs(liste_joueurs,SelectScreen.nb_pl,joueur_du_tour,hauteur,largeur) ;
                    }
                    else {
                        char txt[200] ;
                        sprintf(txt, "Partie Terminée\n%s a gagné !", DeclarerGagnant(liste_joueurs, SelectScreen.nb_pl).nom) ;
                        DrawText(txt, largeur*0.05, hauteur*0.05 ,60,BLACK) ;
                    }
                }


            break ;

            default:
                break;
        }

        DrawFPS(10, 10) ;
        EndDrawing() ;

        frame_num = (frame_num+1)%60 ;
    }

    UnloadMusicStream(HomeScreen.OST) ;
    UnloadMusicStream(SelectScreen.OST) ;
    CloseImagesTuiles(texture_pack,24) ;
    Close() ;
}