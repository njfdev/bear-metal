#include "game/game.h"
#include "utils/asm.h"
#include "os/descriptors.h"
#include "game/game.h"
#include "os/keyboard.h"
#include "os/multiboot.h"
#include "graphics/framebuffer.h"
#include "os/timer.h"
#include "os/alloc.h"

framebuffer_t fb = {};

static gdt_t gdt[256];
static idt_t idt[256];


void kernel_main(unsigned long magic, multiboot_info_t *info) {
	init_descriptors(gdt, idt);
	timer_init(idt);
	keyboard_init(idt);

  // unmask all IRQ 0 and 1 of PIC
  outb(0b11111100, 0x21);

	framebuffer_t fb = init_framebuffer(info);

	run_game(&fb);
}
