#include "game/render.h"
#include "graphics/framebuffer.h"
#include "graphics/quad.h"
#include "utils/math.h"
#include "graphics/font.h"
#include "os/alloc.h"
#include "graphics/colors.h"
#include "game/game.h"


void render_game(gamestate_t *state, sprites_t *sprites){
  draw_item_t items[1 + 1 + 1 + 1 + 1 + state->obstacles_count]; // character, floor, score, title text, control text, and obstacles
  size_t drawn_items = 0;

  // render score
  char score_string[19] = "Score: ";
  uint_to_string(state->score, score_string+7, 11);
  pixel_t *score_pixels = malloc(sizeof(pixel_t) * 1024);
  pixel_list_t score = {.pixels = score_pixels, .count = 0, .capacity = 1024};
  draw_text(&score, score_string, (point_t){0, 0}, WHITE, 1);
  items[drawn_items] = (draw_item_t){.shape = &score, .origin = (point_t){state->fb->width / 2 - 50, 50}}; 
  drawn_items++; 

  // render phase specific text
  pixel_t *message_text_pixels = malloc(sizeof(pixel_t) * 1024);
  pixel_list_t message_text = {.pixels = message_text_pixels, .count = 0, .capacity = 1024};
  if (state->phase == Title) {  
    draw_text(&message_text, "Press up arrow to start!", (point_t){0, 0}, WHITE, 2);
  } if (state->phase == EndScreen) {	
    draw_text(&message_text, "Game Over!", (point_t){145, 0}, WHITE, 2);
  }
  items[drawn_items] = (draw_item_t){.shape = &message_text, .origin = (point_t){80, 300}};
  drawn_items++;

  // draw the bear
  if (state->bear_height == BEAR_DUCKING_HEIGHT) {
    items[drawn_items] = (draw_item_t){.shape = sprites->bear_ducking, .origin = (point_t){BEAR_X-(BEAR_WIDTH/2.0), GROUND_Y - state->bear_y - state->bear_height + 1}};
  } else {
    items[drawn_items] = (draw_item_t){.shape = sprites->bear_standing, .origin = (point_t){BEAR_X-(BEAR_WIDTH/2.0), GROUND_Y - state->bear_y - state->bear_height + 1}};
  }  
  drawn_items++;

  // draw the floor
  items[drawn_items] = (draw_item_t){.shape = sprites->floor, .origin = (point_t){0, GROUND_Y}};
  drawn_items++;

  // draw obstacles
  for (int i = 0; i < state->obstacles_count; i++) {
    const obstacle_state_t *obs = state->obstacles[i];
    items[drawn_items] = (draw_item_t){.shape = obs->type == Hive ? sprites->beehive : sprites->bee, .origin = (point_t){(int32_t)(obs->x - OBSTACLE_WIDTH / 2.0f), GROUND_Y - OBSTACLE_HEIGHT - (int32_t)(obs->type) + 2}};
    drawn_items++;
  }

  // draw control text
  items[drawn_items] = (draw_item_t){.shape = sprites->control_text, .origin = (point_t){25, 400}};
  drawn_items++;

  // now render the whole scene
  draw_scene(state->fb, BLACK, items, drawn_items);

  free(score.pixels);
  free(message_text.pixels);
}


sprites_t *create_pixel_lists(gamestate_t* state) {
  static pixel_list_t lists[6];
  size_t current_count = 0;
  // create floor
  pixel_t *floor_pixels = malloc(sizeof(pixel_t));
  if (floor_pixels == NULL) {
    return NULL;
  }
  pixel_list_t floor = {.pixels = floor_pixels, .count = 0, .capacity = 1};
  point_t vertices[4] = {(point_t){0, 0}, (point_t){state->fb->width, 0}, (point_t){state->fb->width, GROUND_THICKNESS}, (point_t){0, GROUND_THICKNESS}};
  fill_quad(&floor, vertices, WHITE); 
  lists[current_count] = floor;
  current_count++;
  
  // create standing bear
  pixel_t *bear_pixels_standing = malloc(sizeof(pixel_t));
  if (bear_pixels_standing == NULL) {
    return NULL;
  }
  pixel_list_t bear_standing = {.pixels = bear_pixels_standing, .count = 0, .capacity = 1};
  draw_bitmap(&bear_standing, &BEAR_STANDING, (point_t){0, 0}, WHITE, 1);
  lists[current_count] = bear_standing;
  current_count++;

  // create crouching bear
  pixel_t *bear_pixels_crouching = malloc(sizeof(pixel_t));
  if (bear_pixels_crouching == NULL) {
    return NULL;
  }
  pixel_list_t bear_crouching = {.pixels = bear_pixels_crouching, .count = 0, .capacity = 1};
  draw_bitmap(&bear_crouching, &BEAR_CROUCHING, (point_t){0, 0}, WHITE, 1);
  lists[current_count] = bear_crouching;
  current_count++;

  // create beehive
  pixel_t *obstacle_pixels_beehive = malloc(sizeof(pixel_t));
  if (obstacle_pixels_beehive == NULL) {
    return NULL;
  }
  pixel_list_t obstacle_beehive = (pixel_list_t){.pixels = obstacle_pixels_beehive, .count = 0, .capacity = 1};
  draw_bitmap(&obstacle_beehive, &BEEHIVE, (point_t){0, 0}, WHITE, 1);
  lists[current_count] = obstacle_beehive;
  current_count++;
  
  // create bee
  pixel_t *obstacle_pixels_bee = malloc(sizeof(pixel_t));
  pixel_list_t obstacle_bee = (pixel_list_t){.pixels = obstacle_pixels_bee, .count = 0, .capacity = 1};
  draw_bitmap(&obstacle_bee, &BEE, (point_t){0, 0}, WHITE, 1);
  lists[current_count] = obstacle_bee;
  current_count++;

  // create controls text
  pixel_t *control_text_pixels = malloc(sizeof(pixel_t));
  if (control_text_pixels == NULL) {
    return NULL;
  }
  pixel_list_t control_text = (pixel_list_t){.pixels = control_text_pixels, .count = 0, .capacity = 1};
  draw_text(&control_text, "Up arrow - Jump      Down arrow - duck      Enter - respawn", (point_t){0, 0}, WHITE, 1);
  lists[current_count] = control_text;
  current_count++;

  free(floor_pixels);
  free(bear_pixels_standing);
  free(bear_pixels_crouching);
  free(obstacle_pixels_beehive);
  free(obstacle_pixels_bee);
  free(control_text_pixels);
  
  static sprites_t sprites;
  sprites = (sprites_t){.floor = &lists[0], .bear_standing = &lists[1], .bear_ducking = &lists[2], .beehive = &lists[3], .bee = &lists[4], .control_text = &lists[5]};
  return &sprites;
}
