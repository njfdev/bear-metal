#ifndef _POLYGON_H_
#define _POLYGON_H_

#include <stddef.h>
#include <stdint.h>
#include "framebuffer.h"
#include "line.h"
#include "quad.h"
#include "utils/math.h"

/*
* A function to draw a regular polygon with an arbitrary number of sides
*
* @param pixels - A pointer to a pixel_list_t
* @param center - The center point_t of the polygon
* @param num_sides - The number of sides on the polygon (>=2)
* @param circumradius - The distance from the center point to a vertex
* @param color - The color_t of the polygon
* @param thickness - The stroke width of the border of the polygon
* @param fill - Whether or not to fill the interior of the polygon (0 for no, 1 for yes)
* @return int - 1 on success, 0 on failure
*/
int draw_polygon_center(pixel_list_t *pixels, point_t center, int num_sides, int circumradius, color_t color, int thickness, int fill);

/*
* A function to draw a polygon with an arbitrary number of sides
*
* @param pixels - A pointer to a pixel_list_t
* @param vertices - A list of point_ts defining the vertices
* @param num_sides - The number of sides on the polygon (>= 2)
* @param color - The color_t of the polygon
* @param thickness - The stroke width of the border of the polygon
* @param fill - Whether or not to fill in the interior of the polygon (0 for no, 1 for yes)
* @return int - 1 on success, 0 on failure
*/
int draw_polygon_vertices(pixel_list_t *pixels, point_t *vertices, int num_sides, color_t color, int thickness, int fill);

#endif
