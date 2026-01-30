#include "game.h"
#include "init_sdl.h"
#include "load_media.h"

void game_render_color(struct Game* g);
void game_events(struct Game* g);
void game_update(struct Game* g);
void game_draw(const struct Game* g);
void game_run(struct Game* g);


bool game_new(struct Game** game) { // pointer to a pointer ** (Purpose of changes: Allocate Game struct on heap (for bigger files))
	// dereference pointer
	*game = calloc(1, sizeof(struct Game));
	// validate *game
	if (*game == NULL) {
		fprintf(stderr, "Error in Calloc of New Game");
		return false;
	}

	// so we don't have to rewrite so much code
	struct Game* g = *game;

	// Bring SDL online
	if (game_init_sdl(g) == false) {
		return false;
	}
	if (game_load_media(g) == false) {
		return false;
	}

	// Text and Player
	if (text_new(&g->text, g->renderer) == false) {
		return false;
	}
	if (player_new(&g->player, g->renderer) == false) {
		return false;
	}

	// 

	g->is_running = true;

	srand((unsigned int)time(NULL)); // seed from random number

	return true;
}

// Function for freeing memory (SDL_Quit)
// Order of freeing memory: Last in, first out
void game_free(struct Game** game) {
	// validate *game
	if (*game) {
		struct Game* g = *game;

		if (g->player) {
			player_free(&g->player);
		}

		if (g->text) {
			text_free(&g->text);
		}

		if (g->background) {
			SDL_DestroyTexture(g->background);
			g->background = NULL;
		}

		if (g->window) {
			SDL_DestroyWindow(g->window);
			g->window = NULL;
		}

		if (g->renderer) {
			SDL_DestroyRenderer(g->renderer);
			g->renderer = NULL;
		}


		TTF_Quit(); // take TTF offline
		SDL_Quit();

		printf("g: %p\n", g);
		printf("game: %p\n", *game);

		// free up the pointers
		free(g);

		printf("g: %p\n", g);
		printf("game: %p\n", *game);

		g = NULL;
		*game = NULL;

		printf("g: %p\n", g);
		printf("game: %p\n", *game);

		printf("Clean complete.\n");
	}
}

void game_render_color(struct Game* g) {
	SDL_SetRenderDrawColor(g->renderer, (Uint8)rand(), (Uint8)rand(), (Uint8)rand(), 255);
}

void game_events(struct Game* g) {
	while (SDL_PollEvent(&g->event)) {
		switch (g->event.type) { // deal with events based on the event type
		case SDL_EVENT_QUIT:
			g->is_running = false;
			break;
		case SDL_EVENT_KEY_DOWN: // Handling Key presses
			switch (g->event.key.scancode) {
			case SDL_SCANCODE_ESCAPE:
				g->is_running = false;
				break;
			case SDL_SCANCODE_SPACE:
				if (g->placed_count < MAX_ROWS) {

					// If not on first row, chop the blocks if misaligned
					if (g->placed_count > 0) {
						SDL_FRect last_block = g->stack[g->placed_count - 1];
						SDL_FRect current_block = g->player->rect;

						// 1. Calculate boundaries
						float new_left = SDL_max(current_block.x, last_block.x);
						float current_right = current_block.x + current_block.w;
						float last_right = last_block.x + last_block.w;
						float new_right = SDL_min(current_right, last_right);

						// 2. Calculate new width
						float new_width = new_right - new_left;

						if (current_block.w - new_width == 50) {
							g->player->lives--;
						}

						if (current_block.w - new_width == 100) {
							g->player->lives = (g->player->lives) - 2;
						}

						if (new_width <= 0) {
							g->is_running = false;
							break;
						}

						// 3. Apply the "Chop" to the player before saving to stack
						g->player->rect.x = new_left;
						g->player->rect.w = new_width;
					}

					// Save the (now trimmed) block to the stack
					g->stack[g->placed_count] = g->player->rect;
					g->placed_count++;

					// Move up for next row
					g->player->rect.y -= BOX_HEIGHT;

					// Ensure the width is snapped to your BOX_WIDTH units
					// This prevents "partial" blocks if your movement isn't grid-snapped
					g->player->rect.w = floor(g->player->rect.w / BOX_WIDTH) * BOX_WIDTH;
				}
				break;
			}
			break;
		default:
			break;
		}
	}
}

void game_update(struct Game* g) {
	//text_update(g->text);
	player_update(g->player);
}

void game_draw(const struct Game* g) {
	// Background
	SDL_SetRenderDrawColor(g->renderer, 0, 0, 0, 255);
	SDL_RenderClear(g->renderer);

	SDL_RenderTexture(g->renderer, g->background, NULL, NULL);

	SDL_SetRenderDrawColor(g->renderer, 0, 255, 255, 255);

	// draw stacked blocks
	for (int i = 0; i < g->placed_count; i++) {
		int segments = (int)(g->stack[i].w / BOX_WIDTH);
		for (int j = 0; j < segments; j++) {
			SDL_FRect stack_segment = {
				g->stack[i].x + (j * BOX_WIDTH),
				g->stack[i].y + 1,
				BOX_WIDTH - 4,
				g->stack[i].h - 4
			};
			SDL_RenderFillRect(g->renderer, &stack_segment);
		}
	}


	player_draw(g->player);

	SDL_RenderPresent(g->renderer);
}

void game_run(struct Game* g) {
	while (g->is_running) {
		game_events(g);

		game_update(g);

		game_draw(g);

		if (g->placed_count < 5) {
			SDL_Delay(180);
		}
		else if (g->placed_count < 10) {
			SDL_Delay(100);
		}
		else if (g->placed_count < 15) {
			SDL_Delay(80);
		}
	}
}