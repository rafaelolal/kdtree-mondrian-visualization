#ifndef __kdtree_h
#define __kdtree_h

#include <vector>

using namespace std;

struct point {
  double x;
  double y;
};

struct node {
  point p;
  int type;
  // left/bottom
  node* left;
  // right/top
  node* right;
};

struct kdtree {
  node* root;
  // number of leaves/points
  int n;
  int height;
};

enum CutType { VERTICAL, HORIZONTAL, LEAF };

/**
 * Builds a kdtree from the given points. Is a wrapper for build_kdtree_rec.
 */
void build_kdtree(const vector<point>& points, kdtree* tree);

/**
 * Builds a kdtree from the given points recursively, maintaining them in sorted
 * order
 * Returns the root of the kdtree
 *
 * I found a clever way to make the code look cleaner by swapping the order in
 * which the x-sorted and y-sorted points are passed in at every call. The code
 * might look a bit unfamiliar first, but I believe it is a good design choice.
 */
node* build_kdtree_rec(vector<point>& points, vector<point>& other_points,
                       int cut_type);

/**
 * Initializes a new node with the given point and type.
 * Returns the new node
 */
node* create_node(point p, int type);

/**
 * Compare function for sorting 2d points lexicographically by (x, y)
 * Returns true if a is less than b.
 */
bool leftToRightCmp(const point& a, const point& b);

/**
 * Compare function for sorting 2d points lexicographically by (y, x)
 * Returns true if a is less than b.
 */
bool bottomToTopCmp(const point& a, const point& b);

/**
 * Prints the kdtree in level order.
 */
void print_kdtree(kdtree* tree);

/**
 * Prints the attributes of the kdtree
 */
void print_kdtree_info(kdtree* tree);

/**
 * Prints the attributes of a node taking in consideration its type
 */
void print_node(node* node);

#endif
