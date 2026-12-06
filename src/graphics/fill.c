#include "graphics/fill.h"

int fill_polygon(pixel_list_t *pixels, point_t *vertices, int num_sides, color_t color) {
    scan_edge_t edges[num_sides];
    int edge_count = 0;
    float top_y = vertices[0].y;
    float bottom_y = vertices[0].y;

    for (int i = 0; i < num_sides; i++) {
        // loop through pairs of points to construct edges
        point_t a = vertices[i];
        point_t b = vertices[(i + 1) % num_sides];

        if (a.y == b.y) {
            // we don't care abt this edge
            continue;
        }

        if (a.y > b.y) {
            point_t temp = a;
            a = b;
            b = temp;
        }
        
        float dx = (float)b.x - (float)a.x;
        float dy = (float)b.y - (float)a.y;		
        edges[edge_count] = (scan_edge_t){a, b.y, dx / dy};
        edge_count++;

        if (a.y < top_y) {
            top_y = a.y;
        }
        if (b.y > bottom_y) {
            bottom_y = b.y;
        }
    }

    for (int y = top_y; y < bottom_y; y++) {	
        // loop through each y value in the quadrilateral
        float left = 100000.0f; // arbitrarily large
        float right = 0.0f;
        for (int i = 0; i < edge_count; i++) { 
            scan_edge_t *edge = &edges[i];
            if (y < edge->top.y || y >= edge->bottom_y) {
                continue;
            }

            float x = edge->top.x + (y - edge->top.y) * edge->islope;
            if (x < left) {
                left = x;
            }
            if (x > right) {
                right = x;
            }
        }
        
        for (int x = left; x < right; x++) {
            if (!add_pixel_to_array(pixels, (point_t){x, y}, color)) {
                return 0;
            }
        }
    }
    return 1;
}