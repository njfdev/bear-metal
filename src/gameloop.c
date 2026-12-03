#include "gameloop.h"
#include "graphics/colors.h"
#include "graphics/font.h"
#include "utils/math.h"
#include "os/keyboard.h"
#include "graphics/line.h"
#include "graphics/quad.h"
#include "os/random.h"
#include "os/timer.h"
#include "os/alloc.h"
#include "graphics/sprites.h"
#include "graphics/polygon.h"

// const uint32_t LOOP_FREQUENCY = 60;

enum {BEAR_X = 80, BEAR_WIDTH = 32, BEAR_STANDING_HEIGHT = 48, BEAR_DUCKING_HEIGHT = 24, BEAR_DUCKING_VELOCITY = -600};

enum {OBSTACLE_WIDTH = 32, OBSTACLE_HEIGHT = 32, OBSTACLE_Y_INC = 35, BEE_RATIO = 1};

enum {OBSTACLE_SPAWN_MIN_MILLIS = 500, OBSTACLE_SPAWN_MAX_MILLIS = 1200};

enum {GROUND_Y = 200, GROUND_THICKNESS = 2, SCREEN_W = 640, SCREEN_H = 480};

enum {GRAVITY = -2500, JUMP_VELOCITY = 700};

enum {START_RUN_VELOCITY = 250, MAX_RUN_VELOCITY = 1500, RUN_VELOCITY_INCREMENT_RATE = 15};

void gameloop(FrameBuffer *fb) {
  Color background = BLACK;

  clear_screen(fb, background);

  gamestate_t state = {.fb = fb};
  reset_game_state(&state);

  sprites_t *sprites = create_pixel_lists();

  uint32_t last_millis = millis();
  while (1) {
    if (state.phase == Game) {
      game_tick(&state, sprites);
    } else {
      render_game(&state, sprites);
    }

    if (check_pressed(Enter) && state.phase != Title) {
      state.phase = Title;
      reset_game_state(&state);
    } else if (check_pressed(Up) && state.phase == Title) {
      state.phase = Game;
    }

    // swap in rendered frame
    swap_framebuffer_synced(fb);

    // wait until time has past for this frame
    uint32_t cur = millis();
    // while (1000/LOOP_FREQUENCY > millis()-last_millis) {
    //   __asm__ volatile ("hlt");
    //   cur = millis();
    // }
    state.dt = (cur-last_millis)/1000.0;
    last_millis = cur;
  }
}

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

uint8_t check_collisions(gamestate_t *state) {
  float bear_bottom = state->bear_y;
  float bear_top = state->bear_y + state->bear_height;
  for (int i = 0; i < state->obstacles_count; i++) {
    obstacle_state_t* obs = state->obstacles[i];
    float obs_bottom = obstacle_y(obs->type);
    float obs_top = obs_bottom + OBSTACLE_HEIGHT; 
    // check if x and y align
    if (abs(BEAR_X - obs->x) < (BEAR_WIDTH + OBSTACLE_WIDTH) / 2.0f &&
        bear_bottom < obs_top && obs_bottom < bear_top) {
      return 1;
    }
  }

  return 0;
}

sprites_t *create_pixel_lists() {
  static PixelList lists[5];
  size_t current_count = 0;
  // create floor
  Pixel *floor_pixels = malloc(sizeof(Pixel));
  if (floor_pixels == NULL) {
    return NULL;
  }
  PixelList floor = {.pixels = floor_pixels, .count = 0, .capacity = 1};
  Point vertices[4] = {(Point){0, 0}, (Point){SCREEN_W, 0}, (Point){SCREEN_W, GROUND_THICKNESS}, (Point){0, GROUND_THICKNESS}};
  fill_quad(&floor, vertices, WHITE, 0); 
  lists[current_count] = floor;
  current_count++;
  
  // create standing bear
  Pixel *bear_pixels_standing = malloc(sizeof(Pixel));
  if (bear_pixels_standing == NULL) {
    return NULL;
  }
  PixelList bear_standing = {.pixels = bear_pixels_standing, .count = 0, .capacity = 1};
  draw_bitmap(&bear_standing, &BEAR_STANDING, (Point){0, 0}, WHITE, 1);
  lists[current_count] = bear_standing;
  current_count++;

  // create crouching bear
  Pixel *bear_pixels_crouching = malloc(sizeof(Pixel));
  if (bear_pixels_crouching == NULL) {
    return NULL;
  }
  PixelList bear_crouching = {.pixels = bear_pixels_crouching, .count = 0, .capacity = 1};
  draw_bitmap(&bear_crouching, &BEAR_CROUCHING, (Point){0, 0}, WHITE, 1);
  lists[current_count] = bear_crouching;
  current_count++;

  // create beehive
  Pixel *obstacle_pixels_beehive = malloc(sizeof(Pixel));
  if (obstacle_pixels_beehive == NULL) {
    return NULL;
  }
  PixelList obstacle_beehive = (PixelList){.pixels = obstacle_pixels_beehive, .count = 0, .capacity = 1};
  draw_bitmap(&obstacle_beehive, &BEEHIVE, (Point){0, 0}, WHITE, 1);
  lists[current_count] = obstacle_beehive;
  current_count++;
  
  // create bee
  Pixel *obstacle_pixels_bee = malloc(sizeof(Pixel));
  PixelList obstacle_bee = (PixelList){.pixels = obstacle_pixels_bee, .count = 0, .capacity = 1};
  draw_bitmap(&obstacle_bee, &BEE, (Point){0, 0}, WHITE, 1);
  lists[current_count] = obstacle_bee;
  current_count++;
  
  static sprites_t sprites;
  sprites = (sprites_t){.floor = &lists[0], .bear_standing = &lists[1], .bear_ducking = &lists[2], .beehive = &lists[3], .bee = &lists[4]};
  return &sprites;
}

void render_game(gamestate_t *state, sprites_t *sprites){
  DrawItem items[1 + 1 + 1 + 1 + state->obstacles_count]; // character, floor, score, title text, and obstacles
  size_t drawn_items = 0;

  // render score
  char score_string[19] = "Score: ";
  uint_to_string(state->score, score_string+7, 11);
  Pixel *score_pixels = malloc(sizeof(Pixel) * FONT_WIDTH * FONT_HEIGHT * 8);
  PixelList score = {.pixels = score_pixels, .count = 0, .capacity = FONT_WIDTH * FONT_HEIGHT * 8};
  draw_text(&score, score_string, (Point){0, 0}, WHITE, 1);
  items[drawn_items] = (DrawItem){.shape = &score, .origin = (Point){SCREEN_W / 2 - 50, 50}}; 
  drawn_items++; 

  // render phase specific text
  Pixel *message_text_pixels = malloc(sizeof(Pixel) * 1024);
  PixelList message_text = {.pixels = message_text_pixels, .count = 0, .capacity = 1024};
  if (state->phase == Title) {  
    draw_text(&message_text, "Press up arrow to start!", (Point){0, 0}, WHITE, 2);
  } if (state->phase == EndScreen) {	
    draw_text(&message_text, "Game Over!", (Point){145, 0}, WHITE, 2);
  }
  items[drawn_items] = (DrawItem){.shape = &message_text, .origin = (Point){80, 300}};
  drawn_items++;

  // draw the bear
  if (state->bear_height == BEAR_DUCKING_HEIGHT) {
    items[drawn_items] = (DrawItem){.shape = sprites->bear_ducking, .origin = (Point){BEAR_X-(BEAR_WIDTH/2.0), GROUND_Y - state->bear_y - state->bear_height}};
  } else {
    items[drawn_items] = (DrawItem){.shape = sprites->bear_standing, .origin = (Point){BEAR_X-(BEAR_WIDTH/2.0), GROUND_Y - state->bear_y - state->bear_height}};
  }  
  drawn_items++;

  // draw the floor
  items[drawn_items] = (DrawItem){.shape = sprites->floor, .origin = (Point){0, GROUND_Y}};
  drawn_items++;

  // draw obstacles
  for (int i = 0; i < state->obstacles_count; i++) {
    const obstacle_state_t *obs = state->obstacles[i];
    items[drawn_items] = (DrawItem){.shape = obs->type == Hive ? sprites->beehive : sprites->bee, .origin = (Point){(int32_t)(obs->x - OBSTACLE_WIDTH / 2.0f), GROUND_Y - OBSTACLE_HEIGHT - (int32_t)obstacle_y(obs->type)}};
    drawn_items++;
  }

  // now render the whole scene
  draw_scene(state->fb, BLACK, items, drawn_items);
}

uint32_t obstacle_y(obstacle_type_t type) {
  switch (type) {
    case Hive: return 0;
    case Bee: return OBSTACLE_Y_INC;
    case HighBee: return OBSTACLE_Y_INC*2;
  }
  return 0;
}
