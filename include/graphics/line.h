#ifndef _LINE_H_
#define _LINE_H_

#include <stdint.h>
#include <stddef.h>
#include "framebuffer.h"
#include "utils/math.h"
#include "quad.h"

/*
* A function to draw a 1px wide line with no antialiasing
*
* @param pixels - A pixel_list_t to keep track of pixels that need to be drawn
* @param start - A point_t representing the starting point of the line
* @param end - A point_t representing the end point of the line
* @param color - The color_t to draw the line
* @param int - 1 on success, 0 on failure
*/
static int draw_line_bresenham(pixel_list_t *pixels, point_t start, point_t end, color_t color);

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
* @param pixels - A pixel_list_t to keep track of pixels that need to be drawn
* @param start - A point_t representing the starting point of the line
* @param end - A point_t representing the end point of the line
* @param color - The color_t to draw the line
* @param thickness - The thickness of the line (in px)
* @return int - 1 on success, 0 on failure
*/
int draw_line(pixel_list_t *pixels, point_t start, point_t end, color_t color, int thickness);

#endif
