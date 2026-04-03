#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game_structures.h"
#include "tuile_parseur.h"
#include "tuile_operations.h"
#include "tuile_validation.h"
#include "./view/base.h"
#include "./view/menu.h"
#include "./view/acceuil.h"
#include "./view/ecran_selection.h"
#include "./view/text.h"
#include "raylib.h"

typedef enum {homeMenu = 0, playOptions, game} ecran ;

int main(){
    SetConfigFlags(FLAG_VSYNC_HINT) ; // Rend l'ost moins laggy

    init_app("Carcassonne", 0, 0, 60) ; // démarre en plein écran
    SetMouseCursor(MOUSE_CURSOR_ARROW) ;
    int frame_num ;

    int hauteur = GetScreenHeight() ;
    int largeur = GetScreenWidth() ;

    ecran_acceuil HomeScreen = CreerEcranAcceuil(largeur, hauteur) ;
    ecran_select SelectScreen = CreerEcranSelect(largeur, hauteur) ;

    char* joueurs[5];
    for (int i = 0; i < 5; i++) {
        joueurs[i] = malloc(18) ;
        sprintf(joueurs[i], "joueur %d", i+1) ;
    }

    int error = 0 ;

    bool pause = false ;

    ecran screen = homeMenu ;

    Vector2 souris ;

    while(!WindowShouldClose()){
        souris = GetMousePosition() ;
        int key = GetCharPressed() ; //Gère la saisie au clavier de tout le code

        switch (screen) {
            case homeMenu:
                UpdateMusicStream(HomeScreen.OST) ;
                pause = PlayPauseMusic(HomeScreen.OST, pause) ;
                break;
            
            case playOptions:
                UpdateMusicStream(SelectScreen.OST) ;
                screen = Entrer_Joueurs(SelectScreen, joueurs, &error, key, souris) ;
                break;
            
            default:
                break;
        }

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

            default:
                break;
        }

            DrawFPS(10, 10) ;
        EndDrawing() ;

        if (screen == homeMenu) screen = (ecran)CheckAcceuil(&HomeScreen) ;
        frame_num = (frame_num+1)%60 ;
    }

    UnloadMusicStream(HomeScreen.OST) ;
    UnloadMusicStream(SelectScreen.OST) ;
    Close() ;
}