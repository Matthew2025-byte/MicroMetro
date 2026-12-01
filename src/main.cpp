#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <memory>
#include <vector>

#include "DebugOverlay.hpp"
#include "Renderer.hpp"
#include "World.hpp"
#include "utils/Vector.hpp"

namespace {
struct AppState {
	SDL_Window* window = nullptr;
	std::unique_ptr<Renderer> renderer = nullptr;
	DebugOverlay debugOverlay;

	World world;

	~AppState() {
		if (window) SDL_DestroyWindow(window);
	}
};
}  // namespace

SDL_AppResult SDL_AppInit(void** appstate, int argc, char** argv) {
	*appstate = new AppState();
	AppState& app = *static_cast<AppState*>(*appstate);
	SDL_Init(SDL_INIT_VIDEO);

	app.window = SDL_CreateWindow("MicroMetro", 1280, 720, SDL_WINDOW_HIGH_PIXEL_DENSITY);
	app.renderer = std::make_unique<Renderer>(app.window);
	app.debugOverlay = DebugOverlay(app.window, app.renderer->getRenderer());

	return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate) {
	AppState& app = *static_cast<AppState*>(appstate);

	Vector2f mouse{ 0, 0 };
	SDL_GetMouseState(&mouse.x, &mouse.y);
	app.world.update(0.01, mouse);

	app.debugOverlay.DrawOverlay(app.renderer->getRenderer(), app.world);
	app.renderer->render(app.world);

	return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
	AppState& app = *static_cast<AppState*>(appstate);

	ImGui_ImplSDL3_ProcessEvent(event);
	app.world.processEvent(event);

	if (event->type == SDL_EVENT_QUIT) return SDL_APP_SUCCESS;
	return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) { delete static_cast<AppState*>(appstate); }