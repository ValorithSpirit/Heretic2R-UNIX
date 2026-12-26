#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    float touch_x;
    float touch_y;
    bool has_touch;
} TouchDemoState;

static TouchDemoState state;

static void DestroyDemo(void)
{
    if (state.renderer != NULL) {
        SDL_DestroyRenderer(state.renderer);
        state.renderer = NULL;
    }
    if (state.window != NULL) {
        SDL_DestroyWindow(state.window);
        state.window = NULL;
    }
    SDL_Quit();
}

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    *appstate = &state;
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_SetAppMetadata("Heretic2R SDL3 touch test", "0.2", "io.github.m0rb.heretic2r");
    state.window = SDL_CreateWindow("SDL3 touch test", 1280, 720, SDL_WINDOW_FULLSCREEN);
    if (state.window == NULL) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        DestroyDemo();
        return SDL_APP_FAILURE;
    }

    state.renderer = SDL_CreateRenderer(state.window, NULL);
    if (state.renderer == NULL) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        DestroyDemo();
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    TouchDemoState *demo = appstate;

    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }

    if (event->type == SDL_EVENT_FINGER_DOWN ||
        event->type == SDL_EVENT_FINGER_MOTION ||
        event->type == SDL_EVENT_FINGER_UP) {
        demo->touch_x = event->tfinger.x;
        demo->touch_y = event->tfinger.y;
        demo->has_touch = true;
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    TouchDemoState *demo = appstate;
    int width;
    int height;

    if (!SDL_GetRenderOutputSize(demo->renderer, &width, &height)) {
        SDL_Log("SDL_GetRenderOutputSize failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_SetRenderDrawColor(demo->renderer, 12, 18, 30, 255);
    SDL_RenderClear(demo->renderer);

    if (demo->has_touch) {
        const float x = demo->touch_x * width;
        const float y = demo->touch_y * height;
        const SDL_FRect vertical = { x - 2.0f, y - 28.0f, 4.0f, 56.0f };
        const SDL_FRect horizontal = { x - 28.0f, y - 2.0f, 56.0f, 4.0f };

        SDL_SetRenderDrawColor(demo->renderer, 80, 255, 160, 255);
        SDL_RenderFillRect(demo->renderer, &vertical);
        SDL_RenderFillRect(demo->renderer, &horizontal);
    }

    SDL_RenderPresent(demo->renderer);
    SDL_Delay(16);
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    (void)appstate;
    (void)result;
    DestroyDemo();
}
