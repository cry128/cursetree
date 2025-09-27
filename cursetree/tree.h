#ifndef CURSETREE_TREE_H
#define CURSETREE_TREE_H

#include "node.h"

struct ct_tree {
  struct ct_node *root;
};

/* === External Interface === */
int init_tree(struct ct_tree **const tree);
void destroy_tree(struct ct_tree *const tree);
void resize_tree(struct ct_tree *const tree, struct ct_dims *const dims);

#endif /* CURSETREE_TREE_H */
