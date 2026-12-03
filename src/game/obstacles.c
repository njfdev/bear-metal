#include "game/obstacles.h"
#include "os/alloc.h"
#include "game/game.h"


void add_obstacle(gamestate_t *state, obstacle_state_t obs_state) {
  if (state->obstacles_count == state->obstacles_allocated) {
    state->obstacles_allocated *= 2;
    state->obstacles = realloc(state->obstacles, state->obstacles_allocated*sizeof(void*));
  }

  state->obstacles[state->obstacles_count] = malloc(sizeof(obstacle_state_t));
  *state->obstacles[state->obstacles_count] = obs_state;

  state->obstacles_count++;
}

void remove_obstacle(gamestate_t *state, uint32_t index) {
  free(state->obstacles[index]);

  for (int j = index+1; j < state->obstacles_count; j++) {
    state->obstacles[j-1] = state->obstacles[j];
  }

  state->obstacles_count -= 1;
  state->obstacles[state->obstacles_count] = 0;  
}