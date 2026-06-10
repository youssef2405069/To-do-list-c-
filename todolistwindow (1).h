#ifndef TODOLISTWINDOW_H
#define TODOLISTWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSpinBox>
#include <QDateEdit>
#include "AVL.h" 
#include "FileStorage.h"
#include "Vector.h" 

class ToDoListWindow : public QMainWindow
{
    Q_OBJECT // Required for signals and slots

public:
    // Constructor and Destructor
    ToDoListWindow(QWidget *parent = nullptr);
    ~ToDoListWindow();

private slots:
    // Functions connected to the button clicks
    void addTask();
    void removeTask();
    void markCompleted();
    void refreshList();
    void sortByIdSlot();
    void restoreOriginalSortSlot();
    void saveToTxtSlot();
    void loadFromTxtSlot();

private:
    // Data Structure
    AVLTree todoList;
    FileStorage fileStorage;
    int nextId; 

    // UI Widgets (declared as pointers since they are created dynamically)
    QListWidget *taskList;
    QLineEdit *descEdit;
    QDateEdit *dueDateEdit;
    QSpinBox *prioritySpin;
    QPushButton *addButton;
    QPushButton *removeButton;
    QPushButton *completeButton;
    QPushButton *refreshButton;
    QPushButton *sortButton;
    QPushButton *restoreSortButton;
    QPushButton *saveTxtButton;
    QPushButton *loadTxtButton;

    // Helper function to build the entire UI manually
    void setupUI();
};

#endif // TODOLISTWINDOW_H