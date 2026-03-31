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

    bool pause = false ;

    ecran screen = homeMenu ;

    while(!WindowShouldClose()){

        switch (screen)
        {
        case homeMenu:
            UpdateMusicStream(HomeScreen.OST) ;
            pause = PlayPauseMusic(HomeScreen.OST, pause) ;
            break;
        
        case playOptions:
            UpdateMusicStream(SelectScreen.OST) ;
        
        default:
            break;
        }

        Vector2 souris = GetMousePosition() ;

        BeginDrawing() ;
        
        switch (screen){
        case homeMenu:
            DessinerEcranAcceuil(&HomeScreen, souris) ;
            break;
        
        case playOptions:
            ClearBackground(WHITE) ;
            GererJoueurs(&SelectScreen,souris,frame_num) ;
            

        default:
            break;
        }

            DrawFPS(10, 10) ;
        EndDrawing() ;

        if (screen == homeMenu) screen = (ecran)CheckAcceuil(&HomeScreen) ;
        frame_num = (frame_num+1)%60 ;
    }

    //UnloadMusicStream(ost) ;
    Close() ;
}