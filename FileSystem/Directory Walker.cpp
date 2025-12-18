// Evgenii Khovalyg DSAI-02

#include <iostream>
#include <memory>
#include <sstream>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

// Iterator interface for generic container traversal
template<typename T>
class Iterator {
public:
    // Move to the next element in the container
    virtual void next() = 0;

    // Check if iteration is complete
    virtual bool isDone() const = 0;

    // Get current element pointer
    virtual T *getValue() = 0;

    virtual ~Iterator() = default;
};

// Interface for collections that support iterator creation
template<typename T>
class IterableCollection {
public:
    // Create an iterator for traversing this collection
    virtual unique_ptr<Iterator<T>> createIterator() = 0;

    virtual ~IterableCollection() = default;
};

// File system class maintaining directories hierarchy
class FileSystem {
public:
    class Node;  // Forward declaration for base class
    class Directory;  // Forward declaration for Directory class
    class FilePropertiesFactory;  // Factory for shared file properties
    class File;  // Forward declaration for File class

private:
    unordered_map<int, Node *> dirs;  // Map of directory ids to nodes
    unique_ptr<Directory> root;  // Root directory (id = 0)
    class FileProperties;  // Internal class for file properties

public:
    FileSystem();
    void createDir(unique_ptr<Directory> dir);
    void createFile(unique_ptr<File> file);
    Directory *getDir(int id);
};

// Visitor interface for tree traversal
class Visitor {
public:
    virtual void visit(FileSystem::File *file) = 0;
    virtual void visit(FileSystem::Directory *dir) = 0;
    virtual ~Visitor() = default;
};

// Base class for file system nodes
class FileSystem::Node {
    int id;
    string name;

public:
    Node(int id, string name) : id(id), name(std::move(name)) {}
    int getId() const { return id; }
    string getName() const { return name; }
    virtual void accept(Visitor *V) = 0;  // Visitor pattern support
    virtual ~Node() = default;
};

// Flyweight pattern: shared file properties
class FileSystem::FileProperties {
    char readOnly;
    string owner;
    string group;
    string ext;

public:
    FileProperties(char readOnly, string owner, string group, string ext) :
        readOnly(readOnly), owner(std::move(owner)), group(std::move(group)),
        ext(std::move(ext)) {}
    string getOwner() const { return owner; }
    string getGroup() const { return group; }
    string getExt() const { return ext; }
    char getReadOnly() const { return readOnly; }
};

// Factory for creating and caching file properties
class FileSystem::FilePropertiesFactory {
    static inline unordered_map<string, shared_ptr<FileProperties>> files;

    // Create unique key for file properties
    static string getKey(const shared_ptr<FileProperties> &file) {
        return file->getOwner() + "." + file->getGroup() + "." +
               file->getExt() + "." + file->getReadOnly();
    }

public:
    FilePropertiesFactory() = default;

    // Get cached file properties or create new ones
    static shared_ptr<FileProperties> getFileProperties(char readOnly,
                                                        const string &owner,
                                                        const string &group,
                                                        const string &ext) {
        const auto file =
                make_shared<FileProperties>(readOnly, owner, group, ext);
        const string key = getKey(file);

        if (!files.contains(key)) {
            files.insert(make_pair(key, file));
        }

        return files.at(key);
    }
};

// Represents a file node with size and properties
class FileSystem::File : public FileSystem::Node {
    float size;
    shared_ptr<FileProperties> properties;

public:
    File(int id, string name, float size,
         shared_ptr<FileProperties> properties) :
        Node(id, std::move(name)), size(size),
        properties(std::move(properties)) {}
    float getSize() const { return size; }
    void accept(Visitor *v) override { v->visit(this); }
    shared_ptr<FileProperties> getProperties() const { return properties; }
};

// Represents a directory node containing child nodes
class FileSystem::Directory : public FileSystem::Node,
                              public IterableCollection<Node> {
    int parentId;
    vector<unique_ptr<Node>> children;

public:
    Directory(int id, int parentId, string name) :
        Node(id, std::move(name)), parentId(parentId) {}

    int getParentId() const { return parentId; }

    class Iterator;

    unique_ptr<::Iterator<Node>> createIterator() override;
    void accept(Visitor *v) override { v->visit(this); }

    void addNode(unique_ptr<Node> node) { children.push_back(std::move(node)); }
};

// Depth-first iterator for directory traversal
class FileSystem::Directory::Iterator : public ::Iterator<Node> {
    using it = vector<unique_ptr<Node>>::iterator;
    vector<pair<it, it>> stack;  // Stack for DFS traversal

public:
    Iterator(Directory *directory) {
        stack.emplace_back(directory->children.begin(),
                           directory->children.end());
    };

    void next() override {
        if (isDone())
            return;

        Node *current = stack.back().first->get();

        if (auto *dir = dynamic_cast<Directory *>(current)) {
            if (!dir->children.empty()) {
                stack.emplace_back(dir->children.begin(), dir->children.end());
                return;
            }
        }

        ++stack.back().first;

        while (!stack.empty() && stack.back().first == stack.back().second) {
            stack.pop_back();
            if (!stack.empty()) {
                ++stack.back().first;
            }
        }
    }

    bool isDone() const override { return stack.empty(); }

    bool isLast() const {
        return stack.back().first + 1 == stack.back().second;
    }

    size_t getDepth() const { return stack.size(); }
    Node *getValue() override { return stack.back().first->get(); }
    ~Iterator() override = default;
};

unique_ptr<::Iterator<FileSystem::Node>>
FileSystem::Directory::createIterator() {
    return make_unique<Iterator>(this);
}

// Create directory and add to parent if exists
void FileSystem::createDir(unique_ptr<Directory> dir) {
    int id = dir->getId();
    int parentId = dir->getParentId();

    Directory *dirPtr = dir.get();

    dirs[id] = dirPtr;

    if (dirs.contains(parentId)) {
        if (auto *parentDir = dynamic_cast<Directory *>(dirs[parentId]))
            parentDir->addNode(std::move(dir));
    }
}

// Create file and add to parent directory
void FileSystem::createFile(unique_ptr<File> file) {
    if (auto *parentDir = dynamic_cast<Directory *>(dirs[file->getId()]))
        parentDir->addNode(std::move(file));
}

// Constructor: initialize root directory
FileSystem::FileSystem() {
    root = make_unique<Directory>(0, -1, ".");
    dirs[root->getId()] = root.get();
}

// Get directory by id
FileSystem::Directory *FileSystem::getDir(int id) {
    auto it = dirs.find(id);
    if (it == dirs.end()) {
        return nullptr;
    }
    return dynamic_cast<FileSystem::Directory *>(it->second);
}

// Print current node's information (name, extension and size for files)
void printNode(FileSystem::Directory::Iterator *iter) {
    auto nodePtr = iter->getValue();

    cout << nodePtr->getName();
    if (auto *file = dynamic_cast<FileSystem::File *>(nodePtr)) {
        cout << "." << file->getProperties()->getExt() << " ("
             << file->getSize() << "KB)";
    }
    cout << endl;
}

// Print directory tree in Linux-style format with ASCII branches
void printTree(FileSystem::Directory *dir) {
    cout << dir->getName() << "\n";
    vector<bool> line(100);  // Track vertical lines at each depth

    for (auto it = dir->createIterator(); !it->isDone(); it->next()) {
        auto iter = dynamic_cast<FileSystem::Directory::Iterator *>(it.get());

        // Print indentation with vertical lines
        if (iter->getDepth() > 1) {
            if (iter->getDepth() > line.size()) {
                line.resize(iter->getDepth());
            }
            for (int i = 1; i < iter->getDepth(); i++) {
                if (line[i - 1]) {
                    cout << "│";
                } else {
                    cout << " ";
                }
                cout << "   ";
            }
        }

        // Print branch connector
        if (iter->isLast()) {
            cout << "└── ";
            line[iter->getDepth() - 1] = false;
        } else {
            cout << "├── ";
            line[iter->getDepth() - 1] = true;
        }
        printNode(iter);
    }
}

// Parse directory command from input
unique_ptr<FileSystem::Directory> parseDirectory() {
    string line;
    getline(cin >> ws, line);

    istringstream iss(line);
    int id;
    iss >> id;

    vector<string> tokens;
    string token;
    while (iss >> token) {
        tokens.push_back(token);
    }

    int parentId;
    string name;

    // Handle special case where root dir has no parent id
    if (tokens.size() == 1) {
        parentId = 0;
        name = tokens[0];
    } else {
        parentId = stoi(tokens[0]);
        name = tokens[1];
    }

    return make_unique<FileSystem::Directory>(id, parentId, name);
}

// Parse file command from input
unique_ptr<FileSystem::File> parseFile() {
    int id;
    char readOnly;
    string owner;
    string group;
    float size;
    string fullName;

    cin >> id >> readOnly >> owner >> group >> size >> fullName;

    // Split filename and extension
    size_t dotPos = fullName.find_last_of('.');
    string name = fullName.substr(0, dotPos);
    string ext = fullName.substr(dotPos + 1);

    // Get shared file properties using Flyweight pattern
    auto fileProperties = FileSystem::FilePropertiesFactory::getFileProperties(
            readOnly, owner, group, ext);
    return make_unique<FileSystem::File>(id, std::move(name), size,
                                         fileProperties);
}


// Visitor pattern: calculate total size of directory tree
class SizeVisitor : public Visitor {
    float size = 0;

public:
    SizeVisitor() = default;

    // Visit file: add its size
    void visit(FileSystem::File *file) override { size += file->getSize(); }

    // Visit directory: sum all files inside
    void visit(FileSystem::Directory *dir) override {
        for (auto it = dir->createIterator(); !it->isDone(); it->next()) {
            if (auto file = dynamic_cast<FileSystem::File *>(it->getValue())) {
                size += file->getSize();
            }
        }
    }

    float getSize() const { return size; }
};


int main() {
    // Create file system with root directory
    FileSystem fileSystem{};

    // Read number of commands
    int N;
    cin >> N;

    // Process each command (DIR or FILE)
    for (int i = 0; i < N; i++) {
        string type;
        cin >> type;
        if (type == "DIR") {
            auto directory = parseDirectory();
            fileSystem.createDir(std::move(directory));
        } else {
            auto file = parseFile();
            fileSystem.createFile(std::move(file));
        }
    }

    // Get root directory
    auto root = fileSystem.getDir(0);

    // Calculate total size using visitor pattern
    SizeVisitor sizeVisitor;
    root->accept(&sizeVisitor);

    // Output total size and tree structure
    cout << "total: " << sizeVisitor.getSize() << "KB" << endl;
    printTree(root);
}