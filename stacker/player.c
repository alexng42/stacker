#include "player.h"

bool player_new(struct Player** player, SDL_Renderer* renderer) {
	// dereference pointer
	*player = calloc(1, sizeof(struct Player));
	// validate *player
	if (*player == NULL) {
		fprintf(stderr, "Error in Calloc of New Player.\n");
		return false;
	}

	// so we don't have to rewrite so much code
	struct Player* p = *player;

	p->renderer = renderer;

	p->image = NULL;

	p->keystate = SDL_GetKeyboardState(NULL); // Gives access to the array

	p->x_vel = PLAYER_VEL;

	p->rect.y = WINDOW_HEIGHT - BOX_HEIGHT;

	p->rect.w = 3 * BOX_WIDTH;
	p->rect.h = BOX_HEIGHT;
	p->lives = 3;

	return true;
}

void player_free(struct Player** player) {
	if (*player) {
		struct Player* p = *player; // dereference pointer

		if (p->image) {
			SDL_DestroyTexture(p->image);
			p->image = NULL;
		}

		p->renderer = NULL;

		free(p);
		p = NULL;
		*player = NULL;

		printf("Player Free complete.\n");
	}
}

void player_update(struct Player* p) {
	p->rect.x += p->x_vel;

	switch (p->lives) {
	case 3:
		if ((p->rect.x + PLAYER_VEL) + p->rect.w > WINDOW_WIDTH + 100) {
			p->x_vel = -(p->x_vel);
		}
		else if ((p->rect.x - PLAYER_VEL) < -100) {
			p->x_vel = -(p->x_vel);
		}
		break;
	case 2:
		if ((p->rect.x + PLAYER_VEL) + p->rect.w > WINDOW_WIDTH + 50) {
			p->x_vel = -(p->x_vel);
		}
		else if ((p->rect.x - PLAYER_VEL) < -50) {
			p->x_vel = -(p->x_vel);
		}
		break;
	case 1:
		if ((p->rect.x + PLAYER_VEL) + p->rect.w > WINDOW_WIDTH) {
			p->x_vel = -(p->x_vel);
		}
		else if ((p->rect.x - PLAYER_VEL) < 0) {
			p->x_vel = -(p->x_vel);
		}
		break;
	default:
		if ((p->rect.x + PLAYER_VEL) + p->rect.w > WINDOW_WIDTH) {
			p->x_vel = -(p->x_vel);
		}
		else if ((p->rect.x - PLAYER_VEL) < 0) {
			p->x_vel = -(p->x_vel);
		}
	}

}

void player_draw(const struct Player* p) {
	SDL_SetRenderDrawColor(p->renderer, 0, 255, 255, 255); // Cyan

	int num_blocks = (int)(p->rect.w / BOX_WIDTH);

	for (int i = 0; i < num_blocks; i++) {
		SDL_FRect block_segment = {
			p->rect.x + (i * BOX_WIDTH),
			p->rect.y + 1,
			BOX_WIDTH - 4,
			p->rect.h - 4
		};

		SDL_RenderFillRect(p->renderer, &block_segment);
	}
}

