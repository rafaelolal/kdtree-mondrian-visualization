#ifndef __view_mondrian_h
#define __view_mondrian_h

#include "kdtree.h"
#include <vector>

/**
 * Draws points as small squares
 */
void draw_points(vector<point> pts);

/**
 * Draws the kdtree
 */
void draw_kdtree(const kdtree& tree);

/**
 * Recursively draws rectangles that represent the kdtree
 */
void draw_kdtree_rec(node* root, point p1, point p2);

/**
 * Draws a rectangle with top left at p1 and bottom right at p2
 */
void draw_rectangle(point p1, point p2);

/**
 * Handles all of the rendering and is registered as the OpenGL displayFunc and
 * is repeatedly called on keypreess
 */
void display(void);

/**
 * controls the initialization of the points, whether to display them, and quit
 */
void keypress(unsigned char key, int x, int y);

#endif