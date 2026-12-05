#ifndef _OBSTACLES_H_
#define _OBSTACLES_H_

#include "game/state.h"

/*
 * Adds a new obstacle to the array of obstacles in gamestate_t.
 *
 * @param state state of the current game
 * @param obs_state state of new obstacle to be added
*/
void add_obstacle(gamestate_t *state, obstacle_state_t obs_state);

/*
 * Remove an existing obstacle from gamestate_t by index.
 *
 * @param state state of the current game
 * @param index index of obstacle to remove
*/
void remove_obstacle(gamestate_t *state, uint32_t index);

#endif