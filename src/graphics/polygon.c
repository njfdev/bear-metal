#include "graphics/polygon.h"

pixel_list_t* draw_polygon_center(point_t center, int num_sides, int circumradius, color_t color, int thickness, int fill) {
	// TODO: Fix thicker lines not being drawn correctly at vertices
	// we just need to calculate each point and then draw lines between them
	point_t vertices[num_sides];
	float angle_mult = (4.0f * HALF_PI) / num_sides;
	for (int i = 1; i <= num_sides; i++) {
		float angle = angle_mult * i;
		int y = (int)(sin(angle) * circumradius + center.y);
		int x = (int)(sin(angle + HALF_PI) * circumradius + center.x);
		vertices[i - 1] = (point_t){x, y};
	}	
	return draw_polygon_vertices(vertices, num_sides, color, thickness, fill);
}

pixel_list_t* draw_polygon_vertices(point_t *vertices, int num_sides, color_t color, int thickness, int fill) {
	pixel_list_t *pixels = pixel_list_create();
	if (pixels == NULL) {
		return NULL;
	}

	int pixel_count = pixels->count;

	for (int i = 0; i < num_sides; i++) {
		if (!draw_line(vertices[i], vertices [(i + 1) % num_sides], color, thickness)) {
			pixel_list_destroy(pixels);
			return NULL;
		}
	}

	if (fill) {	
		fill_polygon(pixels, vertices, num_sides, color);
	}
	return pixels;
}
