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
		scan_edge_t edges[num_sides];
		int edge_count = 0;
		float top_y = vertices[0].y;
		float bottom_y = vertices[0].y;

		for (int i = 0; i < num_sides; i++) {
			// loop through pairs of points to construct edges
			point_t a = vertices[i];
			point_t b = vertices[(i + 1) % num_sides];

			if (a.y == b.y) {
				// we don't care abt this edge
				continue;
			}

			if (a.y > b.y) {
				point_t temp = a;
				a = b;
				b = temp;
			}
			
			float dx = (float)b.x - (float)a.x;
			float dy = (float)b.y - (float)a.y;		
			edges[edge_count] = (scan_edge_t){a, b.y, dx / dy};
			edge_count++;

			if (a.y < top_y) {
				top_y = a.y;
			}
			if (b.y > bottom_y) {
				bottom_y = b.y;
			}
		}

		for (int y = top_y; y < bottom_y; y++) {	
			// loop through each y value in the quadrilateral
			float left = 100000.0f; // arbitrarily large
			float right = 0.0f;
			for (int i = 0; i < edge_count; i++) { 
				scan_edge_t *edge = &edges[i];
				if (y < edge->top.y || y >= edge->bottom_y) {
					continue;
				}

				float x = edge->top.x + (y - edge->top.y) * edge->islope;
				if (x < left) {
					left = x;
				}
				if (x > right) {
					right = x;
				}
			}
			
			for (int x = left; x < right; x++) {
				if (!add_pixel_to_array(pixels, (point_t){x, y}, color)) {
					pixel_list_destroy(pixels);
					return NULL;
				}
			}
		}
	}
	return pixels;
}
