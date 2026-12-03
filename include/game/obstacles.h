#ifndef _OBSTACLES_H_
#define _OBSTACLES_H_

#include "game/state.h"

void add_obstacle(gamestate_t *state, obstacle_state_t obs_state);
void remove_obstacle(gamestate_t *state, uint32_t index);

#endif