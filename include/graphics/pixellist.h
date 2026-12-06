#ifndef _PIXELLIST_H_
#define _PIXELLIST_H_

#include "framebuffer.h"

typedef struct {
	point_t pixel;
	color_t color;
} pixel_t;

typedef struct {
	pixel_t *pixels;
	size_t capacity;
	size_t count;
} pixel_list_t;

typedef struct {
	pixel_list_t *shape;
	point_t origin;
} draw_item_t;

/*
* A function to draw a pixel_list_t with the origin shifted
*
* @param fb - A pointer to the frame buffer
* @param item - A pointer to a draw_item_t (pixel_list_t + origin point_t)
*/
void draw_pixel_array_at(framebuffer_t *fb, draw_item_t *item);

/*
* A function to draw an entire scene to the screen
*
* @param fb - A pointer to the frame buffer
* @param background - The background color_t
* @param items - A pointer to the list of draw_item_ts to draw
* @param count - The number of items to be drawn
*/
void draw_scene(framebuffer_t *fb, color_t background, draw_item_t *items, size_t count);

/*
* A helper function to add a pixel to a pixel_list_t
* 
* @param pixels - The pixel_list_t
* @param point - The point_t to add
* @param color - The color_t of the point_t
* @return int - 1 on success, 0 on failure
*/
int add_pixel_to_array(pixel_list_t *pixels, point_t point, color_t color);

/*
* Creates a pixel_list_t
* 
* @return pixel_list_t* - A pointer to the pixel_list_t
*/
pixel_list_t *pixel_list_create(void);

/*
* Destroys and frees a pixel_list_t
*
* @param pixels - Pointer to the pixel_list_t
*/
void pixel_list_destroy(pixel_list_t *pixels);

#endif