#include "AVL.h"
using namespace std;
// Helper functions implementations
int AVLTree::getHeight(AVLNode* node) {
    return node ? node->height : 0;
}

int AVLTree::getBalanceFactor(AVLNode* node) {
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

AVLNode* AVLTree::rightRotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

AVLNode* AVLTree::leftRotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

AVLNode* AVLTree::insertHelper(AVLNode* node, Task task) {
    if (!node) return new AVLNode(task);
    
    if (compareTasksByDateAndPriority(task, node->task))
        node->left = insertHelper(node->left, task);
    else if (compareTasksByDateAndPriority(node->task,task))
        node->right = insertHelper(node->right, task);
    else {
        // Same date and priority, use ID as tiebreaker
        if (task.id < node->task.id)
            node->left = insertHelper(node->left, task);
        else
            node->right = insertHelper(node->right, task);
    }

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    int balance = getBalanceFactor(node);

    // Left Left Case
    if (balance > 1 && node->left && compareTasksByDateAndPriority(task, node->left->task))
        return rightRotate(node);

    // Right Right Case
    if (balance < -1 && node->right && !compareTasksByDateAndPriority(task, node->right->task))
        return leftRotate(node);

    // Left Right Case
    if (balance > 1 && node->left && !compareTasksByDateAndPriority(task, node->left->task)) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right Left Case
    if (balance < -1 && node->right && compareTasksByDateAndPriority(task, node->right->task)) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

AVLNode* AVLTree::deleteHelper(AVLNode* node, int id) {
    if (!node) return node;

    if (id < node->task.id)
        node->left = deleteHelper(node->left, id);
    else if (id > node->task.id)
        node->right = deleteHelper(node->right, id);
    else {
        if (!node->left || !node->right) {
            AVLNode* temp = node->left ? node->left : node->right;
            if (!temp) {
                temp = node;
                node = nullptr;
            } else
                *node = *temp;
            delete temp;
        } else {
            AVLNode* temp = minValueNode(node->right);
            node->task = temp->task;
            node->right = deleteHelper(node->right, temp->task.id);
        }
    }

    if (!node) return node;

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    int balance = getBalanceFactor(node);

    // Left Left Case
    if (balance > 1 && getBalanceFactor(node->left) >= 0)
        return rightRotate(node);

    // Left Right Case
    if (balance > 1 && getBalanceFactor(node->left) < 0) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right Right Case
    if (balance < -1 && getBalanceFactor(node->right) <= 0)
        return leftRotate(node);

    // Right Left Case
    if (balance < -1 && getBalanceFactor(node->right) > 0) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

AVLNode* AVLTree::minValueNode(AVLNode* node) {
    AVLNode* current = node;
    while (current->left) current = current->left;
    return current;
}

void AVLTree::inOrderTraversal(AVLNode* node, Vector<Task>& tasks) {
    if (node) {
        inOrderTraversal(node->left, tasks);
        tasks.push_back(node->task);
        inOrderTraversal(node->right, tasks);
    }
}

AVLNode* AVLTree::insertById(AVLNode* node, Task task) {
    if (!node) return new AVLNode(task);

    if (task.id < node->task.id)
        node->left = insertById(node->left, task);
    else if (task.id > node->task.id)
        node->right = insertById(node->right, task);
    else
        return node; // Duplicate ID, do nothing

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    int balance = getBalanceFactor(node);

    // Left Left Case
    if (balance > 1 && node->left && task.id < node->left->task.id)
        return rightRotate(node);

    // Right Right Case
    if (balance < -1 && node->right && task.id > node->right->task.id)
        return leftRotate(node);

    // Left Right Case
    if (balance > 1 && node->left && task.id > node->left->task.id) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right Left Case
    if (balance < -1 && node->right && task.id < node->right->task.id) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

AVLNode* AVLTree::searchHelper(AVLNode* node, int id) {
    if (!node || node->task.id == id) return node;
    if (id < node->task.id) return searchHelper(node->left, id);
    return searchHelper(node->right, id);
}

void AVLTree::destroyTree(AVLNode* node) {
    if (node) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

// Public methods
void AVLTree::insert(Task task) {
    root = insertHelper(root, task);
}

void AVLTree::remove(int id) {
    root = deleteHelper(root, id);
}

Task* AVLTree::search(int id) {
    AVLNode* node = searchHelper(root, id);
    return node ? &node->task : nullptr;
}

Vector<Task> AVLTree::getAllTasks() {
    Vector<Task> tasks;
    inOrderTraversal(root, tasks);
    return tasks;
}

void AVLTree::markCompleted(int id) {
    Task* task = search(id);
    if (task) task->completed = true;
}

bool AVLTree::compareTasksByDateAndPriority(const Task& a, const Task& b) {
    // Compare by dueDate first
    if (a.dueDate != b.dueDate)
        return a.dueDate < b.dueDate;
    // If dates are equal, compare by priority (lower number = higher priority)
    return a.priority < b.priority;
}

AVLNode* AVLTree::clearTree(AVLNode* node) {
    if (node) {
        clearTree(node->left);
        clearTree(node->right);
        delete node;
    }
    return nullptr;
}

void AVLTree::sortByIdAsc() {
    // Get all tasks
    Vector<Task> tasks = getAllTasks();
    
    // Clear the tree
    root = clearTree(root);
    
    // Rebuild the tree using ID-based insertion
    for (size_t i = 0; i < tasks.size(); i++) {
        root = insertById(root, tasks[i]);
    }
}

void AVLTree::restoreOriginalSort() {
    // Get all tasks
    Vector<Task> tasks = getAllTasks();
    
    // Clear the tree
    root = clearTree(root);
    
    // Rebuild the tree using date/priority-based insertion
    for (size_t i = 0; i < tasks.size(); i++) {
        insert(tasks[i]);
    }
}
