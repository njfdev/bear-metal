#ifndef _CIRCLE_H_
#define _CIRCLE_H_

#include <stddef.h>
#include <stdint.h>
#include "framebuffer.h"
#include "pixellist.h"

/*
* A helper function to mirror a point to all 8 octants for a circle
*
* @param pixels - A pointer to a pixel_list_t
* @param center - The center point_t of the circle
* @param mirror_point - The point_t to mirror to all 8 octants
* @param color - The color_t of the circle
* @return int - 1 on success, 0 on failure
*/
static int plot_octants(pixel_list_t *pixels, point_t center, point_t mirror_point, color_t color);

/*
* A function to draw a circle
*
* @param center - The center point_t of the circle
* @param radius - The radius of the circle (in px)
* @param color - The color_t of the circle
* @param thickness - The stroke width (in px)
* @param fill - Whether or not to fill the circle (0 for no, 1 for yes)
* @return pixel_list_t* - A pointer to the pixel_list_t
*/
pixel_list_t* draw_circle(point_t center, int radius, color_t color, int thickness, int fill);

#endif
