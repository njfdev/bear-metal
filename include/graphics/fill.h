#ifndef _FILL_H_
#define _FILL_H_

#include <stddef.h>
#include <stdint.h>
#include "graphics/framebuffer.h"
#include "pixellist.h"

typedef struct {
	point_t top;
	float bottom_y;
	float islope;
} scan_edge_t;

/*
* A function to fill in a polygon
*
* @param pixels - A pointer to a pixel_list_t to draw on
* @param vertices - A list of point_t representing the vertices
* @param num_sides - The number of sides (and vertices) of the polygon
* @param color - The color to fill it in with
*/
int fill_polygon(pixel_list_t *pixels, point_t *vertices, int num_sides, color_t color);

#endif