#include "text.h"
#include "bubble.h"

bool text_new(struct Text** text, SDL_Renderer* renderer) {
	// dereference pointer
	*text = calloc(1, sizeof(struct Text));
	// validate *game
	if (*text == NULL) {
		fprintf(stderr, "Error in Calloc of New Text.\n");
		return false;
	}

	// so we don't have to rewrite so much code
	struct Text* t = *text;

	t->renderer = renderer;

	// load font
	//TTF_Font* font = TTF_OpenFont("fonts/Bangers-Regular.ttf", TEXT_SIZE);
	//if (font == NULL) { // Check for null pointer
	//	fprintf(stderr, "Error loading font: %s\n", SDL_GetError());
	//	return false;
	//}
	//
	//// Write text to surface
	//SDL_Surface* surf = TTF_RenderText_Blended(font, TEXT_STR, 0, TEXT_COLOR);
	//TTF_CloseFont(font);
	//font = NULL;

	//if (surf == NULL) { // Check for null pointer
	//	fprintf(stderr, "Error rendering text to surface: %s\n", SDL_GetError());
	//	return false;
	//}

	SDL_Surface* surf = bubble_create_text(TEXT_STR, TEXT_SIZE, BUBBLE_RADIUS, TEXT_COLOR, BLUE_COLOR);
	if (surf == NULL) { // Check for null pointer
		return false;
	}

	t->rect.w = (float)surf->w;
	t->rect.h = (float)surf->h;

	t->image = SDL_CreateTextureFromSurface(t->renderer, surf);

	SDL_DestroySurface(surf);
	surf = NULL;

	if (t->image == NULL) { // Check for null pointer
		fprintf(stderr, "Error creating texture from surface: %s\n", SDL_GetError());
		return false;
	}

	t->x_vel = TEXT_VEL;
	t->y_vel = TEXT_VEL;



	return true;
}
void text_free(struct Text** text) {
	if (*text) {
		struct Text* t = *text; // dereference pointer

		if (t->image) {
			SDL_DestroyTexture(t->image);
			t->image = NULL;
		}

		t->renderer = NULL;

		free(t);
		t = NULL;
		*text = NULL;

		printf("Text Free complete.\n");
	}
}

void text_update(struct Text* t) {
	t->rect.x += t->x_vel;
	t->rect.y += t->y_vel;

	// make it bounce
	if (t->rect.x + t->rect.w > WINDOW_WIDTH) {
		t->x_vel = -(t->x_vel);
	}
	else if (t->rect.x < 0) {
		t->x_vel = -(t->x_vel);
	}

	if (t->rect.y + t->rect.h > WINDOW_HEIGHT) {
		t->y_vel = -(t->y_vel);
	}
	else if (t->rect.y < 0) {
		t->y_vel = -(t->y_vel);
	}
}

void text_draw(const struct Text* t) {
	SDL_RenderTexture(t->renderer, t->image, NULL, &t->rect);
}