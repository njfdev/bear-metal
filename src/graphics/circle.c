#include "graphics/circle.h"

static int plot_octants(pixel_list_t *pixels, point_t center, point_t mirror_point, color_t color) {
	point_t mirrored_points[8];
	
	mirrored_points[0] = (point_t){center.x + mirror_point.x, center.y + mirror_point.y};
	mirrored_points[1] = (point_t){center.x + mirror_point.x, center.y - mirror_point.y};
	mirrored_points[2] = (point_t){center.x - mirror_point.x, center.y + mirror_point.y};
	mirrored_points[3] = (point_t){center.x - mirror_point.x, center.y - mirror_point.y};
	mirrored_points[4] = (point_t){center.x + mirror_point.y, center.y + mirror_point.x};
	mirrored_points[5] = (point_t){center.x + mirror_point.y, center.y - mirror_point.x};
	mirrored_points[6] = (point_t){center.x - mirror_point.y, center.y + mirror_point.x};
	mirrored_points[7] = (point_t){center.x - mirror_point.y, center.y - mirror_point.x};
	for (int i = 0; i < 8; i++) {
		if (!add_pixel_to_array(pixels, mirrored_points[i], color)) {
			return 0;
		}
	}
	return 1;
}

pixel_list_t* draw_circle(point_t center, int radius, color_t color, int thickness, int fill) {
	pixel_list_t *pixels = pixel_list_create();
	if (pixels == NULL) {
		return NULL;
	}

	// midpoint circle algorithm with two passes and then a scanline fill if needed
	int x = 0;
	// if we are filling and we have a thickness we don't need to draw inner circle
	int y = (thickness > 1 && fill) ? (radius + thickness) : radius;
	int err = 1 - y;

	int pixel_count = pixels->count; // we have to store before we draw anything, not after each octant draw

	while (x <= y) {
		if (fill) {
			for (int y_temp = x; y_temp <= y; y_temp++) {
				if (!plot_octants(pixels, center, (point_t){x, y_temp}, color)) {
					pixel_list_destroy(pixels);
					return NULL;
				}
			}
		} else {
			if (!plot_octants(pixels, center, (point_t){x, y}, color)) {
				pixel_list_destroy(pixels);
				return NULL;
			}
		}

		x++;
		if (err < 0) {
			err += 2 * x + 1;
		} else {
			y--;
			err += 2 * (x - y) + 1;
		}
	}
	
	if (thickness > 1 && fill) {
		// if the thickness is greater than 1 and we filled, then there's no need to draw two circles
		return pixels;
	}

	if (thickness > 1) {
		// then just plot another circle with radius + thickness and fill in between
		// it would be great if we could just recursively call, but sadly we have to do both circles at the same time so we can fill them in
		int x1 = 0;
		int y1 = radius;
		int x2 = 0;
		int y2 = radius + thickness;
		int err1 = 1 - radius;
		int err2 = 1 - (radius + thickness);
		for (int y = y1; y <= y2; y++) {
			if (!plot_octants(pixels, center, (point_t){0, y}, color)) {
				pixel_list_destroy(pixels);
				return NULL;
			}
		}

		while (x2 < y2) {
			x2++;
			if (x1 < y1) {
				x1++;
				if (err1 < 0) {
					err1 += 2 * x1 + 1;
				} else {
					y1--;
					err1 += 2 * (x1 - y1) + 1;
				}
			}
			
			if (err2 < 0) {
				err2 += 2 * x2 + 1;
			} else {
				y2--;
				err2 += 2 * (x2 - y2) + 1;
			}
			
			// now we need to fill it in
			int start_y = x2;
			if (x1 == x2 && y1 >= x2) {
				start_y = y1;
			}
			for (int y = start_y; y <= y2; y++) {
				if (!plot_octants(pixels, center, (point_t){x2, y}, color)) {
					pixel_list_destroy(pixels);
					return NULL;
				}
			}
		}
	}
	return pixels;
}
