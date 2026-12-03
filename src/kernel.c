#include "utils/asm.h"
#include "os/descriptors.h"
#include "gameloop.h"
#include "utils/math.h"
#include "os/keyboard.h"
#include "os/multiboot.h"
#include "graphics/frame_buffer_utils.h"
#include "graphics/font.h"
#include "graphics/line.h"
#include "graphics/quad.h"
#include "os/timer.h"
#include "graphics/colors.h"
#include "graphics/circle.h"
#include "graphics/polygon.h"
#include "os/alloc.h"

FrameBuffer fb = {};

static gdt_t gdt[256];
static idt_t idt[256];


void kernel_main(unsigned long magic, multiboot_info_t *info) {
	init_descriptors(gdt, idt);
	timer_init(idt);
	keyboard_init(idt);

  // unmask all IRQ 0 and 1 of PIC
  outb(0b11111100, 0x21);

	// require the graphics buffer is 32 bit
	if (info->framebuffer_bpp != 32) {
		return;
	}

	// TODO: pull correct video dimensions from multiboot info
	fb = (FrameBuffer) {
		.back_buffer = (uint32_t*)malloc(640*480*4),
		.live_buffer = (uint32_t*)info->framebuffer_addr,
		.width = info->framebuffer_width,
		.height = info->framebuffer_height,
		.red_shift = 16,
		.green_shift = 8,
		.blue_shift = 0,
		.alpha_shift = 24
	};

	gameloop(&fb);

	Color background = {20, 20, 20, 0};

	// set the background to be gray
	clear_screen(&fb, background);
	Pixel *polygon = malloc(sizeof(Pixel));
	if (polygon == NULL) {
		return;
	}
	// static Pixel polygon[8192];
	PixelList polygon_list = {.pixels = polygon, .count = 0, .capacity = 1};
	draw_polygon_center(&polygon_list, (Point){200, 200}, 6, 80, SHAMROCK, 1, 0, 0);
	// draw some example text
	Pixel *text = malloc(sizeof(Pixel));
	if (text == NULL) {
		return;
	}
	// static Pixel text[8192];
	PixelList text_list = {.pixels = text, .count = 0, .capacity = 1};
	char text_str[50] = "Address: ";
	uint_to_string(info->framebuffer_width, text_str+9, 40);
	draw_text(&text_list, text_str, (Point){20, 20}, WHITE, 2);
	// draw a line
	Pixel *line = malloc(sizeof(Pixel));
	if (line == NULL) {
		return;
	}
	// static Pixel line[8192];
	PixelList line_list = {.pixels = line, .count = 0, .capacity = 1};
	draw_line(&line_list, (Point){200, 260}, (Point){300, 220}, OCRE, 0, 5); 
	// draw a quad
	Pixel *quad = malloc(sizeof(Pixel));
	if (quad == NULL) {
		return;
	}
	// static Pixel quad[8192];
	PixelList quad_list = {.pixels = quad, .count = 0, .capacity = 1};
	Point corners[4] = {(Point){50, 50}, (Point){110, 50}, (Point){120, 140}, (Point){40, 130}};
	fill_quad(&quad_list, corners, RED, 0);
	// draw a circle
	Pixel *circle = malloc(sizeof(Pixel));
	if (circle == NULL) {
		return;
	}
	// static Pixel circle[8192];
	PixelList circle_list = {.pixels = circle, .count = 0, .capacity = 1};
	draw_circle(&circle_list, (Point){250, 250}, 50, BURPLE, 5, 0);

	DrawItem items[5];
	items[0] = (DrawItem){.shape = &polygon_list, .origin = (Point){0, 125}};
	items[1] = (DrawItem){.shape = &text_list, .origin = (Point){0, 0}};
	items[2] = (DrawItem){.shape = &line_list, .origin = (Point){0, -75}};
	items[3] = (DrawItem){.shape = &quad_list, .origin = (Point){0, 100}};
	items[4] = (DrawItem){.shape = &circle_list, .origin = (Point){150, 0}};
	draw_scene(&fb, BLACK, items, 5);
	swap_framebuffer(&fb); 
	int count = 0;

	int i = 0;
	while (1) {
	}

	free(polygon);
	free(text);
	free(line);
	free(quad);
	free(circle);
	free(fb.back_buffer);
}
