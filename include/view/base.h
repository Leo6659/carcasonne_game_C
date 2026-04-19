#ifndef BASE
#define BASE

#include "raylib.h"
#include "view/button.h"

void init_app(char* name, int w, int h, int fps);

void Close_button(button bt);
void Close();
bool AltF4();

#endif