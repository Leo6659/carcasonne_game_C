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
#include "raylib.h"

typedef enum {homeMenu = 0, playOptions, game} ecran ;

int main(){

    // Initialisation de la base de l'application
        init_app("Carcassonne", 0, 0, 60) ; // démarre en plein écran
        srand(time(NULL)) ;
        SetMouseCursor(MOUSE_CURSOR_ARROW) ;
        int frame_num ;

        int hauteur = GetScreenHeight() ;
        int largeur = GetScreenWidth() ;

        bool pause = false ;

        Vector2 souris ;

        ecran screen = homeMenu ;

    // Initialisation de l'écran d'acceuil
        ecran_acceuil HomeScreen = CreerEcranAcceuil(largeur, hauteur) ;
    
    // Initialisation des Variables nécessaires pour la séléction des joueurs
        ecran_select SelectScreen = CreerEcranSelect(largeur, hauteur) ;
        int error = 0 ;

    // Initialisation des Joueurs
        char* joueurs[5];
        for (int i = 0; i < 5; i++) {
            joueurs[i] = malloc(18) ;
            sprintf(joueurs[i], "joueur %d", i+1) ;
        }
    
    // Initialisation de l'écran de jeu
        Camera2D camera = { 0 } ;
        camera.offset = (Vector2){ largeur/2.0f, hauteur/2.0f } ; // Initialise la Camera au milieu
        camera.target = (Vector2){ TAILLE_IMAGE_TUILE/2, TAILLE_IMAGE_TUILE/2 } ;
        camera.rotation = 0.0f ;
        camera.zoom = 2.0f ;

        Tuile* paquet = (Tuile*)malloc(NB_TUILES_TOTAL*sizeof(Tuile)) ; // initialisation pioche
        parser_charger_tuiles_csv("data/tuiles_base_simplifiees.csv",paquet) ;

        Texture2D* texture_pack = InitImagesTuiles() ;

        Plateau* board = init_plateau() ;

        board->grille[TAILLE_GRILLE / 2][TAILLE_GRILLE / 2] = piocher_tuile(&paquet) ; // Set la tuile de départ qui est en 1er dans le .csv
        Tuile* tuile_actuelle ;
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

    while(!WindowShouldClose()){
        souris = GetMousePosition() ;
        int key = GetCharPressed() ; //Gère la saisie au clavier de tout le code

//Controller
        switch (screen) {
            case homeMenu:
                UpdateMusicStream(HomeScreen.OST) ;
                pause = PlayPauseMusic(HomeScreen.OST, pause) ;
                screen = (ecran)CheckAcceuil(&HomeScreen) ;
                break;
            
            case playOptions:
                UpdateMusicStream(SelectScreen.OST) ;
                pause = PlayPauseMusic(SelectScreen.OST, pause) ;
                screen = (ecran)Entrer_Joueurs(&SelectScreen, joueurs, &error, key, souris) ;
                break;
            
            case game:
                if (phase == 1){
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
                        phase = 2 ;
                        if (phase == 1)
                            step = 0 ;
                    }
                    else if (step == 2 && first_time == true){
                        tuile_actuelle = piocher_tuile(&paquet) ;
                        first_time = false ;
                    }
                }
                else if (phase == 2){
                    CameraControls(&camera,key,hauteur,largeur) ;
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
                break;

            case game :
                ClearBackground(BROWN) ;
                // phase 1 (pioche)
                if (phase == 1){
                    step = DrawPhase1(step,&etape_melange,t,largeur,hauteur,&first_time,tuile_actuelle,texture_pack,verso) ;
                }
                if (phase == 2){
                    // Lance la caméra
                    BeginMode2D(camera) ;
                        Vector2 souris_monde = GetScreenToWorld2D(souris, camera) ;

                        wait++ ;

                        AfficherTuilesPosees(board, texture_pack) ;

                        if (key == 'r' || key == 'R')
                            tuile_pivoter_horaire(tuile_actuelle) ;

                        Vector2 case_board = ScreenToBoard(souris_monde) ;
                        Vector2 pos = BoardToScreen(case_board.x, case_board.y) ;

                        AfficherTuileTournee(texture_pack[tuile_actuelle->id-1],pos,tuile_actuelle->rota,TRANSPARENT) ;
                        
                        if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && wait >= 5){
                            PoserTuile(tuile_actuelle,board,souris_monde) ;
                            wait = 0 ;
                            step = 1 ;
                            phase = 1 ;
                        }

                    EndMode2D() ;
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