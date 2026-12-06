#ifndef _LINE_H_
#define _LINE_H_

#include <stdint.h>
#include <stddef.h>
#include "framebuffer.h"
#include "utils/math.h"
#include "graphics/fill.h"
#include "os/alloc.h"
#include "pixellist.h"

/*
* A function to draw a 1px wide line with no antialiasing
*
* @param start - A point_t representing the starting point of the line
* @param end - A point_t representing the end point of the line
* @param color - The color_t to draw the line
* @param pixel_list_t* - A pointer to the created pixel_list_t
*/
static pixel_list_t* draw_line_bresenham(point_t start, point_t end, color_t color);

/*
* A function to find the four corners of a quadrilateral representing a line with thickness > 1
*
* @param start - The start point_t of the line
* @param end - The end point_t of the line
* @param thickness - The thickness of the line (in px)
* @return void - Modifies the list in place to create the 4 Points
*/
static void find_quad_corners(point_t start, point_t end, int thickness, point_t corners[4]);

/*
* A function to draw a line on the provided frame buffer
*
* @param start - A point_t representing the starting point of the line
* @param end - A point_t representing the end point of the line
* @param color - The color_t to draw the line
* @param thickness - The thickness of the line (in px)
* @return pixel_list_t* - A pointer to the created pixel_list_t
*/
pixel_list_t* draw_line(point_t start, point_t end, color_t color, int thickness);

#endif
