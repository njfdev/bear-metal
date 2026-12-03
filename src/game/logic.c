#include "game/logic.h"
#include "game/obstacles.h"
#include "game/state.h"
#include "os/timer.h"
#include "game/game.h"
#include "os/keyboard.h"
#include "os/alloc.h"
#include "utils/math.h"

void game_tick(gamestate_t *state, sprites_t *sprites) {
  // generate obstacle if necessary
  if (state->next_obstacle_millis < millis()) {
    float type_rng = random_next(&state->rng_state);
    float true_bee_ratio = BEE_RATIO / 2.0; // we store as int so it can go in enum, so scale down here
    add_obstacle(state, (obstacle_state_t) {
      .type = type_rng > true_bee_ratio ? Hive : type_rng > true_bee_ratio/2.0 ? Bee : HighBee,
      .x = state->fb->width
    });
    state->next_obstacle_millis = millis()+(random_next(&state->rng_state)*(OBSTACLE_SPAWN_MAX_MILLIS-OBSTACLE_SPAWN_MIN_MILLIS))+OBSTACLE_SPAWN_MIN_MILLIS;
  }

  // update bear speed and score
  state->bear_velocity_x += RUN_VELOCITY_INCREMENT_RATE*state->dt;
  if (state->bear_velocity_x > MAX_RUN_VELOCITY) state->bear_velocity_x = MAX_RUN_VELOCITY;
  state->score += (state->bear_velocity_x*state->dt)/10.0;

  // update game obstacles
  for (int i = 0; i < state->obstacles_count; i++) {
    obstacle_state_t* obs = state->obstacles[i];
    obs->x -= state->bear_velocity_x*state->dt;

    // if obstacle done, remove if and shift everything else down by 1
    if (obs->x < -OBSTACLE_WIDTH/2.0) {
      remove_obstacle(state, i);

      i--;
    }
  }

  // compute bear height/y
  if (state->bear_y == 0) {
    // if jump, then give bear upwards velocity
    if (check_pressed(Up)) {
      state->bear_velocity_y = JUMP_VELOCITY;
    }
  }
  if (check_pressed(Down)) {
    if (state->bear_y == 0) {
      // only make it crouch if it's on the ground
      state->bear_height = BEAR_DUCKING_HEIGHT;
    }
    state->bear_velocity_y = BEAR_DUCKING_VELOCITY;
  } else {
    state->bear_height = BEAR_STANDING_HEIGHT;
  }

  // compute velocity change and offset
  state->bear_velocity_y += GRAVITY*state->dt;
  state->bear_y += state->bear_velocity_y*state->dt;

  if (state->bear_y <= 0) {
    state->bear_y = 0;
    state->bear_velocity_y = 0;
  }

  // if collision, set for return
  if (check_collisions(state) == 1) {
    state->phase = EndScreen;
  }

  render_game(state, sprites);
}


uint8_t check_collisions(gamestate_t *state) {
  float bear_bottom = state->bear_y + ((1-HITBOX_REDUCTION)/2.0)*state->bear_height;
  float bear_top = state->bear_y + state->bear_height*HITBOX_REDUCTION;
  for (int i = 0; i < state->obstacles_count; i++) {
    obstacle_state_t* obs = state->obstacles[i];
    float obs_bottom = (uint32_t)(obs->type);
    float obs_top = obs_bottom + OBSTACLE_HEIGHT; 
    // check if x and y align
    if (abs(BEAR_X - obs->x) < (BEAR_WIDTH*HITBOX_REDUCTION + OBSTACLE_WIDTH) / 2.0f &&
        bear_bottom < obs_top && obs_bottom < bear_top) {
      return 1;
    }
  }

  return 0;
}



void reset_game_state(gamestate_t *state) {
  state->score = 0;

  state->rng_state = (random_state_t) {.seed = millis()};
  state->dt = 1.0/30.0; // safe default

  state->bear_height = BEAR_STANDING_HEIGHT;
  state->bear_y = 0;
  state->bear_velocity_y = 0;
  state->bear_velocity_x = START_RUN_VELOCITY;

  // free obstacles if already allocated
  state->next_obstacle_millis = millis();
  if (state->obstacles_allocated != 0) {
    for (int i = 0; i < state->obstacles_count; i++) {
      free(state->obstacles[i]);
    }

    free(state->obstacles);
  }
  state->obstacles_allocated = 4;
  state->obstacles_count = 0;
  state->obstacles = malloc(state->obstacles_allocated*sizeof(char*));
}
