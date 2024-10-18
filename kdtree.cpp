/**
 * kdtree.cpp
 *
 * Implementation of the kdtree data structure and its methods.
 */

#include "kdtree.h"
#include <assert.h>
#include <queue>
#include <stdio.h>
#include <stdlib.h>
#include <vector>

using namespace std;

void build_kdtree(const vector<point>& points, kdtree* tree) {
  vector<point> xpoints(points);
  vector<point> ypoints(points);
  sort(xpoints.begin(), xpoints.end(), leftToRightCmp);
  sort(ypoints.begin(), ypoints.end(), bottomToTopCmp);

  tree->root = build_kdtree_rec(xpoints, ypoints, VERTICAL);
  tree->n = points.size();
  tree->height = ceil(log2(points.size()));
}

node* build_kdtree_rec(vector<point>& points, vector<point>& other_points,
                       int cut_type) {

  if (points.size() != other_points.size()) {
    printf("points.size() != other_points.size() in build_kdtree_rec\n");
    printf("This is caused by overlapping points. Your `N` is probably too big "
           "or the initializer algorithm is bad!\n");
    exit(1);
  };

  if (points.empty())
    return nullptr;

  if (points.size() == 1) {
    return create_node(points[0], LEAF);
  }

  if (points.size() == 2) {
    node* root = create_node(points[0], cut_type);
    root->left = create_node(points[0], LEAF);
    root->right = create_node(points[1], LEAF);
    return root;
  }

  size_t median = (points.size() - 1) / 2;
  vector<point> p1(points.begin(), points.begin() + median + 1);
  vector<point> p2(points.begin() + median + 1, points.end());

  point median_point = points[median];
  vector<point> other_p1;
  vector<point> other_p2;
  bool (*comparator)(const point&, const point&) =
      cut_type == VERTICAL ? leftToRightCmp : bottomToTopCmp;
  for (const auto& p : other_points) {
    // it is important to use the lexicographical functions in the case all the
    // points are in a horizontal line. Also important to consider the median
    // separately because of how the functions work
    if (comparator(p, median_point) ||
        (p.x == median_point.x && p.y == median_point.y)) {

      other_p1.push_back(p);
    } else {
      other_p2.push_back(p);
    }
  }

  node* root = create_node(median_point, cut_type);
  root->left = build_kdtree_rec(other_p1, p1,
                                cut_type == VERTICAL ? HORIZONTAL : VERTICAL);
  root->right = build_kdtree_rec(other_p2, p2,
                                 cut_type == VERTICAL ? HORIZONTAL : VERTICAL);

  return root;
}

// Create kdtree node function
node* create_node(point p, int type) {
  node* cur = new node;
  cur->p = p;
  cur->left = NULL;
  cur->right = NULL;
  cur->type = type;
  return cur;
}

/**
 * Compare function for sorting 2d points lexicographically by (x, y)
 * Returns true if a is less than b.
 */
bool leftToRightCmp(const point& a, const point& b) {
  return a.x < b.x || (a.x == b.x && a.y < b.y);
}

/**
 * Compare function for sorting 2d points lexicographically by (y, x)
 * Returns true if a is less than b.
 */
bool bottomToTopCmp(const point& a, const point& b) {
  return a.y < b.y || (a.y == b.y && a.x < b.x);
}

void print_kdtree(kdtree* tree) {
  if (!tree || !tree->root)
    return;

  print_kdtree_info(tree);

  queue<node*> q;
  q.push(tree->root);

  while (!q.empty()) {
    int levelSize = q.size();
    for (int i = 0; i < levelSize; i++) {
      node* current = q.front();
      q.pop();

      print_node(current);

      if (current->left) {
        q.push(current->left);
      }
      if (current->right) {
        q.push(current->right);
      }
    }
    printf("\n");
  }
}

void print_node(node* root) {
  if (!root)
    return;
  if (root->type == LEAF) {
    printf("L(%.2f,%.2f) ", root->p.x, root->p.y);
  } else if (root->type == VERTICAL) {
    printf("V(%.2f) ", root->p.x);
  } else {
    printf("H(%.2f) ", root->p.y);
  }
}

void print_kdtree_info(kdtree* tree) {
  printf("kdtree info:\n");
  printf("  root: ");
  print_node(tree->root);
  printf("\n");
  printf("  n: %d\n", tree->n);
  printf("  height: %d\n", tree->height);
}