#ifndef _QUAD_H_
#define _QUAD_H_

#include <stdint.h>
#include <stddef.h>
#include "framebuffer.h"
#include "utils/math.h"

typedef struct {
	point_t top;
	float bottom_y;
	float islope;
} scan_edge_t;

/*
* A function to fill in a quadrilaterial defined by the 4 corner points
*
* @param pixels - A pixel_list_t to add pixels to
* @param corners - A list of 4 point_ts representing the corners of the quadrilateral
* @param color - The color_t of the quadrilateral
* @return int - 1 on success, 0 on failure
*/
int fill_quad(pixel_list_t *pixels, point_t corners[4], color_t color);

#endif
