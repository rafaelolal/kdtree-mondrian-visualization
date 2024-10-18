#include "initializers.h"
#include "kdtree.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// to compile on both apple and unix platform
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <vector>

using namespace std;

// window size for the graphics window
// defined in initializers.h
// const int WINDOW_SIZE = 500;

/* ****************************** */
/* Initializes pts with n points on two circles.  The points are in the
   range [0, WINSIZE] x [0, WINSIZE].
*/
void initialize_points_circle(vector<point>& pts, int n) {
  printf("\ninitialize points circle\n");
  // clear the vector just to be safe
  pts.clear();
  n = n / 2; // we'll generaate two circles, n/2 points each
  double step = 2 * M_PI / n;
  double radius = 100.0;
  point p;
  for (int i = 0; i < n; i++) {
    p.x = WINDOW_SIZE / 2.0 + radius * cos(i * step);
    p.y = WINDOW_SIZE / 2.0 + radius * sin(i * step);
    pts.push_back(p);
  }
  radius /= 2.0;
  for (int i = 0; i < n; i++) {
    p.x = WINDOW_SIZE / 2.0 + radius * cos(i * step);
    p.y = WINDOW_SIZE / 2.0 + radius * sin(i * step);
    pts.push_back(p);
  }
}

/* ****************************** */
/* Initializes pts with n points on a line.  The points are in the
   range [0, WINSIZE] x [0, WINSIZE].
*/
void initialize_points_horizontal_line(vector<point>& pts, int n) {
  printf("\ninitialize points line\n");
  // clear the vector just to be safe
  pts.clear();
  point p;
  for (int i = 0; i < n; i++) {
    p.x = 0.3 * WINDOW_SIZE / 2.0 +
          (random() / (double)RAND_MAX) * (0.7 * WINDOW_SIZE);
    p.y = WINDOW_SIZE / 2.0;
    pts.push_back(p);
  }
}

/* ****************************** */
/* Initializes pts with n random points.  The points are in the
   range [0, WINSIZE] x [0, WINSIZE].
*/
void initialize_points_random(vector<point>& pts, int n) {
  // clear the vector just to be safe
  pts.clear();
  point p;
  for (int i = 0; i < n; i++) {
    p.x = 0.3 * WINDOW_SIZE / 2.0 +
          (random() / (double)RAND_MAX) * (0.7 * WINDOW_SIZE);
    p.y = 0.3 * WINDOW_SIZE / 2.0 +
          (random() / (double)RAND_MAX) * (0.7 * WINDOW_SIZE);
    pts.push_back(p);
  }
}

/* ****************************** */
/* Initializes pts with n points on a cross-like shape.  The points are
   in the range (0,0) to (WINSIZE,WINSIZE).
*/
void initialize_points_cross(vector<point>& pts, int n) {
  printf("\ninitialize points cross\n");
  // clear the vector just to be safe
  pts.clear();
  point p;
  for (int i = 0; i < n; i++) {
    if (i % 2 == 0) {
      p.x = 0.3 * WINDOW_SIZE / 2.0 +
            (random() / (double)RAND_MAX) * (0.7 * WINDOW_SIZE);
      p.y = (random() / (double)RAND_MAX) * (0.7 * WINDOW_SIZE / 5.0);
      p.y += (1 - 0.7 / 5.0) * WINDOW_SIZE / 2.0;
    };
    if (i % 2 == 1) {
      p.x = (random() / (double)RAND_MAX) * (0.7 * WINDOW_SIZE / 5.0);
      p.x += (1 - 0.7 / 5.0) * WINDOW_SIZE / 2.0;
      p.y = 0.3 * WINDOW_SIZE / 2.0 +
            (random() / (double)RAND_MAX) * (0.7 * WINDOW_SIZE);
    }
    pts.push_back(p);
  } // for i
}

/* ****************************** */
/* Initializes pts with n points on a tic-tac-toe board outline shape.  The
   points are in the range (0,0) to (WINSIZE,WINSIZE).
*/
void initialize_points_tic_tac_toe(vector<point>& pts, int n) {
  printf("\ninitialize points tic-tac-toe\n");
  // clear the vector just to be safe
  pts.clear();
  point p;
  double step = WINDOW_SIZE / 3.0;
  double border = WINDOW_SIZE / 10.0;
  // vertical lines
  for (int i = 0; i < n / 4; i++) {
    // first vertical line
    p.x = step;
    p.y = border + (WINDOW_SIZE - 2 * border) * i / (n / 4.0 - 1);
    pts.push_back(p);
    // second vertical line
    p.x = 2 * step;
    pts.push_back(p);
  }
  // horizontal lines
  for (int i = 0; i < n / 4; i++) {
    // first horizontal line
    p.x = border + (WINDOW_SIZE - 2 * border) * i / (n / 4.0 - 1);
    p.y = step;
    pts.push_back(p);
    // second horizontal line
    p.y = 2 * step;
    pts.push_back(p);
  }
}

/* ****************************** */
/* Initializes pts with n points on a honeycomb outline shape.  The points are
   in the range (0,0) to (WINSIZE,WINSIZE).
*/
void initialize_points_honeycomb(vector<point>& pts, int n) {
  printf("\ninitialize points honeycomb\n");
  // clear the vector just to be safe
  pts.clear();
  if (n < 6) {
    printf("n must be at least 6\n");
    return;
  }
  point p;
  double step = WINDOW_SIZE / 3.0;
  // center of the honeycomb
  double centerX = WINDOW_SIZE / 2.0;
  double centerY = WINDOW_SIZE / 2.0;
  // generate points for the hexagon
  for (int i = 0; i < n; i++) {
    double angle = 2 * M_PI * i / n;
    if (i % (n / 6) == 0) {
      // Corner points
      p.x = centerX + step * cos(angle);
      p.y = centerY + step * sin(angle);
    } else {
      // points along the edges
      double t = (i % (n / 6)) / (double)(n / 6);
      int corner = i / (n / 6);
      double x1 = centerX + step * cos(2 * M_PI * corner / 6);
      double y1 = centerY + step * sin(2 * M_PI * corner / 6);
      double x2 = centerX + step * cos(2 * M_PI * (corner + 1) / 6);
      double y2 = centerY + step * sin(2 * M_PI * (corner + 1) / 6);
      p.x = x1 + t * (x2 - x1);
      p.y = y1 + t * (y2 - y1);
    }
    pts.push_back(p);
  }
}

// Function to initialize points in a wave shape based on the sine function
// By Jack and Manny
void initialize_points_wave(vector<point>& pts, int n) {
  printf("\ninitialize points wave\n");
  // clear the vector just to be safe
  pts.clear();
  double step = (double)WINDOW_SIZE / n;
  double amplitude = 100.0; // Height of the wave
  double frequency = 0.1;   // Controls the number of waves
  point p;
  for (int i = 0; i < n; ++i) {
    p.x = i * step;
    p.y = WINDOW_SIZE / 2.0 + amplitude * sin(frequency * p.x);
    pts.push_back(p);
  }
}

/* ****************************** */
/* Initializes pts with n points forming a spiral shape.
   The points are in the range [0, WINSIZE] x [0, WINSIZE].
   By David Gelinas
*/
void initialize_points_spiral(vector<point>& pts, int n) {
  printf("\ninitialize points spiral\n");
  pts.clear();
  double centerX = WINDOW_SIZE / 2.0; // center of circle
  double centerY = WINDOW_SIZE / 2.0; // center of circle
  double theta_increment = 1 / M_PI;  // angle increment for the spiral
  double max_radius =
      WINDOW_SIZE / 2.5; // maximum radius to keep the spiral within bounds
  double radius_increment =
      max_radius / (n / 10.0); // increment based on number of points
  for (int i = 0; i < n; i++) {
    double theta = i * theta_increment * 0.5; // angle increases as i increases
    double radius =
        radius_increment * i * 0.1; // scale the radius to keep it spiral-like
    radius = fmin(radius,
                  max_radius); // ensures the radius doesn't exceed the boundary
    point p;
    p.x = centerX + radius * cos(theta);
    p.y = centerY + radius * sin(theta);
    pts.push_back(p);
  }
}

/* ****************************** */
/* Initializes pts with n points on a heart. The points are in the
   range [0, WINSIZE] x [0, WINSIZE].
   By Leah Dichter
*/
void initialize_points_heart(vector<point>& pts, int n) {
  printf("\ninitialize points heart\n");
  pts.clear();
  double step = WINDOW_SIZE / (double)n;
  point p;
  for (int i = 0; i < n; i++) {
    double t = step * i;
    p.x = (16 * pow(sin(t), 3)) * WINDOW_SIZE / 50.0 + WINDOW_SIZE / 2.0;
    p.y = (13 * cos(t) - 5 * cos(2 * t) - 2 * cos(3 * t) - cos(4 * t)) *
              WINDOW_SIZE / 50.0 +
          WINDOW_SIZE / 2.0;
    pts.push_back(p);
  }
}
