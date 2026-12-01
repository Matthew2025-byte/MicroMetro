#pragma once
#include <SDL3/SDL.h>

#include "World.hpp"
#include "utils/Vector.hpp"

class Renderer {
   public:
	void render(World& world);

	Renderer(SDL_Window* window);

	void drawShape(TextureShape type, Vector2f center, float width, SDL_Color color, double rotation = 0) const;
	SDL_Renderer* getRenderer() const { return renderer; }

   private:
	SDL_Window* window;
	SDL_Renderer* renderer;
	static constexpr int Supersample = 1;
	SDL_Texture* target = nullptr;
	int targetW = 0, targetH = 0;

	SDL_Texture* circle;
	SDL_Texture* rect;
	SDL_Texture* triangle;
	SDL_Texture* trainCarriage;

	void drawPath(std::vector<Vector2f> points, float width, SDL_Color color) const;
	void drawOverlay(World& world) const;
	void ensureTarget();
};