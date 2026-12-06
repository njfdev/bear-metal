#include "graphics/pixellist.h"

void draw_pixel_array_at(framebuffer_t *fb, draw_item_t *item) {
	pixel_list_t *pixels = item->shape;
	if (pixels->count == 0) {
		return;
	}
	color_t prev = pixels->pixels[0].color;
	uint32_t packed_prev = pack_color(prev, fb);
	for (int i = 0; i < pixels->count; i++) {
		color_t color = pixels->pixels[i].color;
		// check if the color is the same -- this might not actually be faster but idk
		point_t shifted = (point_t){pixels->pixels[i].pixel.x + item->origin.x, pixels->pixels[i].pixel.y + item->origin.y};
		if (color.r == prev.r && color.g == prev.g && color.b == prev.b) {
			put_pixel_pre_packed(fb, shifted, packed_prev);
		} else {
			put_pixel(fb, shifted, color);
			prev = color;
			packed_prev = pack_color(prev, fb);
		}
	}
}

void draw_scene(framebuffer_t *fb, color_t background, draw_item_t *items, size_t count) {
	clear_screen(fb, background);
	for (int i = 0; i < count; i++) {
		draw_pixel_array_at(fb, &(items[i]));
	}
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
