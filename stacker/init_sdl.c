#include "init_sdl.h"

// Initialize SDL3 (SDL_Init)
bool game_init_sdl(struct Game* g) {
	if (!SDL_Init(SDL_FLAGS)) {
		// if SDL fails to initialize
		fprintf(stderr, "Error intializing SDL3: %s\n", SDL_GetError());
		return false;
	}

	// Text (True Type Font, TTF)
	if (!TTF_Init()) {
		// if SDL3_ttf fails to initialize
		fprintf(stderr, "Error intializing SDL3_ttf: %s\n", SDL_GetError());
		return false;
	}

	g->window = SDL_CreateWindow(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
	if (g->window == NULL) { // Check for null pointer
		fprintf(stderr, "Error creating Window: %s\n", SDL_GetError());
		return false;
	}

	g->renderer = SDL_CreateRenderer(g->window, NULL);
	if (g->renderer == NULL) { // Check for null pointer
		fprintf(stderr, "Error creating Renderer: %s\n", SDL_GetError());
		return false;
	}

	SDL_Surface* icon_surf = IMG_Load("images/bikehasconeFace01.png");
	if (icon_surf == NULL) { // Check for null pointer
		fprintf(stderr, "Error loading surface image: %s\n", SDL_GetError());
		return false;
	}

	if (SDL_SetWindowIcon(g->window, icon_surf) == false) {
		fprintf(stderr, "Error setting window icon: %s\n", SDL_GetError());
		SDL_DestroySurface(icon_surf);
		return false;
	}
	SDL_DestroySurface(icon_surf);

	return true;
}