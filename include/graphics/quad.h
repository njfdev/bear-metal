#ifndef _QUAD_H_
#define _QUAD_H_

#include <stdint.h>
#include <stddef.h>
#include "framebuffer.h"
#include "utils/math.h"
#include "os/alloc.h"

typedef struct {
	point_t top;
	float bottom_y;
	float islope;
} scan_edge_t;

/*
* A function to fill in a quadrilaterial defined by the 4 corner points
*
* @param corners - A list of 4 point_ts representing the corners of the quadrilateral
* @param color - The color_t of the quadrilateral
* @return pixel_list_t - A pointer to the created pixel_list_t
*/
pixel_list_t* fill_quad(point_t corners[4], color_t color);

#endif
