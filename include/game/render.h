#ifndef _RENDER_H_
#define _RENDER_H_

#include "game/sprites.h"
#include "game/state.h"

typedef struct {
	PixelList *bear_standing;
	PixelList *bear_ducking;
	
	PixelList *floor;
		
	PixelList *beehive;
	PixelList *bee;
} sprites_t;

sprites_t *create_pixel_lists(gamestate_t* state);
void render_game(gamestate_t *state, sprites_t *sprites);

#endif