#include "game/game.h"
#include "utils/asm.h"
#include "os/descriptor.h"
#include "game/game.h"
#include "os/keyboard.h"
#include "os/multiboot.h"
#include "graphics/framebuffer.h"
#include "os/timer.h"
#include "os/alloc.h"

static gdt_t gdt[256];
static idt_t idt[256];

void kernel_main(unsigned long magic, multiboot_info_t *info) {
	init_descriptors(gdt, idt);
	timer_init(idt);
	keyboard_init(idt);
	init_pic(IRQ_1 | IRQ_2); // enable IRQ 1 (timer) and IRQ 2 (keyboard)

	framebuffer_t fb = init_framebuffer(info);

	run_game(&fb);
}
