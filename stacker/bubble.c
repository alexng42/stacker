#include "bubble.h"

SDL_Surface* bubble_create_text(const char* str, float size, int radius, SDL_Color inner_color, SDL_Color outer_color) {
	// Load font
	TTF_Font* font = TTF_OpenFont("fonts/Bangers-Regular.ttf", size);
	if (font == NULL) { // Check for null pointer
		fprintf(stderr, "Error loading font: %s\n", SDL_GetError());
		return NULL;
	}

	SDL_Surface* surf = TTF_RenderText_Blended(font, str, 0, outer_color);

	// Write text to surface
	if (surf == NULL) { // Check for null pointer
		fprintf(stderr, "Error rendering text to surface: %s\n", SDL_GetError());
		// Free up the font
		TTF_CloseFont(font);
		font = NULL;
		return NULL;
	}

	SDL_Surface* target_surf = SDL_CreateSurface(surf->w + 2 * radius, surf->h + 2 * radius, SDL_PIXELFORMAT_ARGB32);
	if (target_surf == NULL) { // Check for null pointer
		fprintf(stderr, "Error creating new Surface: %s\n", SDL_GetError());
		// Free up the font
		TTF_CloseFont(font);
		font = NULL;
		SDL_DestroySurface(surf);
		return NULL;
	}

	// Circle algorithm to "stamp" the outer
	// Polar Coordinate Trig Algo
	// Outer
	for (int index = 0; index < (2 * M_PI * radius); index++) {
		double rad = (double)index / radius;
		int x = (int)(cos(rad) * radius) + radius;
		int y = (int)(sin(rad) * radius) + radius;

		// Paint surface onto another surface
		SDL_BlitSurface(surf, NULL, target_surf, &(SDL_Rect){ x, y, surf->w, surf->h});
	}

	SDL_DestroySurface(surf);
	surf = NULL;


	// Inner
	surf = TTF_RenderText_Blended(font, str, 0, inner_color);

	// Free up the font
	TTF_CloseFont(font);
	font = NULL;

	// Write text to surface
	if (surf == NULL) { // Check for null pointer
		fprintf(stderr, "Error rendering text to surface: %s\n", SDL_GetError());
		SDL_DestroySurface(target_surf);
		return NULL;
	}
	SDL_BlitSurface(surf, NULL, target_surf, &(SDL_Rect){ radius, radius, surf->w, surf->h});

	SDL_DestroySurface(surf);
	surf = NULL;

	return target_surf;
}