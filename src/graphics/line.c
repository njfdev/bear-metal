#include "graphics/line.h"

static pixel_list_t* draw_line_bresenham(point_t start, point_t end, color_t color) {
	pixel_list_t *pixels = pixel_list_create();
	if (pixels == NULL) {
		return NULL;
	}

	int x = (int)start.x;
	int y = (int)start.y;
	int dx = (int)(end.x - start.x);
	int dy = (int)(end.y - start.y);
	int step_x = dx < 0 ? -1 : 1;
	int step_y = dy < 0 ? -1 : 1;
	dx = abs(dx);
	dy = abs(dy);
	int error = dx - dy;
	
	int pixel_count = pixels->count;
	while (1) {
		if (!add_pixel_to_array(pixels, (point_t){x, y}, color)) {
			pixel_list_destroy(pixels);
			return NULL;
		}

		if (x == end.x && y == end.y) {
			break;
		}
		
		int double_err = 2 * error;
		
		if (double_err >= -dy) {
			// this means we move in x
			x += step_x;	
			error -= dy;
		}
		if (double_err <= dx) {
			y += step_y;
			error += dx;
		}
	}

	return pixels;
}

static void find_quad_corners(point_t start, point_t end, int thickness, point_t corners[4]) {	
	int dx = end.x - start.x;
	int dy = end.y - start.y;

	// in this case, we rly want to draw a filled in rect
	// the math is really annoying here, and we don't have a square root function - we can use quake III inverse square root video thingy					      // we want 1/sqrt(m^2 + 1) which is equivalent to dx/sqrt(dx^2 + dy^2) so no float division
	float val = dx * dx + dy * dy;
	float isqrt = inverse_sqrt(val);
	float c = abs(dx) * isqrt;
	float mc = sgn(dx) * dy * isqrt;
	float d = thickness / 2.0f;
	
	// now we just create the points
	int x1, x2, x3, x4;
	int y1, y2, y3, y4;
	if (dx == 0) {
		// line 1
		x1 = round(start.x + d);
		y1 = start.y;
		x2 = round(end.x + d);
		y2 = end.y;

		// line 2
		x3 = round(start.x - d);
		y3 = start.y;
		x4 = round(end.x - d);
		y4 = end.y;
	} else {
		// line 1
		x1 = round(start.x + d * mc);
		y1 = round(start.y - d * c);
		x2 = round(end.x + d * mc);
		y2 = round(end.y - d * c);
		
		// line 2
		x3 = round(start.x - d * mc);
		y3 = round(start.y + d * c);
		x4 = round(end.x - d * mc);
		y4 = round(end.y + d * c);
	}

	corners[0] = (point_t){x1, y1};
	corners[1] = (point_t){x2, y2};
	corners[2] = (point_t){x4, y4};
	corners[3] = (point_t){x3, y3};
}

pixel_list_t* draw_line(point_t start, point_t end, color_t color, int thickness) {
	if (thickness > 1) {
		point_t corners[4]; 
		find_quad_corners(start, end, thickness, corners);
		pixel_list_t *pixels = pixel_list_create();
		if (pixels == NULL) {
			return NULL;
		}

		fill_polygon(pixels, corners, 4, color);
		return pixels;
	} else {
		return draw_line_bresenham(start, end, color);
	}
}
