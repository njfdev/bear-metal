#ifndef _RENDER_H_
#define _RENDER_H_

#include "game/sprites.h"
#include "game/state.h"
#include "graphics/pixellist.h"

typedef struct {
	pixel_list_t *bear_standing;
	pixel_list_t *bear_ducking;
	
	pixel_list_t *floor;
		
	pixel_list_t *beehive;
	pixel_list_t *bee;

	pixel_list_t *control_text;
} sprites_t;

sprites_t *create_pixel_lists(gamestate_t* state);
void render_game(gamestate_t *state, sprites_t *sprites);

#endif