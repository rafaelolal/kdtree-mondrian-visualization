/**
 * view_mondrian.cpp
 *
 * Colors in the kdtree of the points in mondrian style
 */

#include "view_mondrian.h"
#include "initializers.h"
#include "kdtree.h"
#include "rtimer.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <vector>

// to compile on both apple and unix platform
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

using namespace std;

int TRANSPARENT = 0;
GLfloat magenta[3] = {1.0, 0.0, 1.0};
GLfloat red[3] = {0.960, 0.062, 0.058};
GLfloat blue[3] = {0.047, 0.518, 0.765};
GLfloat yellow[3] = {0.980, 0.894, 0.090};
GLfloat white[3] = {0.953, 0.953, 0.953};
GLfloat black[3] = {0.0, 0.0, 0.0};

// used to randomly choose colors with certain proportions
// could be more clever, but no need to over engineer
int COLOR_COUNT = 15;
GLfloat* COLOR_FREQ[] = {red,    blue,   black, black, yellow,
                         yellow, yellow, white, white, white,
                         white,  white,  white, white, white};

// the pattern to initialize the points
int INIT_MODE = 0;
int INIT_CHOICES = 9;

// globals
// needed for the glut redisplay on point initialization
int SHOW_POINTS = 0;
int SHOW_COORDINATES = 0;
int N;
vector<point> POINTS;
kdtree KDTREE;

/* ****************************** */
int main(int argc, char** argv) {
  if (argc != 2) {
    printf("./mondrian [n]\n\n"
           "Parameters:\n"
           "  n  The number of points in the kdtree\n"
           "Example:\n"
           "  ./mondrian 100\n"
           "Keyboard commands:\n"
           "  i: change point initializer\n"
           "  o: show coordinates of points\n"
           "  p: show points and hide mondrian\n");
    exit(1);
  }

  N = atoi(argv[1]);
  printf("N=%d\n", N);
  assert(N > 0);

  // start the rendering
  /* initialize GLUT  */
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
  glutInitWindowSize(WINDOW_SIZE, WINDOW_SIZE);
  glutInitWindowPosition(100, 100);
  glutCreateWindow(argv[0]);

  /* register callback functions */
  glutDisplayFunc(display);
  glutKeyboardFunc(keypress);

  /* init GL */
  /* set background color black*/
  glClearColor(0, 0, 0, 0);
  // enable blending
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  /* give control to event handler */
  glutMainLoop();
  return 0;
}

void display(void) {
  glClear(GL_COLOR_BUFFER_BIT);
  // clear all modeling transformations
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  /* The default GL window is [-1,1]x[-1,1]x[-1,1] with the origin in
     the center. The camera is at (0,0,0) looking down negative
     z-axis.

     The points are in the range [0, WINSIZE] x [0, WINSIZE] so they
     need to be mapped to [-1,1]x [-1,1] */
  // then scale the points to [0,2]x[0,2]
  glScalef(2.0 / WINDOW_SIZE, 2.0 / WINDOW_SIZE, 1.0);
  // first translate the points to [-WINDOW_SIZE/2, WINDOW_SIZE/2]
  glTranslatef(-WINDOW_SIZE / 2, -WINDOW_SIZE / 2, 0);

  if (SHOW_POINTS) {
    draw_points(POINTS);
  }
  draw_kdtree(KDTREE);

  /* execute the drawing commands */
  glFlush();
}

void draw_kdtree(const kdtree& tree) {
  // top left
  point p1 = {0, WINDOW_SIZE};
  // bottom right
  point p2 = {WINDOW_SIZE, 0};
  // p1 and p2 are the box that covers the root of the kdtree
  draw_kdtree_rec(tree.root, p1, p2);
}

void draw_kdtree_rec(node* root, point p1, point p2) {
  if (root == nullptr) {
    return;
  }

  // find the top left and bottom right points of the rectangle of a leaf on the
  // fly
  if (root->type == LEAF) {
    draw_rectangle(p1, p2);
  } else if (root->type == VERTICAL) {
    // cut is vertical and moving left
    // bring p2 to the left
    point left = {root->p.x, p2.y};
    draw_kdtree_rec(root->left, p1, left);

    // bring p1 to the right
    point right = {root->p.x, p1.y};
    draw_kdtree_rec(root->right, right, p2);
  } else if (root->type == HORIZONTAL) {
    // cut is horizontal and moving down
    // bring p1 to the bottom
    point bottom = {p1.x, root->p.y};
    draw_kdtree_rec(root->left, bottom, p2);

    // bring p2 to the top
    point top = {p2.x, root->p.y};
    draw_kdtree_rec(root->right, p1, top);
  }
}

void draw_rectangle(point p1, point p2) {
  int color = rand() % (COLOR_COUNT - 1);
  GLfloat* c = COLOR_FREQ[color];
  float alpha = TRANSPARENT ? 0.3 : 1.0;
  glColor4f(c[0], c[1], c[2], alpha);

  // draw the filled rectangle
  glBegin(GL_POLYGON);
  glVertex2f(p1.x, p1.y);
  glVertex2f(p2.x, p1.y);
  glVertex2f(p2.x, p2.y);
  glVertex2f(p1.x, p2.y);
  glEnd();

  glColor4f(black[0], black[1], black[2], alpha);
  glLineWidth(5);
  // draw the black border
  glBegin(GL_LINE_LOOP);
  glVertex2f(p1.x, p1.y);
  glVertex2f(p2.x, p1.y);
  glVertex2f(p2.x, p2.y);
  glVertex2f(p1.x, p2.y);
  glEnd();

  // reset line width
  glLineWidth(1);
}

void keypress(unsigned char key, int x, int y) {
  switch (key) {
  case 'q':
    exit(0);
    break;

  case 'p':
    SHOW_POINTS = !SHOW_POINTS;
    break;

  case 'o':
    SHOW_COORDINATES = !SHOW_COORDINATES;
    break;

  case 'u':
    TRANSPARENT = !TRANSPARENT;
    break;

  case 'i':
    switch (INIT_MODE) {
    case 0:
      initialize_points_circle(POINTS, N);
      break;
    case 1:
      initialize_points_cross(POINTS, N);
      break;
    case 2:
      initialize_points_horizontal_line(POINTS, N);
      break;
    case 3:
      initialize_points_random(POINTS, N);
      break;
    case 4:
      initialize_points_tic_tac_toe(POINTS, N);
      break;
    case 5:
      initialize_points_honeycomb(POINTS, N);
      break;
    case 6:
      initialize_points_wave(POINTS, N);
      break;
    case 7:
      initialize_points_spiral(POINTS, N);
      break;
    case 8:
      initialize_points_heart(POINTS, N);
      break;
    } // switch
    INIT_MODE = (INIT_MODE + 1) % INIT_CHOICES;
  } // switch (key)

  if (POINTS.size() > 0) {
    Rtimer rt1;
    rt_start(rt1);
    build_kdtree(POINTS, &KDTREE);
    rt_stop(rt1);

    // print the timing
    char buf[1024];
    rt_sprint(buf, rt1);
    printf("kdtree time: %s\n\n", buf);

    print_kdtree(&KDTREE);
  }

  // we changed stuff, so we need to tell GL to redraw
  glutPostRedisplay();
} // keypress

void draw_points(vector<point> points) {
  glColor3fv(magenta);
  glPointSize(3);

  for (int i = 0; i < points.size(); i++) {
    glBegin(GL_POINTS);
    glVertex2f(points[i].x, points[i].y);
    glEnd();

    // write coordinates on a slight offset of 2
    // if (SHOW_COORDINATES) {
    //   glRasterPos2f(points[i].x + 1, points[i].y + 1);
    //   // converted to int because it is less cluttered than having the
    //   decimals string coord = "(" + to_string((int)points[i].x) + "," +
    //                  to_string((int)points[i].y) + ")";
    //   for (char c : coord) {
    //     glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, c);
    //   }
    // }
  }
}
