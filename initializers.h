#include "kdtree.h"
#include "rtimer.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>

// to compile on both apple and unix platform
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <vector>
using namespace std;

const int WINDOW_SIZE = 500;

/* ****************************** */
/* Initializes pts with n points on two circles.  The points are in the
   range [0, WINSIZE] x [0, WINSIZE].
*/
void initialize_points_circle(vector<point>& pts, int n);
/* ****************************** */
/* Initializes pts with n points on a line.  The points are in the
   range [0, WINSIZE] x [0, WINSIZE].
*/
void initialize_points_horizontal_line(vector<point>& pts, int n);
/* ****************************** */
/* Initializes pts with n random points.  The points are in the
   range [0, WINSIZE] x [0, WINSIZE].
*/
void initialize_points_random(vector<point>& pts, int n);
/* ****************************** */
/* Initializes pts with n points on a cross-like shape.  The points are
   in the range (0,0) to (WINSIZE,WINSIZE).
*/
void initialize_points_cross(vector<point>& pts, int n);

/* ****************************** */
/* Initializes pts with n points on a tic-tac-toe board outline shape.  The
   points are in the range (0,0) to (WINSIZE,WINSIZE).
*/
void initialize_points_tic_tac_toe(vector<point>& pts, int n);

/* ****************************** */
/* Initializes pts with n points on a honeycomb outline shape.  The points are
   in the range (0,0) to (WINSIZE,WINSIZE).
*/
void initialize_points_honeycomb(vector<point>& pts, int n);

// Function to initialize points in a wave shape based on the sine function
// By Jack and Manny
void initialize_points_wave(vector<point>& pts, int n);

/* ****************************** */
/* Initializes pts with n points forming a spiral shape.
   The points are in the range [0, WINSIZE] x [0, WINSIZE].
   By David Gelinas
*/
void initialize_points_spiral(vector<point>& pts, int n);

/* ****************************** */
/* Initializes pts with n points on a heart. The points are in the
   range [0, WINSIZE] x [0, WINSIZE].
   By Leah Dichter
*/
void initialize_points_heart(vector<point>& pts, int n);