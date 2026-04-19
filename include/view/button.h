#ifndef NUM_FRAMES
#define NUM_FRAMES  3
#endif
#ifndef BUTTON
#define BUTTON

#include "raylib.h"
#include "view/button_struct.h"

button create_button(char* audio, char* img, float x, float y);
void Check_Button_State(button* bt, Vector2 mouse);
bool Check_All_Button_State(button* tab, int n);

#endif
