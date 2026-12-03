#ifndef _STATE_H_
#define _STATE_H_

#include "graphics/frame_buffer_utils.h"
#include "os/random.h"

static const int BEAR_X = 80, BEAR_WIDTH = 32, BEAR_STANDING_HEIGHT = 48, BEAR_DUCKING_HEIGHT = 24, BEAR_DUCKING_VELOCITY = -600;

static const int OBSTACLE_WIDTH = 32, OBSTACLE_HEIGHT = 32, OBSTACLE_Y_INC = 35, BEE_RATIO = 1;

static const float HITBOX_REDUCTION = 0.75; // bear hitbox size ratio compared to sprite size

static const int OBSTACLE_SPAWN_MIN_MILLIS = 500, OBSTACLE_SPAWN_MAX_MILLIS = 1200;

static const int GROUND_Y = 200, GROUND_THICKNESS = 2;

static const int GRAVITY = -2500, JUMP_VELOCITY = 700;

static const int START_RUN_VELOCITY = 250, MAX_RUN_VELOCITY = 1500, RUN_VELOCITY_INCREMENT_RATE = 15;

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

  FrameBuffer *fb;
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