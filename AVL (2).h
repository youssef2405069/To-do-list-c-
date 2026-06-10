#ifndef AVL_H
#define AVL_H

#include <iostream>
#include <string>
#include "Vector.h"

using namespace std;

struct Task {
    int id; 
    string description;
    string dueDate; 
    bool completed;
    int priority;

    Task(int i, string desc, string date, int prio)
        : id(i), description(desc), dueDate(date), completed(false), priority(prio) {}
};


struct AVLNode {
    Task task;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(Task t) : task(t), left(nullptr), right(nullptr), height(1) {}
};


class AVLTree {
private:
    AVLNode* root;

    int getHeight(AVLNode* node);
    int getBalanceFactor(AVLNode* node);
    AVLNode* rightRotate(AVLNode* y);
    AVLNode* leftRotate(AVLNode* x);
    AVLNode* insertHelper(AVLNode* node, Task task);
    AVLNode* deleteHelper(AVLNode* node, int id);
    AVLNode* minValueNode(AVLNode* node);
    void inOrderTraversal(AVLNode* node, Vector<Task>& tasks);
    AVLNode* searchHelper(AVLNode* node, int id);
    bool compareTasksByDateAndPriority(const Task& a, const Task& b);
    AVLNode* clearTree(AVLNode* node);
    AVLNode* insertById(AVLNode* node, Task task);

public:
    AVLTree() : root(nullptr) {}
    ~AVLTree() { destroyTree(root); }

    void insert(Task task);
    void remove(int id);
    Task* search(int id);
    Vector<Task> getAllTasks();
    void markCompleted(int id);
    void sortByIdAsc();
    void restoreOriginalSort();

private:
    void destroyTree(AVLNode* node);
};



#endif 
