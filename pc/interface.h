// The windows of our own: the launcher and the options, in the game's style.
#ifndef INTERFACE_H
#define INTERFACE_H

#include "settings.h"

#include <SDL3/SDL.h>

void Interface_Open(SDL_Window *window, SDL_Renderer *renderer);
void Interface_Close();
void Interface_ProcessEvent(const SDL_Event *event);
void Interface_Begin();
void Interface_End(SDL_Renderer *renderer);

// Returns true when the player wants to choose a file.
bool Interface_DrawLauncher(const std::string &message, bool is_dragging);

enum OptionsAnswer { OPTIONS_STAY, OPTIONS_CHANGED, OPTIONS_CLOSE, OPTIONS_QUIT };
OptionsAnswer Interface_DrawOptions(PlayerSettings *settings);

// A short note at the bottom of the screen.
void Interface_DrawNote(const char *text, float opacity);

#endif
