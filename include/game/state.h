#ifndef _STATE_H_
#define _STATE_H_

#include "graphics/framebuffer.h"
#include "os/random.h"

#define BEAR_X 80
#define BEAR_WIDTH 32
#define BEAR_STANDING_HEIGHT 48
#define BEAR_DUCKING_HEIGHT 24
#define BEAR_DUCKING_VELOCITY -600

#define OBSTACLE_WIDTH 32
#define OBSTACLE_HEIGHT 32
#define OBSTACLE_Y_INC 35
#define BEE_RATIO 1 // TODO: add low vs. high BEE ratio

#define HITBOX_REDUCTION 0.75 // bear hitbox size ratio compared to sprite size

#define OBSTACLE_SPAWN_MIN_MILLIS 500
#define OBSTACLE_SPAWN_MAX_MILLIS 1200

#define GROUND_Y 200
#define GROUND_THICKNESS 2

#define GRAVITY -2500
#define JUMP_VELOCITY 700

#define START_RUN_VELOCITY 250
#define MAX_RUN_VELOCITY 1500
#define RUN_VELOCITY_INCREMENT_RATE 15

// obstacle type stores its own y value
typedef enum {
  Hive = 0,
  Bee = OBSTACLE_Y_INC,
  HighBee = OBSTACLE_Y_INC*2
} obstacle_type_t;

typedef enum {
  Title,
  Game,
  EndScreen,
} game_phase_t;

typedef struct {
  float x;
  obstacle_type_t type;
} obstacle_state_t;

typedef struct {
  game_phase_t phase;

  framebuffer_t *fb;
  random_state_t rng_state;
  float dt;

  float score;

  float bear_y;
  float bear_velocity_y;
  float bear_velocity_x;
  float bear_height;
  
  uint32_t next_obstacle_millis;
  uint32_t obstacles_allocated;
  uint32_t obstacles_count;
  obstacle_state_t** obstacles;
} gamestate_t;

#endif