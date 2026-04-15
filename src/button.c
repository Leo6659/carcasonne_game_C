#include "button.h"

button create_button(char* audio, char* img, float x, float y){
    button a ;
    a.fx = LoadSound(audio) ;   // Load button sound
    a.tex = LoadTexture(img) ; // Load button texture

    // Define frame rectangle for drawing
        a.f.h = (float)a.tex.height/NUM_FRAMES ; //a.frame.height
        Rectangle tmp = { 0, 0, (float)a.tex.width, a.f.h } ; // cuz we can't put raw values except in creation of variable
        a.f.rec = tmp ; // position for the image

    // Define button bounds on screen
        Rectangle tmp2 = { x, y, (float)a.tex.width, a.f.h } ; // cuz we can't put raw values except in creation of variable
        a.f.b = tmp2 ; // position for the screen
    
    // Set button state
        a.state = 0 ;           // Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
        a.action = false ;      // Button action should be activated

    return a ;
}

void Check_Button_State(button* bt, Vector2 mouse){
        if (CheckCollisionPointRec(mouse, bt->f.b)) {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) bt->state = 2 ;
            else bt->state = 1 ;

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)||IsGamepadButtonPressed(0,6) || IsGamepadButtonPressed(0,7)) bt->action = true ;
        }
        else bt->state = 0 ;

        if (bt->action) {
            PlaySound(bt->fx);
        }

        // Calculate button frame rectangle to draw depending on button state
        bt->f.rec.y = bt->state*bt->f.h ;
}

bool Check_All_Button_State(button* tab, int n){
    for (int i = 0; i<n; i++) 
        if (tab[i].action) return false ;
    return true ;
}
