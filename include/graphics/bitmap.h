#ifndef _BITMAP_H_
#define _BITMAP_H_

#include <stdint.h>
#include <stddef.h>
#include "framebuffer.h"

typedef struct {
	const uint8_t *data;
	uint16_t width;
	uint16_t height;
	uint16_t stride; // number of bytes in each row of the bitmap
} bitmap_t;

/*
* A function to draw a bitmap with the upper left corner at the specified point
*
* @param pixels - A pointer to a pixel_list_t
* @param bitmap - A pointer to the bitmap to be drawn
* @param loc - A point_t representing where the upper left corner of the bitmap will be drawn
* @param color - A color_t representing the color of the bitmap
* @param scale - The scale of the bitmap
* @return int - 1 on success, 0 on failure
*/
int draw_bitmap(pixel_list_t *pixels, const bitmap_t *bitmap, point_t loc, color_t color, uint8_t scale);

#endif
