#ifndef FILESTORAGE_H
#define FILESTORAGE_H

#include "AVL.h"
#include "Vector.h"
#include <string>
#include <fstream>

using namespace std;
class FileStorage {
private:
    string dataDir;
    string txtFilePath;

public:
    
    FileStorage(const string& directory = "./tasks_data");
    ~FileStorage();

    // File management
    bool initializeDirectory();
    
    // Save operations
    bool saveToTxt(const Vector<Task>& tasks, const string& filename = "tasks.txt");
    
    // Load operations
    bool loadFromTxt(Vector<Task>& tasks, int& maxId, const string& filename = "tasks.txt");

    // Utility functions
    bool fileExists(const string& filePath);
    bool deleteFile(const string& filePath);
    string getDataDirectory() const { return dataDir; }
    string getTxtFilePath() const { return txtFilePath; }
};

#endif // FILESTORAGE_H
