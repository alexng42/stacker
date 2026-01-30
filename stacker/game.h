#ifndef GAME_H
#define GAME_H

#include "main.h"
#include "text.h"
#include "player.h"

struct Game {
	SDL_Window* window; // pointer to window (these are on the stack instead of the heap)
	SDL_Renderer* renderer; // pointer to renderer
	SDL_Texture* background; // pointer to texture
	struct Text* text;
	struct Player* player;
	SDL_Event event;
	bool is_running; // for game loop (game keeps running until false)

	SDL_FRect stack[MAX_ROWS];
	int placed_count;
	bool is_game_over;
};

bool game_new(struct Game** game);
void game_free(struct Game** game);
void game_draw(const struct Game* g);
void game_update(struct Game* g);
void game_run(struct Game* g);


#endif