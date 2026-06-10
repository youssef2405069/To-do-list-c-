#include "todolistwindow.h"
#include <QMessageBox>
#include <QString>
#include <QDate>
#include <QListWidgetItem>
#include <QWidget> // Ensure QWidget is available for the central widget
#include <QInputDialog>

// Note: You must ensure AVL.h defines a structure/class named Task 
// with members: id, description (std::string), dueDate (std::string), priority, and completed (bool).

ToDoListWindow::ToDoListWindow(QWidget *parent)
    : QMainWindow(parent), fileStorage("./tasks_data"), nextId(1)
{
    // The destructor is now empty because we don't need to delete the 'ui' pointer.
    // Qt will automatically delete the widgets created with 'this' as parent.
    
    // Load tasks from file before showing UI
    Vector<Task> loadedTasks;
    int maxId = 0;
    if (fileStorage.loadFromTxt(loadedTasks, maxId)) {
        for (size_t i = 0; i < loadedTasks.size(); i++) {
            todoList.insert(loadedTasks[i]);
        }
        // Continue ID sequence from maximum loaded ID
        nextId = maxId + 1;
    }
    
    // Immediately call the function that builds the GUI
    setupUI();
}

ToDoListWindow::~ToDoListWindow()
{
    // Destructor is now empty, as Qt's object tree handles memory cleanup for widgets.
}

void ToDoListWindow::setupUI()
{
    // --- Central Widget and Main Layout ---
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // --- Task list ---
    taskList = new QListWidget(this);
    mainLayout->addWidget(new QLabel("Tasks:"));
    mainLayout->addWidget(taskList);

    // --- Input fields ---
    QHBoxLayout *inputLayout = new QHBoxLayout();
    
    inputLayout->addWidget(new QLabel("Description:"));
    descEdit = new QLineEdit(this);
    inputLayout->addWidget(descEdit);

    inputLayout->addWidget(new QLabel("Due Date:"));
    dueDateEdit = new QDateEdit(QDate::currentDate(), this);
    dueDateEdit->setCalendarPopup(true); // Nicer date selection
    inputLayout->addWidget(dueDateEdit);

    inputLayout->addWidget(new QLabel("Priority:"));
    prioritySpin = new QSpinBox(this);
    prioritySpin->setRange(1, 10);
    inputLayout->addWidget(prioritySpin);

    mainLayout->addLayout(inputLayout);

    // --- Buttons ---
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    addButton = new QPushButton("Add Task", this);
    buttonLayout->addWidget(addButton);

    removeButton = new QPushButton("Remove Task", this);
    buttonLayout->addWidget(removeButton);

    completeButton = new QPushButton("Mark Completed", this);
    buttonLayout->addWidget(completeButton);

    refreshButton = new QPushButton("Refresh", this);
    buttonLayout->addWidget(refreshButton);

    sortButton = new QPushButton("Sort by ID", this);
    buttonLayout->addWidget(sortButton);

    restoreSortButton = new QPushButton("Restore Original Sort", this);
    buttonLayout->addWidget(restoreSortButton);

    saveTxtButton = new QPushButton("Save as TXT", this);
    buttonLayout->addWidget(saveTxtButton);

    loadTxtButton = new QPushButton("Load from TXT", this);
    buttonLayout->addWidget(loadTxtButton);

    mainLayout->addLayout(buttonLayout);

    // --- Connect signals (Always connect after all widgets are created) ---
    connect(addButton, &QPushButton::clicked, this, &ToDoListWindow::addTask);
    connect(removeButton, &QPushButton::clicked, this, &ToDoListWindow::removeTask);
    connect(completeButton, &QPushButton::clicked, this, &ToDoListWindow::markCompleted);
    connect(refreshButton, &QPushButton::clicked, this, &ToDoListWindow::refreshList);
    connect(sortButton, &QPushButton::clicked, this, &ToDoListWindow::sortByIdSlot);
    connect(restoreSortButton, &QPushButton::clicked, this, &ToDoListWindow::restoreOriginalSortSlot);
    connect(saveTxtButton, &QPushButton::clicked, this, &ToDoListWindow::saveToTxtSlot);
    connect(loadTxtButton, &QPushButton::clicked, this, &ToDoListWindow::loadFromTxtSlot);

    // Load initial data
    refreshList();
}

// --- SLOT IMPLEMENTATIONS ---

void ToDoListWindow::addTask()
{
    QString desc = descEdit->text();
    if (desc.isEmpty()) {
        QMessageBox::warning(this, "Error", "Description cannot be empty!");
        return;
    }

    QString dueDate = dueDateEdit->date().toString("yyyy-MM-dd");
    int priority = prioritySpin->value();

    // Ensure Task constructor can handle std::string conversions
    Task newTask(nextId++, desc.toStdString(), dueDate.toStdString(), priority); 
    todoList.insert(newTask);

    descEdit->clear();
    refreshList();
}

void ToDoListWindow::removeTask()
{
    QListWidgetItem *item = taskList->currentItem();
    if (!item) {
        QMessageBox::warning(this, "Error", "Please select a task to remove!");
        return;
    }

    // Retrieve the ID stored in the UserRole data field
    int id = item->data(Qt::UserRole).toInt();
    todoList.remove(id);
    refreshList();
}

void ToDoListWindow::markCompleted()
{
    QListWidgetItem *item = taskList->currentItem();
    if (!item) {
        QMessageBox::warning(this, "Error", "Please select a task to mark as completed!");
        return;
    }

    int id = item->data(Qt::UserRole).toInt();
    todoList.markCompleted(id);
    refreshList();
}

void ToDoListWindow::refreshList()
{
    taskList->clear();
    
    // Assuming AVLTree::getAllTasks() returns Vector<Task>
    Vector<Task> tasks = todoList.getAllTasks(); 
    
    for (size_t i = 0; i < tasks.size(); i++) {
        const Task& task = tasks[i];
        QString itemText = QString("ID: %1 | %2 | Due: %3 | Priority: %4 | Completed: %5")
                           .arg(task.id)
                           .arg(QString::fromStdString(task.description))
                           .arg(QString::fromStdString(task.dueDate))
                           .arg(task.priority)
                           .arg(task.completed ? "Yes" : "No");

        QListWidgetItem *item = new QListWidgetItem(itemText);
        
        // Store the Task ID in the item's data field for later retrieval (e.g., removeTask)
        item->setData(Qt::UserRole, task.id); 
        
        taskList->addItem(item);
    }
}

void ToDoListWindow::sortByIdSlot()
{
    todoList.sortByIdAsc();
    refreshList();
    QMessageBox::information(this, "Success", "Tasks sorted by ID in ascending order!");
}

void ToDoListWindow::restoreOriginalSortSlot()
{
    todoList.restoreOriginalSort();
    refreshList();
    QMessageBox::information(this, "Success", "Tasks restored to original sort (by date and priority)!");
}

void ToDoListWindow::saveToTxtSlot()
{
    // Prompt user for filename
    bool ok;
    QString filename = QInputDialog::getText(this, "Save File", 
                                             "Enter filename (without .txt extension):",
                                             QLineEdit::Normal,
                                             "tasks", &ok);
    
    if (!ok || filename.isEmpty()) {
        QMessageBox::warning(this, "Cancelled", "Save operation cancelled.");
        return;
    }
    
    // Add .txt extension if not provided
    if (!filename.endsWith(".txt")) {
        filename += ".txt";
    }
    
    Vector<Task> tasks = todoList.getAllTasks();
    if (fileStorage.saveToTxt(tasks, filename.toStdString())) {
        QMessageBox::information(this, "Success", "Tasks saved to file: " + filename);
    } else {
        QMessageBox::warning(this, "Error", "Failed to save tasks to file!");
    }
}

void ToDoListWindow::loadFromTxtSlot()
{
    // Prompt user for filename
    bool ok;
    QString filename = QInputDialog::getText(this, "Load File", 
                                             "Enter filename (without .txt extension):",
                                             QLineEdit::Normal,
                                             "tasks", &ok);
    
    if (!ok || filename.isEmpty()) {
        QMessageBox::warning(this, "Cancelled", "Load operation cancelled.");
        return;
    }
    
    // Add .txt extension if not provided
    if (!filename.endsWith(".txt")) {
        filename += ".txt";
    }
    
    Vector<Task> tasks;
    int maxId = 0;
    if (fileStorage.loadFromTxt(tasks, maxId, filename.toStdString())) {
        // Clear existing tree and reload
        todoList = AVLTree();
        for (size_t i = 0; i < tasks.size(); i++) {
            todoList.insert(tasks[i]);
        }
        // Update nextId to continue from max loaded ID
        nextId = maxId + 1;
        refreshList();
        QMessageBox::information(this, "Success", "Tasks loaded from file: " + filename + 
                                "\nLoaded " + QString::number(tasks.size()) + " task(s).");
    } else {
        QMessageBox::warning(this, "Error", "Failed to load tasks from file!");
    }
}

