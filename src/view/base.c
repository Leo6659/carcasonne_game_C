#include "view/base.h"

void init_app(char* name, int w, int h, int fps){
    InitWindow(w, h, name) ;
    InitAudioDevice() ;      // Initialize audio device
    SetTargetFPS(fps) ;
}

void Close_button(button bt) {
    UnloadTexture(bt.tex);
    UnloadSound(bt.fx);
}

void Close(){
    CloseAudioDevice();
    CloseWindow();
}