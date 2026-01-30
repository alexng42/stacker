#ifndef MAIN_H // Header guard
#define MAIN_H

#include <SDL3\SDL.h>
#include <SDL3_image\SDL_image.h>
#include <SDL3_ttf\SDL_ttf.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SDL_FLAGS SDL_INIT_VIDEO

#define WINDOW_TITLE "Hascvideojuego"
#define WINDOW_WIDTH 350
#define WINDOW_HEIGHT 750

#define BLUE_COLOR (SDL_Color){0, 0, 255, 255}

#define TEXT_SIZE 40
#define TEXT_COLOR (SDL_Color){255, 255, 255, 255}
#define TEXT_STR "Ni Howdy!"
#define TEXT_VEL 3

#define PLAYER_VEL 50
#define BOX_HEIGHT 50
#define BOX_WIDTH 50

#define BUBBLE_RADIUS 5

#define MAX_ROWS 15


#ifndef M_PI
#define M_PI 3.14159265359

#endif


#endif