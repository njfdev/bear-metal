#ifndef _LOGIC_H_
#define _LOGIC_H_

#include "game/state.h"
#include "game/render.h"

/*
 * Tick the gameloop during the game phase.
 *
 * @param state pointer to current game state
*/
void game_tick(gamestate_t *state, sprites_t *sprites);


/*
 * Set the game state to reasonable defaults. framebuffer_t is never
 * touched.
 *
 * @param state pointer to current game state
*/
void reset_game_state(gamestate_t *state);

/*
 * Checks if the bear is colliding with any obstacles on the
 * screen.
 *
 * @param state current state of the game
 * @return 1 for collision, 0 for none
*/
uint8_t check_collisions(gamestate_t *state);

#endif