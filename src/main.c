#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "drawfuncs.h"
#include "gamestate.h"
#include "setup.h"

SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;

static SDL_Texture* gfx_title;
static SDL_Texture* gfx_swaybar;
static SDL_Texture* gfx_swayindic;

static SDL_Texture* spr_player;
static SDL_Texture* spr_road;

static GameState gstate;

static int scroll;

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
    gfx_swaybar = LoadGraphic("swaybar.png");
    gfx_swayindic = LoadGraphic("swayindicator.png");

    spr_player = LoadSprite("plrCar.png");
    spr_road = LoadSprite("road.png");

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

    for(int i = 0; i < 5; i++) {
        DrawSprite(spr_road, 64, -128 + scroll + (128 * i));
    }

    if(gstate == GS_TITLE) {
        DrawGraphic(gfx_title, 64, 32);
    }

    DrawSprite(spr_player, 176, 384);

    SDL_RenderPresent(renderer);

    if(gstate != GS_LOSE || gstate != GS_WIN) {
        scroll = (scroll + SCROLLSPEED) % 128;
    }

    SDL_Delay(16);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    SDL_DestroyTexture(gfx_title);
    SDL_DestroyTexture(gfx_swaybar);
    SDL_DestroyTexture(gfx_swayindic);

    SDL_DestroyTexture(spr_player);
    SDL_DestroyTexture(spr_road);
}

