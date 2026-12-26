#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_atomic.h>
#include <SDL3/SDL_main.h>

#define MAX_TOUCH_FINGERS 10

typedef struct {
    SDL_FingerID finger_id;
    float x;
    float y;
    bool active;
} TouchPoint;

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_AtomicInt foreground;
    bool lifecycle_watch_added;
    TouchPoint touches[MAX_TOUCH_FINGERS];
} TouchDemoState;

static TouchDemoState state;
static const Uint8 touch_colors[MAX_TOUCH_FINGERS][3] = {
    { 80, 255, 160 },
    { 255, 96, 96 },
    { 96, 160, 255 },
    { 255, 220, 80 },
    { 220, 100, 255 },
    { 80, 240, 255 },
    { 255, 150, 60 },
    { 140, 255, 80 },
    { 255, 100, 180 },
    { 180, 180, 255 }
};

static bool SDLCALL WatchLifecycleEvents(void *userdata, SDL_Event *event)
{
    TouchDemoState *demo = userdata;

    if (event->type == SDL_EVENT_WILL_ENTER_BACKGROUND) {
        SDL_SetAtomicInt(&demo->foreground, 0);
    } else if (event->type == SDL_EVENT_DID_ENTER_FOREGROUND) {
        SDL_SetAtomicInt(&demo->foreground, 1);
    }

    return true;
}

static TouchPoint *FindTouch(TouchDemoState *demo, SDL_FingerID finger_id)
{
    for (int i = 0; i < MAX_TOUCH_FINGERS; ++i) {
        if (demo->touches[i].active && demo->touches[i].finger_id == finger_id) {
            return &demo->touches[i];
        }
    }
    return NULL;
}

static TouchPoint *AddTouch(TouchDemoState *demo, SDL_FingerID finger_id)
{
    TouchPoint *touch = FindTouch(demo, finger_id);
    if (touch != NULL) {
        return touch;
    }

    for (int i = 0; i < MAX_TOUCH_FINGERS; ++i) {
        if (!demo->touches[i].active) {
            demo->touches[i].finger_id = finger_id;
            demo->touches[i].active = true;
            return &demo->touches[i];
        }
    }
    return NULL;
}

static void DestroyDemo(void)
{
    if (state.lifecycle_watch_added) {
        SDL_RemoveEventWatch(WatchLifecycleEvents, &state);
        state.lifecycle_watch_added = false;
    }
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

    SDL_SetAtomicInt(&state.foreground, 1);
    if (!SDL_AddEventWatch(WatchLifecycleEvents, &state)) {
        SDL_Log("SDL_AddEventWatch failed: %s", SDL_GetError());
        DestroyDemo();
        return SDL_APP_FAILURE;
    }
    state.lifecycle_watch_added = true;

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    TouchDemoState *demo = appstate;

    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }

    if (event->type == SDL_EVENT_FINGER_DOWN) {
        TouchPoint *touch = AddTouch(demo, event->tfinger.fingerID);
        if (touch != NULL) {
            touch->x = event->tfinger.x;
            touch->y = event->tfinger.y;
        }
    } else if (event->type == SDL_EVENT_FINGER_MOTION) {
        TouchPoint *touch = FindTouch(demo, event->tfinger.fingerID);
        if (touch != NULL) {
            touch->x = event->tfinger.x;
            touch->y = event->tfinger.y;
        }
    } else if (event->type == SDL_EVENT_FINGER_UP ||
               event->type == SDL_EVENT_FINGER_CANCELED) {
        TouchPoint *touch = FindTouch(demo, event->tfinger.fingerID);
        if (touch != NULL) {
            touch->active = false;
        }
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

    for (int i = 0; i < MAX_TOUCH_FINGERS; ++i) {
        if (!demo->touches[i].active) {
            continue;
        }

        const float x = demo->touches[i].x * width;
        const float y = demo->touches[i].y * height;
        const SDL_FRect vertical = { x - 2.0f, y - 28.0f, 4.0f, 56.0f };
        const SDL_FRect horizontal = { x - 28.0f, y - 2.0f, 56.0f, 4.0f };

        SDL_SetRenderDrawColor(demo->renderer, touch_colors[i][0],
                               touch_colors[i][1], touch_colors[i][2], 255);
        SDL_RenderFillRect(demo->renderer, &vertical);
        SDL_RenderFillRect(demo->renderer, &horizontal);
    }

    const SDL_FRect status = { 16.0f, 16.0f, 48.0f, 8.0f };
    if (SDL_GetAtomicInt(&demo->foreground) != 0) {
        SDL_SetRenderDrawColor(demo->renderer, 80, 255, 160, 255);
    } else {
        SDL_SetRenderDrawColor(demo->renderer, 255, 96, 96, 255);
    }
    SDL_RenderFillRect(demo->renderer, &status);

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
