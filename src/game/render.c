#include "game/render.h"
#include "graphics/frame_buffer_utils.h"
#include "graphics/quad.h"
#include "utils/math.h"
#include "graphics/font.h"
#include "os/alloc.h"
#include "graphics/colors.h"
#include "game/game.h"


void render_game(gamestate_t *state, sprites_t *sprites){
  DrawItem items[1 + 1 + 1 + 1 + state->obstacles_count]; // character, floor, score, title text, and obstacles
  size_t drawn_items = 0;

  // render score
  char score_string[19] = "Score: ";
  uint_to_string(state->score, score_string+7, 11);
  Pixel *score_pixels = malloc(sizeof(Pixel) * FONT_WIDTH * FONT_HEIGHT * 8);
  PixelList score = {.pixels = score_pixels, .count = 0, .capacity = FONT_WIDTH * FONT_HEIGHT * 8};
  draw_text(&score, score_string, (Point){0, 0}, WHITE, 1);
  items[drawn_items] = (DrawItem){.shape = &score, .origin = (Point){state->fb->width / 2 - 50, 50}}; 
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
    items[drawn_items] = (DrawItem){.shape = obs->type == Hive ? sprites->beehive : sprites->bee, .origin = (Point){(int32_t)(obs->x - OBSTACLE_WIDTH / 2.0f), GROUND_Y - OBSTACLE_HEIGHT - (int32_t)(obs->type)}};
    drawn_items++;
  }

  // now render the whole scene
  draw_scene(state->fb, BLACK, items, drawn_items);
}


sprites_t *create_pixel_lists(gamestate_t* state) {
  static PixelList lists[5];
  size_t current_count = 0;
  // create floor
  Pixel *floor_pixels = malloc(sizeof(Pixel));
  if (floor_pixels == NULL) {
    return NULL;
  }
  PixelList floor = {.pixels = floor_pixels, .count = 0, .capacity = 1};
  Point vertices[4] = {(Point){0, 0}, (Point){state->fb->width, 0}, (Point){state->fb->width, GROUND_THICKNESS}, (Point){0, GROUND_THICKNESS}};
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