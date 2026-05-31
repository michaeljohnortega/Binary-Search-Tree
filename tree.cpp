/**
  MICHAEL JOHN ORTEGA
  ENGG 32-DFTH
  Project #2: Binary Search Tree
  March 2, 2025
**/

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include "tree.h"

using namespace std;

node::node(int n)
{
  data = n;
  subtree_count = 1;
  left_child = nullptr;
  right_child = nullptr;
};

binary_tree::binary_tree()
{
  root = nullptr;
};

void binary_tree::add(int n)
{
  node* create_node = new node(n);
  
  if(root == nullptr)
  {
    root = create_node;
    return;
  }
  node* temp = root;
  node* parent_node = nullptr;
  
  if(!search(n))
  {
    while (temp != nullptr)
    {
      parent_node = temp;
      if(n < temp->data) 
      {
        temp = temp->left_child;
      }
      else
      {
        temp = temp->right_child;
      }
    }
  
    if(n < parent_node->data)
    {
      parent_node->left_child = create_node;
    }
    else
    {
      parent_node->right_child = create_node;
    }
  }
};

bool binary_tree::search(int n)
{
  node* temp = root;
  while(temp != nullptr)
  {
    if(n == temp->data)
    {
      return true;
    }
    else if(n < temp->data)
    {
      temp = temp->left_child;
    }
    else if(n > temp->data)
    {
      temp = temp -> right_child;
    }
  }
  return false;
};

void binary_tree::addrand(int n)
{
  srand(time(0));
  int add_success = 0;

  for (int i = 0; i < n; i++)
  {
    int random_int = rand();
    if(!search(random_int))
    {
      add(random_int);
      add_success++;
    }
  }

  cout << "Number of integers successfully"
    " added to the tree: " << add_success << endl;
};

void binary_tree::count(node* node = nullptr,int n = 0,int temp = 0)
{
  if(!node)
  {
    if(temp == 0)
    {
      node = root;
    }
    if(!node)
    {
      cout << "Tree is empty.\n";
      return;
    }
  }

  node->subtree_count = 1;
  if(node->left_child)
  {
    count(node->left_child, n, temp + 1);
    node->subtree_count += node->left_child->subtree_count;
  }
  if(node->right_child)
  {
    count(node->right_child, n, temp + 1);
    node->subtree_count += node->right_child->subtree_count;
  }

  static vector< vector<int> > levels(n + 1);
  if(temp <= n)
  {
    levels[temp].push_back(node->subtree_count);
  }

  if(temp == 0)
  {
    cout << "Total: " << node->subtree_count << "\n";
    for(int i = 1; i <= n; i++)
    {
      if(!levels[i].empty())
      {
        cout << "Level " << i << ": ";
        for(size_t j = 0; j < levels[i].size(); j++)
        {
          cout << levels[i][j] << " ";
        }
        cout << "\n";
      }
    }
    levels.clear();
  }
};

void sort_BST(node* node, vector<int>& data)
{
  if (node == nullptr)
  {
    return;
  }
  else
  {
    if(node->left_child)
    {
      sort_BST(node->left_child, data);
    }

    data.push_back(node->data);

    if(node->right_child)
    {
      sort_BST(node->right_child, data);
    }
  }
}

node* rebuild_tree(vector<int>& values, 
  int sorted_tree_start, int sorted_tree_end)
{
  if(sorted_tree_start > sorted_tree_end)
  {
    return nullptr;
  }
  else
  {
    int median = (sorted_tree_start + sorted_tree_end) / 2;
    node* new_root = new node(values[median]);
    new_root->left_child = rebuild_tree(values,
      sorted_tree_start, median - 1);
    new_root->right_child = rebuild_tree(values, median + 1,
      sorted_tree_end);
    return new_root;
  }
}

void binary_tree::rebalance()
{
  vector<int> data;
  sort_BST(root, data);
  int size = data.size();
  reset(root);
  root = rebuild_tree(data, 0, size - 1);
};

void binary_tree::reset(node*& node)
{
  if(root == nullptr)
  {
    return;
  }
  else
  {
    reset(root->left_child);
    reset(root->right_child);

    delete root;
    root = nullptr;
  }
};

void binary_tree::command()
{
  string input;
  bool running = true;
  ifstream scriptFile;
  bool in_script = false;

  while (running)
  {
    if (!in_script)
    {
      cout << "Enter command (type 'help' for options): ";
      getline(cin, input);
    }
    else
    {
      if(!getline(scriptFile, input))
      {
        scriptFile.close();
        in_script = false;
        continue;
      }
      cout << "Executing: " << input << endl;
    }

    istringstream iss(input);
    string command;
    iss >> command;

    if(command == "help")
    {
      cout << "Available commands:\n";
      cout << "help - Show this message\n";
      cout << "reset - Reset the tree\n";
      cout << "exit - Exit the program\n";
      cout << "add n - Add integer n to the tree\n";
      cout << "addrand n - Add n random integers to the tree\n";
      cout << "search n - Check if integer n is in the tree\n";
      cout << "count [n] - Show total elements or levels up to n\n";
      cout << "rebalance - Rebalance the tree\n";
      cout << "script filename - Execute commands from a file\n";
    }
    else if(command == "reset")
    {
      reset(root);
      cout << "Binary Search Tree has been reset successfully.\n";
    }
    else if(command == "exit")
    {
      running = false;
    }
    else if(command == "add")
    {
      int n;
      if(iss >> n)
      {
        add(n);
        cout << "Added " << n << " to the tree.\n";
      }
      else
      {
        cout << "Invalid input.\n";
      }
    }
    else if(command == "addrand")
    {
      int n;
      if(iss >> n)
      {
        addrand(n);
      }
      else
      {
        cout << "Invalid input.\n";
      }
    }
    else if(command == "search")
    {
      int n;
      if (iss >> n)
      {
        cout << (search(n) ? "Found" : "Not found") << " in tree.\n";
      }
      else
      {
        cout << "Invalid input.\n";
      }
    }
    else if(command == "count")
    {
      int n = 0;
      iss >> n;
      count(root, n);
    }
    else if(command == "rebalance")
    {
      rebalance();
      cout << "Tree rebalanced.\n";
    }
    else if(command == "script")
    {
      string filename;
      if(iss >> filename)
      {
        scriptFile.open(filename);
        if(!scriptFile)
        {
          cout << "Error opening file: " << filename << "\n";
        }
        else
        {
          in_script = true;
        }
      }
      else
      {
        cout << "Invalid filename.\n";
      }
    }
    else
    {
      cout << "Invalid command. Type 'help' for a list"
        " of commands.\n";
    }
  }
};