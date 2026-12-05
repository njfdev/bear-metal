#include "game/game.h"
#include "graphics/colors.h"
#include "os/keyboard.h"
#include "os/timer.h"
#include "game/logic.h"

void run_game(framebuffer_t *fb) {
  gamestate_t state = {.fb = fb};
  reset_game_state(&state);

  sprites_t *sprites = create_pixel_lists(&state);

  uint32_t last_millis = millis();
  // game loop
  while (1) {
    // check if user pressed key to switch phase
    if (check_pressed(Enter) && state.phase != Title) {
      state.phase = Title;
      reset_game_state(&state);
    } else if (check_pressed(Up) && state.phase == Title) {
      state.phase = Game;
    }

    // game logic
    if (state.phase == Game) {
      game_tick(&state, sprites);
    }

    // render
    render_game(&state, sprites);
    swap_framebuffer_synced(fb);

    // update dt
    uint32_t cur = millis();
    state.dt = (cur-last_millis)/1000.0;
    last_millis = cur;
  }

  pixel_list_destroy(sprites->bear_standing);
  pixel_list_destroy(sprites->bear_ducking);
  pixel_list_destroy(sprites->floor);
  pixel_list_destroy(sprites->beehive);
  pixel_list_destroy(sprites->bee);
  pixel_list_destroy(sprites->control_text);
}

