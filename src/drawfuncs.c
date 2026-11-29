#include <SDL3/SDL_render.h>
#include <stdio.h>
#include <SDL3/SDL.h>

#include "drawfuncs.h"

extern SDL_Renderer *renderer;

SDL_Texture* LoadGraphic(const char *src_img)
{
    const char* src_dir = "assets/gfx/";

    char filepath[512];
    snprintf(filepath, sizeof(filepath), "%s%s", src_dir, src_img);

    SDL_Surface* surf = SDL_LoadSurface(filepath);
    if(!surf) {
        SDL_Log("Graphic %s failed to load: %s", filepath, SDL_GetError());
        return NULL;
    }

    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_DestroySurface(surf);

    if(!tex) {
        SDL_Log("Texture creation from %s failed: %s", filepath, SDL_GetError());
        return NULL;
    }

    return tex;
}


SDL_Texture* LoadSprite(const char *src_img)
{
    const char* src_dir = "assets/sprites/";

    char filepath[512];
    snprintf(filepath, sizeof(filepath), "%s%s", src_dir, src_img);

    SDL_Surface* surf = SDL_LoadSurface(filepath);
    if(!surf) {
        SDL_Log("Graphic %s failed to load: %s", filepath, SDL_GetError());
        return NULL;
    }

    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_DestroySurface(surf);

    if(!tex) {
        SDL_Log("Texture creation from %s failed: %s", filepath, SDL_GetError());
        return NULL;
    }

    return tex;
}

void DrawGraphic(SDL_Texture *graphic, int x, int y)
{
    if(!graphic) return;

    float w, h;
    SDL_GetTextureSize(graphic, &w, &h);

    SDL_FRect dest = {
        .x = x,
        .y = y,
        .w = w * DRAWSCALE,
        .h = h * DRAWSCALE
    };
    SDL_RenderTexture(renderer, graphic, NULL, &dest);
}

void DrawSprite(SDL_Texture *sprite, int x, int y)
{
    if(!sprite) return;

    float w, h;
    SDL_GetTextureSize(sprite, &w, &h);

    SDL_FRect dest = {
        .x = x,
        .y = y,
        .w = w * DRAWSCALE,
        .h = h * DRAWSCALE
    };
    SDL_RenderTexture(renderer, sprite, NULL, &dest);
}

