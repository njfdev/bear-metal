#ifndef _FONT_H_
#define _FONT_H_

#include <stdint.h>
#include <stddef.h>
#include "framebuffer.h"
#include "bitmap.h"

// define some constants
#define FONT_FIRST 32
#define FONT_LAST 126
#define FONT_WIDTH 8
#define FONT_HEIGHT 16

// define which pixels in the 8x16 grid should be on for each character (this is genuinely one of the worst things ive ever had to do)
extern const uint8_t font[95][FONT_HEIGHT];

/*
* A function to draw a string of text to the screen
*
* @param pixels - A pointer to a pixel_list_t
* @param text - A C-String of text to drawn
* @param loc - The starting point_t of the text (upper left corner of first char)
* @param color - The color_t of the text
* @param scale - The scale of the text (default is 8x16px)
* @return int - 1 on success, 0 on failure
*/
int draw_text(pixel_list_t *pixels, char *text, point_t loc, color_t color, uint8_t scale);

#endif
