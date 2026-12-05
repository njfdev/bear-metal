#include "game/game.h"
#include "graphics/colors.h"
#include "os/keyboard.h"
#include "os/timer.h"
#include "game/logic.h"

void run_game(framebuffer_t *fb) {
  color_t background = BLACK;

  clear_screen(fb, background);

  gamestate_t state = {.fb = fb};
  reset_game_state(&state);

  sprites_t *sprites = create_pixel_lists(&state);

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
    state.dt = (cur-last_millis)/1000.0;
    last_millis = cur;
  }
}

