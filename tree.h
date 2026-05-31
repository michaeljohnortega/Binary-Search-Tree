/**
  MICHAEL JOHN ORTEGA
  ENGG 32-DFTH
  Project #2: Binary Search Tree
  March 2, 2025
**/

#ifndef TREE_H
#define TREE_H

#include <iostream>

using namespace std;

class node
{
  private:
  
  public:
    int data;
    int subtree_count;
    node *left_child;
    node *right_child;
    node(int n);
};

class binary_tree
{
  private:
    node *root;
  public:
    binary_tree();
    void add(int n);
    bool search(int n);
    void addrand(int n);
    void count(node* node, int n, int temp);
    void sort();
    void rebalance();
    void reset(node*& root);
    void command();
};

#endif // TREE_H