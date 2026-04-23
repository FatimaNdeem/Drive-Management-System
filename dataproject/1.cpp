//#include <iostream>
//#include <string>
//#include <ctime>
//#include <iomanip>
//#include <limits>
//#include <stdexcept>
//
//using namespace std;
//
//// File Metadata Structure
//struct FileMetadata {
//    unsigned int size;
//    string type;
//    string date;
//    string owner;
//
//    FileMetadata(unsigned int s, string t, string d, string o)
//        : size(s), type(t), date(d), owner(o) {
//        if (s == 0) throw invalid_argument("File size cannot be zero");
//    }
//};
//
//// File Version (Linked List Node)
//struct FileVersion {
//    string content;
//    string timestamp;
//    FileVersion* next;
//    FileVersion* prev;
//    bool isCompressed;
//    string compressionMethod; // "RLE", "Dictionary", or "None"
//
//    FileVersion(string content, bool compress = false, string method = "None")
//        : content(content), next(nullptr), prev(nullptr), isCompressed(compress), compressionMethod(method) {
//        if (content.empty()) throw invalid_argument("Content cannot be empty");
//
//        time_t now = time(0);
//        if (now == -1) throw runtime_error("Failed to get current time");
//
//        char timeStr[26];
//        if (ctime_s(timeStr, sizeof(timeStr), &now) != 0)
//            throw runtime_error("Failed to format time");
//
//        timestamp = timeStr;
//        timestamp = timestamp.substr(0, timestamp.length() - 1);
//    }
//};
//
//// Basic dynamic array implementation to replace vector
//template<typename T>
//class SimpleArray {
//private:
//    T* data;
//    unsigned int capacity;
//    unsigned int count;
//
//    void resize(unsigned int newCapacity) {
//        if (newCapacity == 0) throw invalid_argument("Capacity cannot be zero");
//
//        T* newData = new (nothrow) T[newCapacity];
//        if (!newData) throw bad_alloc();
//
//        for (unsigned int i = 0; i < count; i++) {
//            newData[i] = data[i];
//        }
//        delete[] data;
//        data = newData;
//        capacity = newCapacity;
//    }
//
//public:
//    SimpleArray() : data(nullptr), capacity(0), count(0) {}
//
//    ~SimpleArray() {
//        if (data) {
//            delete[] data;
//            data = nullptr;
//        }
//    }
//
//    void push_back(const T& value) {
//        if (count >= capacity) {
//            unsigned int newCapacity = capacity == 0 ? 1 : capacity * 2;
//            try {
//                resize(newCapacity);
//            }
//            catch (...) {
//                throw;
//            }
//        }
//        data[count++] = value;
//    }
//
//    void erase(unsigned int index) {
//        if (index >= count)
//            throw out_of_range("Index out of bounds in erase()");
//
//        for (unsigned int i = index; i < count - 1; i++) {
//            data[i] = data[i + 1];
//        }
//        count--;
//    }
//
//    T& operator[](unsigned int index) {
//        if (index >= count)
//            throw out_of_range("Index out of bounds in operator[]");
//        return data[index];
//    }
//
//    const T& operator[](unsigned int index) const {
//        if (index >= count)
//            throw out_of_range("Index out of bounds in const operator[]");
//        return data[index];
//    }
//
//    unsigned int size() const { return count; }
//    bool empty() const { return count == 0; }
//    T* begin() { return data; }
//    const T* begin() const { return data; }
//    T* end() { return data + count; }
//    const T* end() const { return data + count; }
//
//    T front() const {
//        if (count == 0)
//            throw out_of_range("front() called on empty SimpleArray");
//        return data[0];
//    }
//
//    void pop_back() {
//        if (count > 0) count--;
//    }
//
//    void clear() { count = 0; }
//};
//
//// Node representing Folder or File
//class Node {
//public:
//    string name;
//    bool isFile;
//    SimpleArray<Node*> children;
//    FileMetadata* metadata;
//    FileVersion* versionHead;
//    FileVersion* versionTail;
//    time_t lastAccessTime;
//
//    Node(string name, bool isFile = false, FileMetadata* metadata = nullptr)
//        : name(name), isFile(isFile), metadata(metadata),
//        versionHead(nullptr), versionTail(nullptr) {
//        if (name.empty()) throw invalid_argument("Node name cannot be empty");
//        lastAccessTime = time(0);
//        if (lastAccessTime == -1) throw runtime_error("Failed to get current time");
//    }
//
//    ~Node() {
//        for (unsigned int i = 0; i < children.size(); i++) {
//            if (children[i]) {
//                delete children[i];
//                children[i] = nullptr;
//            }
//        }
//        FileVersion* current = versionHead;
//        while (current) {
//            FileVersion* next = current->next;
//            delete current;
//            current = next;
//        }
//        if (metadata) {
//            delete metadata;
//            metadata = nullptr;
//        }
//    }
//
//    void addChild(Node* child) {
//        if (!child) throw invalid_argument("Cannot add null child");
//        children.push_back(child);
//    }
//
//    void removeChild(const string& childName) {
//        if (childName.empty()) throw invalid_argument("Child name cannot be empty");
//
//        for (unsigned int i = 0; i < children.size(); ) {
//            if (children[i] && children[i]->name == childName) {
//                delete children[i];
//                children.erase(i);
//            }
//            else {
//                ++i;
//            }
//        }
//    }
//
//    void addVersion(string content, bool isCompressed = false, string compressionMethod = "None") {
//        if (content.empty()) throw invalid_argument("Content cannot be empty");
//
//        FileVersion* newVersion = nullptr;
//        try {
//            newVersion = new FileVersion(content, isCompressed, compressionMethod);
//        }
//        catch (...) {
//            throw;
//        }
//
//        if (!versionHead) {
//            versionHead = versionTail = newVersion;
//        }
//        else {
//            newVersion->next = versionHead;
//            versionHead->prev = newVersion;
//            versionHead = newVersion;
//        }
//    }
//
//    void showVersions() {
//        if (!versionHead) {
//            cout << "No versions available" << endl;
//            return;
//        }
//
//        FileVersion* temp = versionHead;
//        int versionNo = 1;
//        while (temp) {
//            cout << "Version " << versionNo++ << " (" << temp->timestamp << ", "
//                << (temp->isCompressed ? "Compressed: " + temp->compressionMethod : "Uncompressed") << "): "
//                << temp->content << endl;
//            temp = temp->next;
//        }
//    }
//
//    void rollbackVersion(int versionNumber) {
//        if (versionNumber <= 0) throw invalid_argument("Version number must be positive");
//        if (!versionHead) throw runtime_error("No versions available");
//
//        FileVersion* temp = versionHead;
//        for (int i = 1; i < versionNumber && temp; i++) {
//            temp = temp->next;
//        }
//
//        if (!temp) throw out_of_range("Version not found");
//
//        if (temp != versionHead) {
//            if (temp->prev) temp->prev->next = temp->next;
//            if (temp->next) temp->next->prev = temp->prev;
//            temp->next = versionHead;
//            versionHead->prev = temp;
//            temp->prev = nullptr;
//            versionHead = temp;
//        }
//        cout << "Rolled back to version " << versionNumber << endl;
//    }
//};
//
//enum class Role {
//    Admin,
//    Editor,
//    Viewer
//};
//
//class User {
//public:
//    string name;
//    string password;
//    string securityQuestion;
//    string securityAnswer;
//    SimpleArray<User*> sharedWith;
//    SimpleArray<pair<string, Role>> filePermissions;
//    Role userRole;
//    time_t lastLoginTime;
//    time_t lastLogoutTime;
//    SimpleArray<string> recentFiles;
//    static const int MAX_RECENT_FILES = 5;
//
//    User(string name, string password, Role role = Role::Viewer,
//        string question = "", string answer = "")
//        : name(name), password(password), userRole(role),
//        securityQuestion(question), securityAnswer(answer) {
//        if (name.empty()) throw invalid_argument("User name cannot be empty");
//        if (password.empty()) throw invalid_argument("Password cannot be empty");
//    }
//
//    void grantPermission(const string& fileName, Role role) {
//        if (fileName.empty()) throw invalid_argument("File name cannot be empty");
//
//        for (unsigned int i = 0; i < filePermissions.size(); i++) {
//            if (filePermissions[i].first == fileName) {
//                filePermissions[i].second = role;
//                return;
//            }
//        }
//        filePermissions.push_back({ fileName, role });
//    }
//
//    bool hasPermission(const string& fileName, Role requiredRole) {
//        if (fileName.empty()) return false;
//
//        for (const auto& perm : filePermissions) {
//            if (perm.first == fileName) {
//                return static_cast<int>(perm.second) <= static_cast<int>(requiredRole);
//            }
//        }
//        return static_cast<int>(userRole) >= static_cast<int>(requiredRole);
//    }
//
//    void shareFile(User* receiver, const string& fileName, Role role) {
//        if (!receiver) throw invalid_argument("Receiver cannot be null");
//        if (fileName.empty()) throw invalid_argument("File name cannot be empty");
//
//        receiver->grantPermission(fileName, role);
//        sharedWith.push_back(receiver);
//    }
//
//    void addRecentFile(const string& fileName) {
//        if (fileName.empty()) return;
//
//        // Check if file already exists in recent files
//        unsigned int found = -1;
//        for (unsigned int i = 0; i < recentFiles.size(); i++) {
//            if (recentFiles[i] == fileName) {
//                found = i;
//                break;
//            }
//        }
//
//        if (found != -1) {
//            recentFiles.erase(found);
//        }
//
//        // Add to front by shifting elements
//        recentFiles.push_back(""); // Add dummy element
//        for (unsigned int i = recentFiles.size() - 1; i > 0; i--) {
//            recentFiles[i] = recentFiles[i - 1];
//        }
//        recentFiles[0] = fileName;
//
//        // Trim if exceeds max size
//        if (recentFiles.size() > MAX_RECENT_FILES) {
//            recentFiles.pop_back();
//        }
//    }
//
//    void showRecentFiles() {
//        if (recentFiles.empty()) {
//            cout << "No recent files accessed." << endl;
//            return;
//        }
//
//        cout << "Recently accessed files:" << endl;
//        for (unsigned int i = 0; i < recentFiles.size(); i++) {
//            cout << "- " << recentFiles[i] << endl;
//        }
//    }
//
//    bool resetPassword(const string& answer, const string& newPassword) {
//        if (newPassword.empty()) throw invalid_argument("New password cannot be empty");
//
//        if (answer == securityAnswer) {
//            password = newPassword;
//            return true;
//        }
//        return false;
//    }
//};
//
//class Group {
//public:
//    string groupName;
//    SimpleArray<User*> members;
//    SimpleArray<pair<string, Role>> groupPermissions;
//
//    Group(const string& name) : groupName(name) {
//        if (name.empty()) throw invalid_argument("Group name cannot be empty");
//    }
//
//    void addMember(User* user) {
//        if (!user) throw invalid_argument("User cannot be null");
//
//        for (unsigned int i = 0; i < members.size(); i++) {
//            if (members[i] == user) {
//                return; // User already in group
//            }
//        }
//        members.push_back(user);
//    }
//
//    void grantGroupPermission(const string& fileName, Role role) {
//        if (fileName.empty()) throw invalid_argument("File name cannot be empty");
//
//        for (unsigned int i = 0; i < groupPermissions.size(); i++) {
//            if (groupPermissions[i].first == fileName) {
//                groupPermissions[i].second = role;
//                return;
//            }
//        }
//        groupPermissions.push_back({ fileName, role });
//    }
//
//    bool hasGroupPermission(const string& fileName, Role requiredRole) {
//        if (fileName.empty()) return false;
//
//        for (unsigned int i = 0; i < groupPermissions.size(); i++) {
//            if (groupPermissions[i].first == fileName) {
//                return static_cast<int>(groupPermissions[i].second) <= static_cast<int>(requiredRole);
//            }
//        }
//        return false;
//    }
//};
//
//class PermissionGraph {
//public:
//    SimpleArray<pair<User*, SimpleArray<pair<User*, Role>>>> adjList;
//
//    void addEdge(User* from, User* to, Role role) {
//        if (!from || !to) throw invalid_argument("Users cannot be null");
//
//        for (unsigned int i = 0; i < adjList.size(); i++) {
//            if (adjList[i].first == from) {
//                adjList[i].second.push_back({ to, role });
//                return;
//            }
//        }
//        SimpleArray<pair<User*, Role>> newList;
//        newList.push_back({ to, role });
//        adjList.push_back({ from, newList });
//    }
//
//    bool canAccess(User* from, User* to, Role requiredRole) {
//        if (!from || !to) return false;
//
//        for (unsigned int i = 0; i < adjList.size(); i++) {
//            if (adjList[i].first == from) {
//                for (unsigned int j = 0; j < adjList[i].second.size(); j++) {
//                    if (adjList[i].second[j].first == to &&
//                        static_cast<int>(adjList[i].second[j].second) <= static_cast<int>(requiredRole)) {
//                        return true;
//                    }
//                }
//            }
//        }
//        return false;
//    }
//};
//
//class FileSystem {
//private:
//    Node* root;
//    SimpleArray<pair<string, FileMetadata*>> fileMetadataMap;
//    SimpleArray<pair<string, User*>> userGraph;
//    SimpleArray<Node*> recycleBin;
//    SimpleArray<string> syncQueue;
//    SimpleArray<pair<string, string>> dictionary;
//    PermissionGraph permissionGraph;
//    SimpleArray<pair<string, Group*>> groups;
//
//    void traverse(Node* node, int depth = 0) {
//        if (!node) return;
//        for (int i = 0; i < depth; ++i) cout << "  ";
//        cout << (node->isFile ? "[File] " : "[Folder] ") << node->name;
//        cout << endl;
//        for (unsigned int i = 0; i < node->children.size(); i++)
//            traverse(node->children[i], depth + 1);
//    }
//
//    Node* findFolder(Node* node, const string& folderName) {
//        if (!node || folderName.empty()) return nullptr;
//        if (!node->isFile && node->name == folderName) return node;
//
//        for (unsigned int i = 0; i < node->children.size(); i++) {
//            Node* found = findFolder(node->children[i], folderName);
//            if (found) return found;
//        }
//        return nullptr;
//    }
//
//    Node* searchFile(Node* node, const string& fileName) {
//        if (!node || fileName.empty()) return nullptr;
//        if (node->isFile && node->name == fileName) {
//            node->lastAccessTime = time(0);
//            if (node->lastAccessTime == -1) {
//                cerr << "Warning: Failed to update access time for file " << fileName << endl;
//            }
//            return node;
//        }
//
//        for (unsigned int i = 0; i < node->children.size(); i++) {
//            Node* found = searchFile(node->children[i], fileName);
//            if (found) return found;
//        }
//        return nullptr;
//    }
//
//    string runLengthEncode(const string& content) {
//        if (content.empty()) return "";
//
//        string encoded;
//        int n = content.size();
//        int count = 1;
//
//        for (int i = 1; i <= n; ++i) {
//            if (i < n && content[i] == content[i - 1]) {
//                count++;
//            }
//            else {
//                encoded += to_string(count) + content[i - 1];
//                count = 1;
//            }
//        }
//        return encoded;
//    }
//
//    string dictionaryCompress(const string& content) {
//        if (content.empty()) return "";
//
//        string compressed = content;
//        for (unsigned int i = 0; i < dictionary.size(); i++) {
//            unsigned int pos = 0;
//            while ((pos = compressed.find(dictionary[i].first, pos)) != string::npos) {
//                compressed.replace(pos, dictionary[i].first.length(), dictionary[i].second);
//                pos += dictionary[i].second.length();
//            }
//        }
//        return compressed;
//    }
//
//    string runLengthDecode(const string& encoded) {
//        if (encoded.empty()) return "";
//
//        string decoded;
//        int i = 0;
//        while (i < encoded.size()) {
//            string numStr;
//            while (i < encoded.size() && isdigit(encoded[i])) {
//                numStr += encoded[i];
//                i++;
//            }
//            if (i < encoded.size() && !numStr.empty()) {
//                try {
//                    int count = stoi(numStr);
//                    char c = encoded[i];
//                    decoded.append(count, c);
//                    i++;
//                }
//                catch (...) {
//                    throw runtime_error("Invalid RLE format");
//                }
//            }
//        }
//        return decoded;
//    }
//
//    string dictionaryDecompress(const string& compressed) {
//        if (compressed.empty()) return "";
//
//        string decompressed = compressed;
//        SimpleArray<pair<string, string>> reverseDict;
//        for (unsigned int i = 0; i < dictionary.size(); i++) {
//            reverseDict.push_back({ dictionary[i].second, dictionary[i].first });
//        }
//
//        for (unsigned int i = 0; i < reverseDict.size(); i++) {
//            unsigned int pos = 0;
//            while ((pos = decompressed.find(reverseDict[i].first, pos)) != string::npos) {
//                decompressed.replace(pos, reverseDict[i].first.length(), reverseDict[i].second);
//                pos += reverseDict[i].second.length();
//            }
//        }
//        return decompressed;
//    }
//
//public:
//    FileSystem() {
//        try {
//            root = new Node("Drive", false);
//            dictionary.push_back({ "the", "1" });
//            dictionary.push_back({ "and", "2" });
//            dictionary.push_back({ "is", "3" });
//            dictionary.push_back({ "to", "4" });
//        }
//        catch (...) {
//            cerr << "Failed to initialize FileSystem" << endl;
//            throw;
//        }
//    }
//
//    ~FileSystem() {
//        if (root) {
//            delete root;
//            root = nullptr;
//        }
//        for (unsigned int i = 0; i < userGraph.size(); i++) {
//            if (userGraph[i].second) {
//                delete userGraph[i].second;
//                userGraph[i].second = nullptr;
//            }
//        }
//        for (unsigned int i = 0; i < groups.size(); i++) {
//            if (groups[i].second) {
//                delete groups[i].second;
//                groups[i].second = nullptr;
//            }
//        }
//    }
//
//    void display() {
//        if (!root) {
//            cout << "File system is not initialized" << endl;
//            return;
//        }
//        cout << "\n--- File System Structure ---\n";
//        traverse(root);
//    }
//
//    void addFolder(const string& parentName, const string& folderName) {
//        if (folderName.empty()) {
//            cout << "? Folder name cannot be empty!\n";
//            return;
//        }
//
//        Node* parent = findFolder(root, parentName);
//        if (!parent) {
//            cout << "? Parent folder not found!\n";
//            return;
//        }
//
//        try {
//            parent->addChild(new Node(folderName, false));
//            cout << "? Folder '" << folderName << "' created under '" << parentName << "'.\n";
//        }
//        catch (...) {
//            cout << "? Failed to create folder\n";
//        }
//    }
//
//    void addFile(const string& parentName, const string& fileName, unsigned int size,
//        string type, string date, string owner, User* user) {
//        if (!user) {
//            cout << "? User not authenticated\n";
//            return;
//        }
//        if (user->userRole != Role::Admin && user->userRole != Role::Editor) {
//            cout << "? Permission denied. Only Admins and Editors can add files.\n";
//            return;
//        }
//        if (fileName.empty()) {
//            cout << "? File name cannot be empty\n";
//            return;
//        }
//        if (size == 0) {
//            cout << "? File size must be greater than zero\n";
//            return;
//        }
//
//        Node* parent = findFolder(root, parentName);
//        if (!parent) {
//            cout << "? Parent folder not found!\n";
//            return;
//        }
//
//        for (unsigned int i = 0; i < fileMetadataMap.size(); i++) {
//            if (fileMetadataMap[i].first == fileName) {
//                cout << "? Error: Duplicate file name!\n";
//                return;
//            }
//        }
//
//        try {
//            FileMetadata* meta = new FileMetadata(size, type, date, owner);
//            Node* file = new Node(fileName, true, meta);
//
//            string content = "AAAAABBBCC"; // Raw content
//            string compressedContent = runLengthEncode(content);
//            file->addVersion(compressedContent, true, "RLE"); // Mark as RLE compressed
//            parent->addChild(file);
//            fileMetadataMap.push_back({ fileName, meta });
//
//            user->addRecentFile(fileName);
//            cout << "? File '" << fileName << "' created with compressed content.\n";
//            syncToCloud(fileName);
//        }
//        catch (...) {
//            cout << "? Failed to create file\n";
//        }
//    }
//
//    void deleteFile(const string& parentName, const string& fileName, User* user) {
//        if (!user) {
//            cout << "? User not authenticated\n";
//            return;
//        }
//        if (user->userRole != Role::Admin && user->userRole != Role::Editor) {
//            cout << "? Permission denied. Only Admins and Editors can delete files.\n";
//            return;
//        }
//        if (fileName.empty()) {
//            cout << "? File name cannot be empty\n";
//            return;
//        }
//
//        Node* parent = findFolder(root, parentName);
//        if (!parent) {
//            cout << "? Parent folder not found!\n";
//            return;
//        }
//
//        Node* foundFile = nullptr;
//        for (unsigned int i = 0; i < parent->children.size(); ) {
//            if (parent->children[i] && parent->children[i]->isFile &&
//                parent->children[i]->name == fileName) {
//                foundFile = parent->children[i];
//                parent->children.erase(i);
//                break;
//            }
//            else {
//                ++i;
//            }
//        }
//
//        if (foundFile) {
//            try {
//                recycleBin.push_back(foundFile);
//                for (unsigned int i = 0; i < fileMetadataMap.size(); ) {
//                    if (fileMetadataMap[i].first == fileName) {
//                        delete fileMetadataMap[i].second;
//                        fileMetadataMap.erase(i);
//                        break;
//                    }
//                    else {
//                        ++i;
//                    }
//                }
//                cout << "? File '" << fileName << "' deleted and moved to Recycle Bin.\n";
//            }
//            catch (...) {
//                cout << "? Failed to delete file\n";
//            }
//        }
//        else {
//            cout << "? File not found.\n";
//        }
//    }
//
//    void restoreFile() {
//        if (recycleBin.empty()) {
//            cout << "?? Recycle bin is empty.\n";
//            return;
//        }
//
//        try {
//            Node* file = recycleBin[recycleBin.size() - 1];
//            recycleBin.pop_back();
//            root->addChild(file);
//            fileMetadataMap.push_back({ file->name, file->metadata });
//            cout << "? File '" << file->name << "' restored to Drive.\n";
//        }
//        catch (...) {
//            cout << "? Failed to restore file\n";
//        }
//    }
//
//    void searchFileByName(const string& fileName, User* user) {
//        if (fileName.empty()) {
//            cout << "? File name cannot be empty\n";
//            return;
//        }
//        if (!user) {
//            cout << "? User not authenticated\n";
//            return;
//        }
//
//        for (unsigned int i = 0; i < fileMetadataMap.size(); i++) {
//            if (fileMetadataMap[i].first == fileName) {
//                cout << "?? File found in system.\n";
//                user->addRecentFile(fileName);
//                return;
//            }
//        }
//
//        Node* found = searchFile(root, fileName);
//        if (found) {
//            cout << "?? File found in structure.\n";
//            user->addRecentFile(fileName);
//        }
//        else {
//            cout << "? File not found.\n";
//        }
//    }
//
//    void addUser(const string& userName, const string& password, Role role = Role::Viewer,
//        const string& securityQuestion = "", const string& securityAnswer = "") {
//        if (userName.empty()) {
//            cout << "? User name cannot be empty\n";
//            return;
//        }
//        if (password.empty()) {
//            cout << "? Password cannot be empty\n";
//            return;
//        }
//
//        for (unsigned int i = 0; i < userGraph.size(); i++) {
//            if (userGraph[i].first == userName) {
//                cout << "? User already exists.\n";
//                return;
//            }
//        }
//
//        try {
//            userGraph.push_back({ userName, new User(userName, password, role, securityQuestion, securityAnswer) });
//            cout << "? User '" << userName << "' added with role " <<
//                (role == Role::Admin ? "Admin" : (role == Role::Editor ? "Editor" : "Viewer")) << ".\n";
//        }
//        catch (...) {
//            cout << "? Failed to add user\n";
//        }
//    }
//
//    User* authenticateUser(const string& userName, const string& password) {
//        if (userName.empty() || password.empty()) {
//            cout << "? Username and password cannot be empty\n";
//            return nullptr;
//        }
//
//        for (unsigned int i = 0; i < userGraph.size(); i++) {
//            if (userGraph[i].first == userName && userGraph[i].second->password == password) {
//                userGraph[i].second->lastLoginTime = time(0);
//                if (userGraph[i].second->lastLoginTime == -1) {
//                    cerr << "Warning: Failed to update login time" << endl;
//                }
//                return userGraph[i].second;
//            }
//        }
//        cout << "? Authentication failed for user '" << userName << "'.\n";
//        return nullptr;
//    }
//
//    void shareFile(const string& ownerName, const string& receiverName,
//        const string& fileName, Role role) {
//        if (fileName.empty()) {
//            cout << "? File name cannot be empty\n";
//            return;
//        }
//
//        User* owner = nullptr;
//        User* receiver = nullptr;
//        for (unsigned int i = 0; i < userGraph.size(); i++) {
//            if (userGraph[i].first == ownerName) owner = userGraph[i].second;
//            if (userGraph[i].first == receiverName) receiver = userGraph[i].second;
//        }
//        if (!owner || !receiver) {
//            cout << "? One or both users do not exist.\n";
//            return;
//        }
//        if (!owner->hasPermission(fileName, Role::Admin)) {
//            cout << "? User does not have permission to share this file.\n";
//            return;
//        }
//
//        try {
//            owner->shareFile(receiver, fileName, role);
//            permissionGraph.addEdge(owner, receiver, role);
//            cout << "? File '" << fileName << "' shared from " << ownerName << " to " << receiverName << ".\n";
//        }
//        catch (...) {
//            cout << "? Failed to share file\n";
//        }
//    }
//
//    void showSharedFiles(const string& userName) {
//        if (userName.empty()) {
//            cout << "? User name cannot be empty\n";
//            return;
//        }
//
//        User* user = nullptr;
//        for (unsigned int i = 0; i < userGraph.size(); i++) {
//            if (userGraph[i].first == userName) {
//                user = userGraph[i].second;
//                break;
//            }
//        }
//        if (!user) {
//            cout << "? User not found.\n";
//            return;
//        }
//
//        if (user->sharedWith.empty()) {
//            cout << "?? " << userName << " hasn't shared any files.\n";
//            return;
//        }
//
//        cout << "?? " << userName << " shared files with:\n";
//        for (unsigned int i = 0; i < user->sharedWith.size(); i++) {
//            if (user->sharedWith[i]) {
//                cout << "  -> " << user->sharedWith[i]->name << endl;
//            }
//        }
//    }
//
//    void viewFileVersions(const string& fileName) {
//        if (fileName.empty()) {
//            cout << "? File name cannot be empty\n";
//            return;
//        }
//
//        Node* file = searchFile(root, fileName);
//        if (file && file->isFile) {
//            cout << "?? File Versions for '" << fileName << "':\n";
//            file->showVersions();
//        }
//        else {
//            cout << "? File not found.\n";
//        }
//    }
//
//    void rollbackFileVersion(const string& fileName, int versionNumber) {
//        if (fileName.empty()) {
//            cout << "? File name cannot be empty\n";
//            return;
//        }
//        if (versionNumber <= 0) {
//            cout << "? Version number must be positive\n";
//            return;
//        }
//
//        Node* file = searchFile(root, fileName);
//        if (file && file->isFile) {
//            try {
//                file->rollbackVersion(versionNumber);
//                syncToCloud(fileName);
//            }
//            catch (const exception& e) {
//                cout << "? Error: " << e.what() << endl;
//            }
//        }
//        else {
//            cout << "? File not found.\n";
//        }
//    }
//
//    void updateFile(const string& fileName, string newContent, User* user) {
//        if (!user) {
//            cout << "? User not authenticated\n";
//            return;
//        }
//        if (fileName.empty()) {
//            cout << "? File name cannot be empty\n";
//            return;
//        }
//
//        Node* file = searchFile(root, fileName);
//        if (file && file->isFile) {
//            if (!user->hasPermission(fileName, Role::Editor)) {
//                cout << "? You don't have permission to edit this file.\n";
//                return;
//            }
//
//            try {
//                string compressedContent = runLengthEncode(newContent);
//                file->addVersion(compressedContent, true, "RLE");
//                user->addRecentFile(fileName);
//                cout << "? New version added to file '" << fileName << "'.\n";
//                syncToCloud(fileName);
//            }
//            catch (...) {
//                cout << "? Failed to update file\n";
//            }
//        }
//        else {
//            cout << "? File not found.\n";
//        }
//    }
//
//    void syncToCloud(const string& fileName) {
//        if (fileName.empty()) return;
//
//        try {
//            syncQueue.push_back(fileName);
//            cout << "Syncing file '" << fileName << "' to cloud...\n";
//        }
//        catch (...) {
//            cout << "? Failed to add to sync queue\n";
//        }
//    }
//
//    void processSyncQueue() {
//        while (!syncQueue.empty()) {
//            string fileToSync = syncQueue[0];
//            syncQueue.erase(0);
//            cout << "File '" << fileToSync << "' synced to cloud.\n";
//        }
//    }
//
//    void showRecentFiles(User* user) {
//        if (!user) {
//            cout << "? No user is logged in.\n";
//            return;
//        }
//        user->showRecentFiles();
//    }
//
//    bool resetPassword(const string& userName, const string& answer, const string& newPassword) {
//        if (userName.empty()) {
//            cout << "? User name cannot be empty\n";
//            return false;
//        }
//        if (newPassword.empty()) {
//            cout << "? New password cannot be empty\n";
//            return false;
//        }
//
//        for (unsigned int i = 0; i < userGraph.size(); i++) {
//            if (userGraph[i].first == userName) {
//                if (userGraph[i].second->resetPassword(answer, newPassword)) {
//                    cout << "? Password reset successfully.\n";
//                    return true;
//                }
//                cout << "? Security answer incorrect.\n";
//                return false;
//            }
//        }
//        cout << "? User not found.\n";
//        return false;
//    }
//
//    void createGroup(const string& groupName, User* adminUser) {
//        if (!adminUser) {
//            cout << "? Admin user not authenticated\n";
//            return;
//        }
//        if (adminUser->userRole != Role::Admin) {
//            cout << "? Only admins can create groups.\n";
//            return;
//        }
//        if (groupName.empty()) {
//            cout << "? Group name cannot be empty\n";
//            return;
//        }
//
//        // Check if group already exists
//        for (unsigned int i = 0; i < groups.size(); i++) {
//            if (groups[i].first == groupName) {
//                cout << "? Group already exists.\n";
//                return;
//            }
//        }
//
//        try {
//            Group* newGroup = new Group(groupName);
//            newGroup->addMember(adminUser);  // Add admin as first member
//            groups.push_back({ groupName, newGroup });
//            cout << "? Group '" << groupName << "' created successfully.\n";
//        }
//        catch (...) {
//            cout << "? Failed to create group\n";
//        }
//    }
//
//    void addToGroup(const string& groupName, const string& userName, User* adminUser) {
//        if (!adminUser) {
//            cout << "? Admin user not authenticated\n";
//            return;
//        }
//        if (adminUser->userRole != Role::Admin) {
//            cout << "? Only admins can add to groups.\n";
//            return;
//        }
//        if (groupName.empty() || userName.empty()) {
//            cout << "? Group and user names cannot be empty\n";
//            return;
//        }
//
//        // Find the group
//        Group* group = nullptr;
//        for (unsigned int i = 0; i < groups.size(); i++) {
//            if (groups[i].first == groupName) {
//                group = groups[i].second;
//                break;
//            }
//        }
//        if (!group) {
//            cout << "? Group not found.\n";
//            return;
//        }
//
//        // Find the user to add
//        User* userToAdd = nullptr;
//        for (unsigned int i = 0; i < userGraph.size(); i++) {
//            if (userGraph[i].first == userName) {
//                userToAdd = userGraph[i].second;
//                break;
//            }
//        }
//        if (!userToAdd) {
//            cout << "? User not found.\n";
//            return;
//        }
//
//        try {
//            group->addMember(userToAdd);
//            cout << "? User '" << userName << "' added to group '" << groupName << "'.\n";
//        }
//        catch (...) {
//            cout << "? Failed to add user to group\n";
//        }
//    }
//
//    void grantGroupPermission(const string& groupName, const string& fileName, Role role, User* adminUser) {
//        if (!adminUser) {
//            cout << "? Admin user not authenticated\n";
//            return;
//        }
//        if (adminUser->userRole != Role::Admin) {
//            cout << "? Only admins can grant group permissions.\n";
//            return;
//        }
//        if (groupName.empty() || fileName.empty()) {
//            cout << "? Group and file names cannot be empty\n";
//            return;
//        }
//
//        // Find the group
//        for (unsigned int i = 0; i < groups.size(); i++) {
//            if (groups[i].first == groupName) {
//                try {
//                    groups[i].second->grantGroupPermission(fileName, role);
//                    cout << "? Permission " << (role == Role::Admin ? "Admin" :
//                        (role == Role::Editor ? "Editor" : "Viewer"))
//                        << " granted to group '" << groupName << "' for file '" << fileName << "'.\n";
//                    return;
//                }
//                catch (...) {
//                    cout << "? Failed to grant permission\n";
//                    return;
//                }
//            }
//        }
//        cout << "? Group not found.\n";
//    }
//    void logoutUser(User*& user) {
//        if (user) {
//            cout << "You are logged out" << endl;
//            user = nullptr;
//        }
//        else {
//            cout << "? No user is currently logged in." << endl;
//        }
//    }
//
//    void compressFile(const string& fileName, bool useRLE = true) {
//        if (fileName.empty()) {
//            cout << "? File name cannot be empty\n";
//            return;
//        }
//
//        Node* file = searchFile(root, fileName);
//        if (file && file->isFile && file->versionHead) {
//            try {
//                string content = file->versionHead->content;
//                bool isCompressed = file->versionHead->isCompressed;
//                string compressionMethod = file->versionHead->compressionMethod;
//
//                // If already compressed, decompress first to get raw content
//                if (isCompressed) {
//                    if (compressionMethod == "RLE") {
//                        content = runLengthDecode(content);
//                    }
//                    else if (compressionMethod == "Dictionary") {
//                        content = dictionaryDecompress(content);
//                    }
//                }
//
//                cout << "Original content: " << content << endl;
//
//                string compressed;
//                string newMethod;
//                if (useRLE) {
//                    compressed = runLengthEncode(content);
//                    newMethod = "RLE";
//                    cout << "RLE compressed content: " << compressed << endl;
//                }
//                else {
//                    compressed = dictionaryCompress(content);
//                    newMethod = "Dictionary";
//                    cout << "Dictionary compressed content: " << compressed << endl;
//                }
//
//                file->addVersion(compressed, true, newMethod);
//                cout << "? File '" << fileName << "' compressed using " << (useRLE ? "RLE" : "Dictionary") << " method.\n";
//            }
//            catch (...) {
//                cout << "? Failed to compress file\n";
//            }
//        }
//        else {
//            cout << "? File not found or no content to compress.\n";
//        }
//    }
//
//    void decompressFile(const string& fileName, bool useRLE = true) {
//        if (fileName.empty()) {
//            cout << "? File name cannot be empty\n";
//            return;
//        }
//
//        Node* file = searchFile(root, fileName);
//        if (file && file->isFile && file->versionHead) {
//            try {
//                if (!file->versionHead->isCompressed) {
//                    cout << "? File content is not compressed.\n";
//                    return;
//                }
//
//                string compressed = file->versionHead->content;
//                string compressionMethod = file->versionHead->compressionMethod;
//
//                // Verify the compression method matches the requested decompression
//                if ((useRLE && compressionMethod != "RLE") || (!useRLE && compressionMethod != "Dictionary")) {
//                    cout << "? Compression method mismatch. File is compressed with " << compressionMethod << ".\n";
//                    return;
//                }
//
//                cout << "Compressed content: " << compressed << endl;
//
//                string decompressed;
//                if (useRLE) {
//                    decompressed = runLengthDecode(compressed);
//                    cout << "RLE decompressed content: " << decompressed << endl;
//                }
//                else {
//                    decompressed = dictionaryDecompress(compressed);
//                    cout << "Dictionary decompressed content: " << decompressed << endl;
//                }
//
//                file->addVersion(decompressed, false, "None");
//                cout << "? File '" << fileName << "' decompressed.\n";
//            }
//            catch (...) {
//                cout << "? Failed to decompress file\n";
//            }
//        }
//        else {
//            cout << "? File not found or no content to decompress.\n";
//        }
//    }
//};
//
//void displayMenu(bool isAdmin) {
//    cout << "\n--- Google Drive System ---\n";
//    cout << "1. Add User (Admin only)\n2. Authenticate User\n3. Add Folder\n4. Add File\n5. Display Structure\n6. Delete File\n";
//    cout << "7. Restore File\n8. Search File\n9. Share File\n10. Show Shared Files\n11. View File Versions\n";
//    cout << "12. Rollback File Version\n13. Update File\n14. Process Sync Queue\n15. Show Recent Files\n";
//    cout << "16. Reset Password\n17. Create Group\n18. Add to Group\n19. Grant Group Permission\n";
//    cout << "20. Compress File\n21. Decompress File\n22. Logout\n23. Exit\n";
//}
//
//int main() {
//    FileSystem fs;
//    User* currentUser = nullptr;
//
//    try {
//        fs.addUser("admin", "admin123", Role::Admin, "What's your favorite color?", "blue");
//    }
//    catch (...) {
//        cerr << "Failed to initialize admin user" << endl;
//        return 1;
//    }
//
//    int choice;
//    string input;
//    string parent, name, type, date, owner, content, userName, password, user1, user2, fileName;
//    string groupName, securityAnswer, newPassword;
//    unsigned int size;
//    int versionNumber;
//
//    while (true) {
//        if (currentUser) {
//            cout << "\nLogged in as: " << currentUser->name << " ("
//                << (currentUser->userRole == Role::Admin ? "Admin" :
//                    currentUser->userRole == Role::Editor ? "Editor" : "Viewer") << ")\n";
//        }
//        displayMenu(currentUser && currentUser->userRole == Role::Admin);
//
//        while (true) {
//            cout << "Enter choice (1-23): ";
//            getline(cin, input);
//
//            bool valid = !input.empty();
//            for (unsigned int i = 0; i < input.length(); i++) {
//                if (!isdigit(input[i])) {
//                    valid = false;
//                    break;
//                }
//            }
//
//            if (valid) {
//                try {
//                    choice = stoi(input);
//                    if (choice >= 1 && choice <= 23) break;
//                }
//                catch (...) {
//                    valid = false;
//                }
//            }
//
//            cout << "! Invalid choice. Please enter a number between 1 and 23.\n";
//        }
//
//        if (choice != 1 && choice != 2 && choice != 16 && choice != 23) {
//            if (!currentUser) {
//                cout << "? Please authenticate first.\n";
//                continue;
//            }
//        }
//
//        try {
//            switch (choice) {
//            case 1: {  // Add User (Admin only)
//                if (currentUser && currentUser->userRole != Role::Admin) {
//                    cout << "? Permission denied. Only Admins can add users.\n";
//                    break;
//                }
//                cout << "Enter user name: "; getline(cin, userName);
//                cout << "Enter password: "; getline(cin, password);
//
//                // Role input validation
//                while (true) {
//                    cout << "Enter role (Admin/Editor/Viewer): ";
//                    getline(cin, name);
//
//                    // Convert to lowercase for case-insensitive comparison
//                    string lowerName;
//                    for (char c : name) {
//                        lowerName += tolower(c);
//                    }
//
//                    if (lowerName == "admin" || lowerName == "editor" || lowerName == "viewer") {
//                        // Convert first letter to uppercase and rest to lowercase
//                        name[0] = toupper(name[0]);
//                        for (size_t i = 1; i < name.size(); i++) {
//                            name[i] = tolower(name[i]);
//                        }
//                        break;
//                    }
//                    cout << "! Invalid role. Please enter exactly 'Admin', 'Editor' or 'Viewer'.\n";
//                }
//
//                cout << "Enter security question: "; getline(cin, parent);
//                cout << "Enter security answer: "; getline(cin, content);
//                Role role = (name == "Admin") ? Role::Admin : (name == "Editor") ? Role::Editor : Role::Viewer;
//                fs.addUser(userName, password, role, parent, content);
//                break;
//            }
//
//            case 2: {  // Authenticate User
//                cout << "Enter user name: "; getline(cin, userName);
//                cout << "Enter password: "; getline(cin, password);
//                currentUser = fs.authenticateUser(userName, password);
//                break;
//            }
//            case 3: {  // Add Folder
//                cout << "Enter parent folder name (or type 'Drive' for root): ";
//                getline(cin, parent);
//                cout << "Enter new folder name: "; getline(cin, name);
//                fs.addFolder(parent, name);
//                break;
//            }
//
//            case 4: {  // Add File (Admin/Editor only)
//                if (currentUser->userRole == Role::Viewer) {
//                    cout << "? Permission denied. Viewers cannot add files.\n";
//                    break;
//                }
//                cout << "Enter parent folder: "; getline(cin, parent);
//                cout << "Enter file name: "; getline(cin, name);
//                cout << "Enter size: ";
//                while (!(cin >> size)) {
//                    cin.clear();
//                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
//                    cout << "? Invalid input. Enter positive integer for size: ";
//                }
//                cin.ignore();
//                cout << "Enter type: "; getline(cin, type);
//                cout << "Enter date: "; getline(cin, date);
//                cout << "Enter owner: "; getline(cin, owner);
//                fs.addFile(parent, name, size, type, date, owner, currentUser);
//                break;
//            }
//
//            case 5: {  // Display Structure
//                fs.display();
//                break;
//            }
//
//            case 6: {  // Delete File (Admin/Editor only)
//                if (currentUser->userRole == Role::Viewer) {
//                    cout << "? Permission denied. Viewers cannot delete files.\n";
//                    break;
//                }
//                cout << "Enter parent folder: "; getline(cin, parent);
//                cout << "Enter file name to delete: "; getline(cin, name);
//                fs.deleteFile(parent, name, currentUser);
//                break;
//            }
//
//            case 7: {  // Restore File (Admin only)
//                if (currentUser->userRole != Role::Admin) {
//                    cout << "? Permission denied. Only Admins can restore files.\n";
//                    break;
//                }
//                fs.restoreFile();
//                break;
//            }
//
//            case 8: {  // Search File
//                cout << "Enter file name to search: "; getline(cin, name);
//                fs.searchFileByName(name, currentUser);
//                break;
//            }
//
//            case 9: {  // Share File
//                cout << "Enter owner user: "; getline(cin, user1);
//                cout << "Enter receiver user: "; getline(cin, user2);
//                cout << "Enter file name to share: "; getline(cin, fileName);
//                cout << "Enter permission level (Admin/Editor/Viewer): "; getline(cin, name);
//                Role role = (name == "Admin") ? Role::Admin : (name == "Editor") ? Role::Editor : Role::Viewer;
//                fs.shareFile(user1, user2, fileName, role);
//                break;
//            }
//
//            case 10: {  // Show Shared Files
//                cout << "Enter user to check shares: "; getline(cin, user1);
//                fs.showSharedFiles(user1);
//                break;
//            }
//
//            case 11: {  // View File Versions
//                cout << "Enter file name to view versions: "; getline(cin, name);
//                fs.viewFileVersions(name);
//                break;
//            }
//
//            case 12: {  // Rollback File Version
//                cout << "Enter file name to rollback: "; getline(cin, name);
//                cout << "Enter version number to rollback to: ";
//                while (!(cin >> versionNumber) || versionNumber <= 0) {
//                    cin.clear();
//                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
//                    cout << "? Invalid input. Enter positive integer: ";
//                }
//                cin.ignore();
//                fs.rollbackFileVersion(name, versionNumber);
//                break;
//            }
//
//            case 13: {  // Update File (Admin/Editor only)
//                if (currentUser->userRole == Role::Viewer) {
//                    cout << "? Permission denied. Viewers cannot update files.\n";
//                    break;
//                }
//                cout << "Enter file name to update: "; getline(cin, name);
//                cout << "Enter new content: "; getline(cin, content);
//                fs.updateFile(name, content, currentUser);
//                break;
//            }
//
//            case 14: {  // Process Sync Queue
//                fs.processSyncQueue();
//                break;
//            }
//
//            case 15: {  // Show Recent Files
//                fs.showRecentFiles(currentUser);
//                break;
//            }
//
//            case 16: {  // Reset Password
//                cout << "Enter user name: "; getline(cin, userName);
//                cout << "Enter security answer: "; getline(cin, securityAnswer);
//                cout << "Enter new password: "; getline(cin, newPassword);
//                fs.resetPassword(userName, securityAnswer, newPassword);
//                break;
//            }
//            case 17: {  // Create Group (Admin only)
//                if (currentUser && currentUser->userRole != Role::Admin) {
//                    cout << "? Permission denied. Only Admins can create groups.\n";
//                    break;
//                }
//                cout << "Enter group name: ";
//                getline(cin, groupName);
//                fs.createGroup(groupName, currentUser);  // Pass currentUser as parameter
//                break;
//            }
//
//            case 18: {  // Add to Group (Admin only)
//                if (currentUser && currentUser->userRole != Role::Admin) {
//                    cout << "? Permission denied. Only Admins can add to groups.\n";
//                    break;
//                }
//                cout << "Enter group name: ";
//                getline(cin, groupName);
//                cout << "Enter user name to add: ";
//                getline(cin, userName);
//                fs.addToGroup(groupName, userName, currentUser);  // Pass currentUser as parameter
//                break;
//            }
//
//            case 19: {  // Grant Group Permission (Admin only)
//                if (currentUser && currentUser->userRole != Role::Admin) {
//                    cout << "? Permission denied. Only Admins can grant group permissions.\n";
//                    break;
//                }
//                cout << "Enter group name: ";
//                getline(cin, groupName);
//                cout << "Enter file name: ";
//                getline(cin, fileName);
//                cout << "Enter permission level (Admin/Editor/Viewer): ";
//                getline(cin, name);
//                Role role = (name == "Admin") ? Role::Admin : (name == "Editor") ? Role::Editor : Role::Viewer;
//                fs.grantGroupPermission(groupName, fileName, role, currentUser);  // Pass currentUser as parameter
//                break;
//            }
//            case 20: {  // Compress File
//                cout << "Enter file name to compress: "; getline(cin, fileName);
//                cout << "Use RLE? (y/n): "; getline(cin, name);
//                fs.compressFile(fileName, name == "y" || name == "Y");
//                break;
//            }
//
//            case 21: {  // Decompress File
//                cout << "Enter file name to decompress: "; getline(cin, fileName);
//                cout << "Use RLE? (y/n): "; getline(cin, name);
//                fs.decompressFile(fileName, name == "y" || name == "Y");
//                break;
//            }
//
//            case 22: {  // Logout
//                fs.logoutUser(currentUser);
//                break;
//            }
//
//            case 23: {  // Exit
//                cout << "Exiting...\n";
//                return 0;
//            }
//
//            default:
//                cout << "? Invalid choice.\n";
//            }
//        }
//        catch (const exception& e) {
//            cout << "? Error: " << e.what() << endl;
//            cin.clear();
//            cin.ignore(numeric_limits<streamsize>::max(), '\n');
//        }
//    }
//    return 0;
//}