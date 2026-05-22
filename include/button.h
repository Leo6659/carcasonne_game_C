#ifndef BUTTON
#define BUTTON

#define NUM_FRAMES  3

#include "raylib.h"
#include "button_struct.h"

button create_button(char* audio, char* img, float x, float y);
void Check_Button_State(button* bt, Vector2 mouse);
bool Check_All_Button_State(button* tab, int n);
// Charge les textures pour afficher les boutons Playstation
Texture2D* InitPsButtonsTexture() ;

#endif
