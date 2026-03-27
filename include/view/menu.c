#include "menu.h"

typedef enum {acceuil, jeu, parametres} state ;

bool PlayPauseMusic(Music musique, bool pause){
    if (IsKeyPressed(KEY_GRAVE)){
        if (pause)
            ResumeMusicStream(musique) ;
        else
            PauseMusicStream(musique) ;
        pause =!pause ;      
    }
    return pause ;
}