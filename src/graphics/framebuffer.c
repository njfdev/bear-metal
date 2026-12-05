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
		.alpha_shift = 24
	};
	return fb;
}

uint32_t pack_color(color_t color, framebuffer_t *fb) {
	// cast everything to 32 bit ints
	uint32_t red = (uint32_t)color.r;
	uint32_t green = (uint32_t)color.g;
	uint32_t blue = (uint32_t)color.b;
	uint32_t alpha = (uint32_t)color.a;
	
	// shift each byte to its respective in the final 32 bit color
	return (red << fb->red_shift |
		green << fb->green_shift |
		blue << fb->blue_shift |
		alpha << fb->alpha_shift);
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

void draw_pixel_array_at(framebuffer_t *fb, draw_item_t *item) {
	pixel_list_t *pixels = item->shape;
	if (pixels->count == 0) {
		return;
	}
	color_t prev = pixels->pixels[0].color;
	uint32_t packed_prev = pack_color(prev, fb);
	for (int i = 0; i < pixels->count; i++) {
		color_t color = pixels->pixels[i].color;
		// check if the color is the same -- start with alpha since most likely to be different
		point_t shifted = (point_t){pixels->pixels[i].pixel.x + item->origin.x, pixels->pixels[i].pixel.y + item->origin.y};
		if (color.a == prev.a && color.r == prev.r && color.g == prev.g && color.b == prev.b) {
			put_pixel_pre_packed(fb, shifted, packed_prev);
		} else {
			put_pixel(fb, shifted, color);
			prev = color;
			packed_prev = pack_color(prev, fb);
		}
	}
}

void draw_pixel_array(framebuffer_t *fb, pixel_list_t *pixels) {
	draw_item_t item = (draw_item_t){.shape = pixels, .origin = (point_t){0, 0}};
	draw_pixel_array_at(fb, &item); // just draw with origin at 0, 0
}

void draw_scene(framebuffer_t *fb, color_t background, draw_item_t *items, size_t count) {
	clear_screen(fb, background);
	for (int i = 0; i < count; i++) {
		draw_pixel_array_at(fb, &(items[i]));
	}
}

void clear_pixel_array(pixel_list_t *pixels) {
	pixels->count = 0;
}

int add_pixel_to_array(pixel_list_t *pixels, point_t point, color_t color) {
	if (pixels->count >= pixels->capacity) {
		// we need to realloc to increase the size here
		pixel_t *temp = realloc(pixels->pixels, 2 * pixels->capacity * sizeof(pixel_t));
		if (temp == NULL) {
			return 0;
		}
		pixels->pixels = temp;
		pixels->capacity *= 2;
	}
	pixel_t pixel = (pixel_t){.pixel = point, .color = color};
	pixels->pixels[pixels->count] = pixel;
	pixels->count++;
	return 1;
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

pixel_list_t *pixel_list_create(void) {
	pixel_list_t *pixels = malloc(sizeof(pixel_list_t*));
	if (pixels == NULL) {
		return NULL;
	}

	pixel_t* list = malloc(sizeof(pixel_t));
	if (list == NULL) {
		return NULL;
	}

	*pixels = (pixel_list_t){.pixels = list, .capacity = 1, .count = 0};
	return pixels;
}

void pixel_list_destroy(pixel_list_t *pixels) {
	if (pixels == NULL) {
		return;
	}

	free(pixels->pixels);
	free(pixels);
}