#include "graphics/framebuffer.h"
#include "os/alloc.h"
#include "utils/asm.h"

framebuffer_t init_framebuffer(multiboot_info_t *mb_info) {
	framebuffer_t fb = (framebuffer_t) {
		.back_buffer = (uint32_t*)malloc(640*480*4),
		.live_buffer = (uint32_t*)mb_info->framebuffer_addr,
		.width = mb_info->framebuffer_width,
		.height = mb_info->framebuffer_height,
		.red_shift = 16,
		.green_shift = 8,
		.blue_shift = 0,
	};
	return fb;
}

uint32_t pack_color(color_t color, framebuffer_t *fb) {
	// cast everything to 32 bit ints
	uint32_t red = (uint32_t)color.r;
	uint32_t green = (uint32_t)color.g;
	uint32_t blue = (uint32_t)color.b;
	
	// shift each byte to its respective in the final 32 bit color
	return (red << fb->red_shift |
		green << fb->green_shift |
		blue << fb->blue_shift);
}

void put_pixel(framebuffer_t *fb, point_t point, color_t color) {
	put_pixel_pre_packed(fb, point, pack_color(color, fb));
}

void put_pixel_pre_packed(framebuffer_t *fb, point_t point, uint32_t color) {
	// ignore any pixels that are not on the screen
	if ((point.x < 0 || point.x >= fb->width) || (point.y < 0 || point.y >= fb->height)) {
		return;
	}

	// calculate the offset for this pixel
	size_t offset = (size_t)point.y * fb->width + (size_t)point.x;
	volatile uint32_t *pixel = (volatile uint32_t*)(fb->back_buffer + offset);
	*pixel = color; // this is just a small optimization so that we don't have to always repeatedly pack the same color
}

void clear_screen(framebuffer_t *fb, color_t color) {
	uint32_t packed_color = pack_color(color, fb);

	uint32_t height = fb->height;
	uint32_t width = fb->width;

	// we don't need to call pack_color for every pixel since they're all the same
	for (uint32_t y = 0; y < height; y++) {
		volatile uint32_t *row_loc = (volatile uint32_t*)fb->back_buffer + (y * fb->width);
		for (uint32_t x = 0; x < width; x++) {
			row_loc[x] = packed_color;
		}
	}
}

void swap_framebuffer(framebuffer_t *fb) {
	uint32_t len = fb->width*fb->height;
	for (uint32_t i = 0; i < len; i++) {
		fb->live_buffer[i] = fb->back_buffer[i];
	}
}

void swap_framebuffer_synced(framebuffer_t *fb) {
	// poll until vga graphics hits v-blank
	while (!(inb(0x3DA)&0b1000)) {}

	swap_framebuffer(fb);
}
