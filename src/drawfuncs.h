#ifndef DRAWFUNCS_H
#define DRAWFUNCS_H

#include <SDL3/SDL_render.h>

#define DRAWSCALE 2.0f

SDL_Texture* LoadGraphic(const char* src_img);
SDL_Texture* LoadSprite(const char* src_img);

void DrawGraphic(SDL_Texture *graphic, int x, int y);
void DrawSprite(SDL_Texture *sprite, int x, int y);

#endif
