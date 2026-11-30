#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "drawfuncs.h"
#include "gamestate.h"

SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;

static SDL_Texture* gfx_title;

static SDL_Texture* spr_player;

static GameState gstate;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv)
{
    SDL_SetAppMetadata("HOMEdRUNk", "1.0", "com.mfg38.homedrunk");

    if(!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL initialization failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if(!SDL_CreateWindowAndRenderer("HOMEdRUNk", 384, 512, 0, &window, &renderer)) {
        SDL_Log("Window/renderer creation failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetDefaultTextureScaleMode(renderer, SDL_SCALEMODE_NEAREST);
    SDL_SetRenderLogicalPresentation(renderer, 384, 512, SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);

    gstate = GS_TITLE;

    gfx_title = LoadGraphic("titlelogo.png");
    spr_player = LoadSprite("plrCar.png");

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if(event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    SDL_SetRenderDrawColor(renderer, 62, 137, 72, 255);

    SDL_RenderClear(renderer);

    DrawGraphic(gfx_title, 64, 32);

    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    SDL_DestroyTexture(gfx_title);
    SDL_DestroyTexture(spr_player);
}

