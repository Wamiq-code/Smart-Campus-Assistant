#include <iostream>
#include <string>
using namespace std;

int readInt() {
    int x;
    while (!(cin >> x)) {
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cin.ignore(1000, '\n');
    return x;
}

double readDouble() {
    double x;
    while (!(cin >> x)) {
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cin.ignore(1000, '\n');
    return x;
}

string readLine() {
    string s;
    getline(cin, s);
    return s;
}

string pad(string s, int width) {
    while ((int)s.length() < width) s += " ";
    return s;
}

string cgpaText(double g) {
    int t = (int)(g * 10 + 0.5);
    return to_string(t / 10) + "." + to_string(t % 10);
}

double round2(double x) {
    return (int)(x * 100 + 0.5) / 100.0;
}

struct Student {
    int id;
    string name;
    double cgpa;
};

void printStudent(const Student& s) {
    cout << pad(to_string(s.id), 8) << pad(s.name, 20) << cgpaText(s.cgpa) << endl;
}

void printHeader() {
    cout << pad("ID", 8) << pad("Name", 20) << "CGPA" << endl;
}

struct Node {
    Student data;
    Node* next;
};

class StudentList {
    Node* head;
    Node* tail;
    int count;

public:
    StudentList() {
        head = NULL;
        tail = NULL;
        count = 0;
    }

    ~StudentList() { clear(); }

    void clear() {
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = NULL;
        count = 0;
    }

    bool isEmpty() { return head == NULL; }
    int size() { return count; }

    Node* search(int id) {
        Node* cur = head;
        while (cur != NULL) {
            if (cur->data.id == id) return cur;
            cur = cur->next;
        }
        return NULL;
    }

    bool insert(Student s) {
        if (search(s.id) != NULL) return false;
        Node* n = new Node;
        n->data = s;
        n->next = NULL;
        if (head == NULL) {
            head = n;
            tail = n;
        }
        else {
            tail->next = n;
            tail = n;
        }
        count++;
        return true;
    }

    bool remove(int id, Student& removed) {
        Node* cur = head;
        Node* prev = NULL;
        while (cur != NULL && cur->data.id != id) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == NULL) return false;
        removed = cur->data;
        if (prev == NULL) head = cur->next;
        else prev->next = cur->next;
        if (cur == tail) tail = prev;
        delete cur;
        count--;
        return true;
    }

    bool update(int id, Student s) {
        Node* n = search(id);
        if (n == NULL) return false;
        n->data = s;
        return true;
    }

    void display() {
        if (head == NULL) {
            cout << "List is empty." << endl;
            return;
        }
        printHeader();
        Node* cur = head;
        while (cur != NULL) {
            printStudent(cur->data);
            cur = cur->next;
        }
    }

    int toArray(Student arr[]) {
        int i = 0;
        Node* cur = head;
        while (cur != NULL) {
            arr[i] = cur->data;
            i++;
            cur = cur->next;
        }
        return i;
    }

    void fromArray(Student arr[], int n) {
        clear();
        for (int i = 0; i < n; i++) insert(arr[i]);
    }
};

const int MAXN = 5000;
// sortKey: 1 = name, 2 = id, 3 = cgpa
int sortKey = 2;
long long comparisons = 0;
long long swapCount = 0;
Student mergeTemp[MAXN];

// every comparison and swap is counted for the evaluation tables
bool isLess(const Student& a, const Student& b) {
    comparisons++;
    if (sortKey == 1) return a.name < b.name;
    if (sortKey == 2) return a.id < b.id;
    return a.cgpa < b.cgpa;
}

void swapStudents(Student& a, Student& b) {
    swapCount++;
    Student t = a;
    a = b;
    b = t;
}

void bubbleSort(Student a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (isLess(a[j + 1], a[j])) {
                swapStudents(a[j], a[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void insertionSort(Student a[], int n) {
    for (int i = 1; i < n; i++) {
        int j = i;
        while (j > 0 && isLess(a[j], a[j - 1])) {
            swapStudents(a[j], a[j - 1]);
            j--;
        }
    }
}

void selectionSort(Student a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int smallest = i;
        for (int j = i + 1; j < n; j++) {
            if (isLess(a[j], a[smallest])) smallest = j;
        }
        if (smallest != i) swapStudents(a[i], a[smallest]);
    }
}

void shellSort(Student a[], int n) {
    for (int gap = n / 2; gap > 0; gap = gap / 2) {
        for (int i = gap; i < n; i++) {
            int j = i;
            while (j >= gap && isLess(a[j], a[j - gap])) {
                swapStudents(a[j], a[j - gap]);
                j = j - gap;
            }
        }
    }
}

// merge counts copies into the temp array as swaps
void mergeParts(Student a[], int left, int mid, int right) {
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        if (isLess(a[j], a[i])) mergeTemp[k++] = a[j++];
        else mergeTemp[k++] = a[i++];
        swapCount++;
    }
    while (i <= mid) {
        mergeTemp[k++] = a[i++];
        swapCount++;
    }
    while (j <= right) {
        mergeTemp[k++] = a[j++];
        swapCount++;
    }
    for (k = left; k <= right; k++) a[k] = mergeTemp[k];
}

void mergeSort(Student a[], int left, int right) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    mergeSort(a, left, mid);
    mergeSort(a, mid + 1, right);
    mergeParts(a, left, mid, right);
}

int partitionParts(Student a[], int low, int high) {
    int mid = (low + high) / 2;
    swapStudents(a[mid], a[high]);
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (isLess(a[j], a[high])) {
            i++;
            if (i != j) swapStudents(a[i], a[j]);
        }
    }
    swapStudents(a[i + 1], a[high]);
    return i + 1;
}

void quickSort(Student a[], int low, int high) {
    if (low >= high) return;
    int p = partitionParts(a, low, high);
    quickSort(a, low, p - 1);
    quickSort(a, p + 1, high);
}

void heapify(Student a[], int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;
    if (l < n && isLess(a[largest], a[l])) largest = l;
    if (r < n&& isLess(a[largest], a[r])) largest = r;
    if (largest != i) {
        swapStudents(a[i], a[largest]);
        heapify(a, n, largest);
    }
}

void heapSort(Student a[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) heapify(a, n, i);
    for (int i = n - 1; i > 0; i--) {
        swapStudents(a[0], a[i]);
        heapify(a, i, 0);
    }
}

string sortNames[7] = { "Bubble", "Insertion", "Selection", "Shell", "Merge", "Quick", "Heap" };

void runSort(int which, Student a[], int n) {
    comparisons = 0;
    swapCount = 0;
    if (which == 1) bubbleSort(a, n);
    else if (which == 2) insertionSort(a, n);
    else if (which == 3) selectionSort(a, n);
    else if (which == 4) shellSort(a, n);
    else if (which == 5) mergeSort(a, 0, n - 1);
    else if (which == 6) quickSort(a, 0, n - 1);
    else heapSort(a, n);
}

struct Action {
    int type;
    Student oldRec;
    Student newRec;
};

// stack of actions for undo and redo: push, pop, peek
class ActionStack {
    Action items[100];
    int top;

public:
    ActionStack() { top = -1; }
    bool isEmpty() { return top == -1; }
    bool isFull() { return top == 99; }
    void clear() { top = -1; }

    bool push(Action a) {
        if (isFull()) return false;
        top++;
        items[top] = a;
        return true;
    }

    bool pop(Action& a) {
        if (isEmpty()) return false;
        a = items[top];
        top--;
        return true;
    }

    bool peek(Action& a) {
        if (isEmpty()) return false;
        a = items[top];
        return true;
    }
};

struct Request {
    int studentId;
    string text;
};

const int QUEUE_SIZE = 50;

// circular array queue: frontIndex moves forward and % wraps around
class RequestQueue {
    Request items[QUEUE_SIZE];
    int frontIndex;
    int count;

public:
    RequestQueue() {
        frontIndex = 0;
        count = 0;
    }
    bool isEmpty() { return count == 0; }
    bool isFull() { return count == QUEUE_SIZE; }
    int size() { return count; }

    bool enqueue(Request r) {
        if (isFull()) return false;
        items[(frontIndex + count) % QUEUE_SIZE] = r;
        count++;
        return true;
    }

    bool dequeue(Request& r) {
        if (isEmpty()) return false;
        r = items[frontIndex];
        frontIndex = (frontIndex + 1) % QUEUE_SIZE;
        count--;
        return true;
    }

    bool peek(Request& r) {
        if (isEmpty()) return false;
        r = items[frontIndex];
        return true;
    }
};

// binary search only works on data sorted by id
int linearSearch(Student a[], int n, int id, long long& steps) {
    steps = 0;
    for (int i = 0; i < n; i++) {
        steps++;
        if (a[i].id == id) return i;
    }
    return -1;
}

int binarySearchLoop(Student a[], int n, int id, long long& steps) {
    steps = 0;
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        steps++;
        if (a[mid].id == id) return mid;
        else if (a[mid].id < id) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int binarySearchRec(Student a[], int low, int high, int id, long long& steps) {
    if (low > high) return -1;
    int mid = (low + high) / 2;
    steps++;
    if (a[mid].id == id) return mid;
    if (a[mid].id < id) return binarySearchRec(a, mid + 1, high, id, steps);
    return binarySearchRec(a, low, mid - 1, id, steps);
}

struct ChainNode {
    int key;
    ChainNode* next;
};

class ChainTable {
    ChainNode** table;
    int size;

public:
    long long collisions, insertProbes, searchProbes;

    ChainTable(int s) {
        size = s;
        table = new ChainNode * [size];
        for (int i = 0; i < size; i++) table[i] = NULL;
        collisions = 0;
        insertProbes = 0;
        searchProbes = 0;
    }

    ~ChainTable() {
        for (int i = 0; i < size; i++) {
            while (table[i] != NULL) {
                ChainNode* t = table[i];
                table[i] = t->next;
                delete t;
            }
        }
        delete[] table;
    }

    void insert(int key) {
        int i = key % size;
        if (table[i] != NULL) collisions++;
        insertProbes++;
        ChainNode* n = new ChainNode;
        n->key = key;
        n->next = table[i];
        table[i] = n;
    }

    bool search(int key) {
        ChainNode* cur = table[key % size];
        while (cur != NULL) {
            searchProbes++;
            if (cur->key == key) return true;
            cur = cur->next;
        }
        return false;
    }
};

const int EMPTY = -1;

// linear probing (step 1) and double hashing (step 7 - key % 7)
class OpenTable {
    int* table;
    int size;
    bool useDouble;

    int stepFor(int key) {
        if (useDouble) return 7 - (key % 7);
        return 1;
    }

public:
    long long collisions, insertProbes, searchProbes, failed;

    OpenTable(int s, bool dbl) {
        size = s;
        useDouble = dbl;
        table = new int[size];
        for (int i = 0; i < size; i++) table[i] = EMPTY;
        collisions = 0;
        insertProbes = 0;
        searchProbes = 0;
        failed = 0;
    }

    ~OpenTable() { delete[] table; }

    void insert(int key) {
        int start = key % size;
        int step = stepFor(key);
        if (table[start] != EMPTY) collisions++;
        for (int k = 0; k < size; k++) {
            int pos = (start + k * step) % size;
            insertProbes++;
            if (table[pos] == EMPTY) {
                table[pos] = key;
                return;
            }
        }
        failed++;
    }

    bool search(int key) {
        int start = key % size;
        int step = stepFor(key);
        for (int k = 0; k < size; k++) {
            int pos = (start + k * step) % size;
            searchProbes++;
            if (table[pos] == EMPTY) return false;
            if (table[pos] == key) return true;
        }
        return false;
    }
};

struct Course {
    string code;
    string name;
};

struct TreeNode {
    Course data;
    TreeNode* left;
    TreeNode* right;
};

class CourseTree {
    TreeNode* root;

    TreeNode* insertNode(TreeNode* node, Course c) {
        if (node == NULL) {
            TreeNode* n = new TreeNode;
            n->data = c;
            n->left = NULL;
            n->right = NULL;
            return n;
        }
        if (c.code < node->data.code) node->left = insertNode(node->left, c);
        else if (c.code > node->data.code) node->right = insertNode(node->right, c);
        return node;
    }

    TreeNode* findMin(TreeNode* node) {
        while (node->left != NULL) node = node->left;
        return node;
    }

    TreeNode* removeNode(TreeNode* node, string code, bool& found) {
        if (node == NULL) return NULL;
        if (code < node->data.code) {
            node->left = removeNode(node->left, code, found);
        }
        else if (code > node->data.code) {
            node->right = removeNode(node->right, code, found);
        }
        else {
            found = true;
            if (node->left == NULL) {
                TreeNode* r = node->right;
                delete node;
                return r;
            }
            if (node->right == NULL) {
                TreeNode* l = node->left;
                delete node;
                return l;
            }
            TreeNode* m = findMin(node->right);
            node->data = m->data;
            bool dummy = false;
            node->right = removeNode(node->right, m->data.code, dummy);
        }
        return node;
    }

    void inorder(TreeNode* n) {
        if (n == NULL) return;
        inorder(n->left);
        cout << n->data.code << " " << n->data.name << endl;
        inorder(n->right);
    }

    void preorder(TreeNode* n) {
        if (n == NULL) return;
        cout << n->data.code << " " << n->data.name << endl;
        preorder(n->left);
        preorder(n->right);
    }

    void postorder(TreeNode* n) {
        if (n == NULL) return;
        postorder(n->left);
        postorder(n->right);
        cout << n->data.code << " " << n->data.name << endl;
    }

public:
    CourseTree() { root = NULL; }

    void insert(Course c) { root = insertNode(root, c); }

    bool remove(string code) {
        bool found = false;
        root = removeNode(root, code, found);
        return found;
    }

    TreeNode* search(string code) {
        TreeNode* cur = root;
        while (cur != NULL) {
            if (code == cur->data.code) return cur;
            if (code < cur->data.code) cur = cur->left;
            else cur = cur->right;
        }
        return NULL;
    }

    void showInorder() { inorder(root); }
    void showPreorder() { preorder(root); }
    void showPostorder() { postorder(root); }

    void showLevelOrder() {
        if (root == NULL) return;
        TreeNode* q[200];
        int front = 0, back = 0;
        q[back++] = root;
        while (front < back) {
            TreeNode* cur = q[front++];
            cout << cur->data.code << " " << cur->data.name << endl;
            if (cur->left != NULL) q[back++] = cur->left;
            if (cur->right != NULL) q[back++] = cur->right;
        }
    }
};

// department / program / course tree: first child + next sibling
struct HNode {
    string name;
    HNode* firstChild;
    HNode* nextSibling;
};

HNode* addChild(HNode* parent, string name) {
    HNode* n = new HNode;
    n->name = name;
    n->firstChild = NULL;
    n->nextSibling = NULL;
    if (parent->firstChild == NULL) {
        parent->firstChild = n;
    }
    else {
        HNode* cur = parent->firstChild;
        while (cur->nextSibling != NULL) cur = cur->nextSibling;
        cur->nextSibling = n;
    }
    return n;
}

void printHierarchy(HNode* node, int depth) {
    if (node == NULL) return;
    for (int i = 0; i < depth; i++) cout << "    ";
    cout << node->name << endl;
    printHierarchy(node->firstChild, depth + 1);
    printHierarchy(node->nextSibling, depth);
}

HNode* buildHierarchy() {
    HNode* uni = new HNode;
    uni->name = "University";
    uni->firstChild = NULL;
    uni->nextSibling = NULL;

    HNode* cs = addChild(uni, "Department of Computer Science");
    HNode* bscs = addChild(cs, "BS Computer Science");
    addChild(bscs, "CS101 Programming Fundamentals");
    addChild(bscs, "CS201 Data Structures and Algorithms");
    addChild(bscs, "CS301 Operating Systems");
    HNode* bsse = addChild(cs, "BS Software Engineering");
    addChild(bsse, "SE201 Software Requirements");
    addChild(bsse, "SE301 Software Design");

    HNode* ee = addChild(uni, "Department of Electrical Engineering");
    HNode* bsee = addChild(ee, "BS Electrical Engineering");
    addChild(bsee, "EE101 Circuit Analysis");
    addChild(bsee, "EE201 Digital Logic Design");

    HNode* bba = addChild(uni, "Department of Management");
    HNode* bsba = addChild(bba, "BBA");
    addChild(bsba, "MG101 Principles of Management");
    addChild(bsba, "MG201 Entrepreneurship");
    return uni;
}

// campus map: 15 buildings, 28 walkways, distances in metres
const int V = 15;
const int MAXE = 40;
const int INF = 1000000;

string buildingNames[V] = {
    "Main Gate", "Admin Block", "Library", "CS Department", "Engineering Block",
    "Cafeteria", "Mosque", "Auditorium", "Sports Complex", "Hostel A",
    "Hostel B", "Medical Center", "Business School", "Parking", "Labs Block"
};

struct AdjNode {
    int to;
    int w;
    AdjNode* next;
};

AdjNode* adj[V];
int edgeFrom[MAXE], edgeTo[MAXE], edgeW[MAXE];
int edgeCount = 0;

void addEdge(int u, int v, int w) {
    edgeFrom[edgeCount] = u;
    edgeTo[edgeCount] = v;
    edgeW[edgeCount] = w;
    edgeCount++;

    AdjNode* a = new AdjNode;
    a->to = v;
    a->w = w;
    a->next = adj[u];
    adj[u] = a;

    AdjNode* b = new AdjNode;
    b->to = u;
    b->w = w;
    b->next = adj[v];
    adj[v] = b;
}

void buildMap() {
    for (int i = 0; i < V; i++) adj[i] = NULL;
    edgeCount = 0;
    int data[28][3] = {
        { 0, 1, 120 },{ 0, 13, 80 },{ 0, 6, 150 },{ 1, 2, 90 },{ 1, 12, 110 },
        { 1, 7, 140 },{ 2, 3, 70 },{ 2, 5, 100 },{ 3, 4, 60 },{ 3, 14, 50 },
        { 4, 14, 65 },{ 4, 8, 180 },{ 5, 6, 90 },{ 5, 9, 130 },{ 6, 11, 120 },
        { 7, 12, 85 },{ 7, 8, 160 },{ 8, 10, 140 },{ 9, 10, 60 },{ 9, 11, 110 },
        { 10, 13, 250 },{ 11, 13, 170 },{ 12, 2, 95 },{ 13, 1, 100 },{ 14, 5, 120 },
        { 12, 3, 130 },{ 7, 2, 105 },{ 4, 7, 150 }
    };
    for (int i = 0; i < 28; i++) addEdge(data[i][0], data[i][1], data[i][2]);
}

void showBuildings() {
    for (int i = 0; i < V; i++) cout << pad(to_string(i), 4) << buildingNames[i] << endl;
}

void printPath(int parent[], int target) {
    if (parent[target] != -1) {
        printPath(parent, parent[target]);
        cout << " -> ";
    }
    cout << buildingNames[target];
}

// small queue of building numbers for BFS
class IntQueue {
    int items[V];
    int frontIndex, backIndex;

public:
    IntQueue() {
        frontIndex = 0;
        backIndex = 0;
    }
    bool isEmpty() { return frontIndex == backIndex; }
    void enqueue(int x) { items[backIndex++] = x; }
    int dequeue() { return items[frontIndex++]; }
};

int bfs(int start, int target, bool printIt) {
    int level[V];
    int parent[V];
    for (int i = 0; i < V; i++) {
        level[i] = -1;
        parent[i] = -1;
    }
    IntQueue q;
    level[start] = 0;
    q.enqueue(start);
    while (!q.isEmpty()) {
        int u = q.dequeue();
        for (AdjNode* e = adj[u]; e != NULL; e = e->next) {
            if (level[e->to] == -1) {
                level[e->to] = level[u] + 1;
                parent[e->to] = u;
                q.enqueue(e->to);
            }
        }
    }
    if (level[target] == -1) {
        if (printIt) cout << "No route." << endl;
        return -1;
    }
    if (printIt) {
        printPath(parent, target);
        cout << endl;
        cout << "Walkways used: " << level[target] << endl;
    }
    return level[target];
}

void dfs(int u, bool visited[]) {
    visited[u] = true;
    for (AdjNode* e = adj[u]; e != NULL; e = e->next) {
        if (!visited[e->to]) dfs(e->to, visited);
    }
}

int dijkstra(int start, int target, bool printIt) {
    int dist[V];
    int parent[V];
    bool done[V];
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;
        done[i] = false;
    }
    dist[start] = 0;
    for (int round = 0; round < V; round++) {
        int u = -1;
        for (int i = 0; i < V; i++) {
            if (!done[i] && dist[i] < INF && (u == -1 || dist[i] < dist[u])) u = i;
        }
        if (u == -1) break;
        done[u] = true;
        for (AdjNode* e = adj[u]; e != NULL; e = e->next) {
            if (dist[u] + e->w < dist[e->to]) {
                dist[e->to] = dist[u] + e->w;
                parent[e->to] = u;
            }
        }
    }
    if (dist[target] == INF) {
        if (printIt) cout << "No route." << endl;
        return -1;
    }
    if (printIt) {
        printPath(parent, target);
        cout << endl;
        cout << "Distance: " << dist[target] << " m" << endl;
    }
    return dist[target];
}

int totalOfAllWalkways() {
    int total = 0;
    for (int i = 0; i < edgeCount; i++) total += edgeW[i];
    return total;
}

int primMST(bool printIt) {
    int key[V];
    int parent[V];
    bool inTree[V];
    for (int i = 0; i < V; i++) {
        key[i] = INF;
        parent[i] = -1;
        inTree[i] = false;
    }
    key[0] = 0;
    int total = 0;
    for (int round = 0; round < V; round++) {
        int u = -1;
        for (int i = 0; i < V; i++) {
            if (!inTree[i] && (u == -1 || key[i] < key[u])) u = i;
        }
        inTree[u] = true;
        total += key[u];
        if (printIt && parent[u] != -1) {
            cout << pad(buildingNames[parent[u]] + " - " + buildingNames[u], 40) << key[u] << " m" << endl;
        }
        for (AdjNode* e = adj[u]; e != NULL; e = e->next) {
            if (!inTree[e->to] && e->w < key[e->to]) {
                key[e->to] = e->w;
                parent[e->to] = u;
            }
        }
    }
    return total;
}

int findSet(int set[], int x) {
    while (set[x] != x) x = set[x];
    return x;
}

int kruskalMST(bool printIt) {
    int u[MAXE], v[MAXE], w[MAXE];
    for (int i = 0; i < edgeCount; i++) {
        u[i] = edgeFrom[i];
        v[i] = edgeTo[i];
        w[i] = edgeW[i];
    }
    for (int i = 0; i < edgeCount - 1; i++) {
        for (int j = 0; j < edgeCount - 1 - i; j++) {
            if (w[j] > w[j + 1]) {
                int t;
                t = w[j]; w[j] = w[j + 1]; w[j + 1] = t;
                t = u[j]; u[j] = u[j + 1]; u[j + 1] = t;
                t = v[j]; v[j] = v[j + 1]; v[j + 1] = t;
            }
        }
    }
    int set[V];
    for (int i = 0; i < V; i++) set[i] = i;
    int total = 0;
    int taken = 0;
    for (int i = 0; i < edgeCount && taken < V - 1; i++) {
        int a = findSet(set, u[i]);
        int b = findSet(set, v[i]);
        if (a != b) {
            set[a] = b;
            total += w[i];
            taken++;
            if (printIt) {
                cout << pad(buildingNames[u[i]] + " - " + buildingNames[v[i]], 40) << w[i] << " m" << endl;
            }
        }
    }
    return total;
}

struct HuffNode {
    char ch;
    int freq;
    HuffNode* left;
    HuffNode* right;
};

string codes[256];

HuffNode* newHuffNode(char ch, int freq, HuffNode* l, HuffNode* r) {
    HuffNode* n = new HuffNode;
    n->ch = ch;
    n->freq = freq;
    n->left = l;
    n->right = r;
    return n;
}

void makeCodes(HuffNode* node, string current) {
    if (node == NULL) return;
    if (node->left == NULL && node->right == NULL) {
        if (current == "") current = "0";
        codes[(unsigned char)node->ch] = current;
        return;
    }
    makeCodes(node->left, current + "0");
    makeCodes(node->right, current + "1");
}

void freeHuffTree(HuffNode* node) {
    if (node == NULL) return;
    freeHuffTree(node->left);
    freeHuffTree(node->right);
    delete node;
}

string huffmanDecode(HuffNode* root, string bits) {
    string result = "";
    if (root->left == NULL && root->right == NULL) {
        for (int i = 0; i < (int)bits.length(); i++) result += root->ch;
        return result;
    }
    HuffNode* cur = root;
    for (int i = 0; i < (int)bits.length(); i++) {
        if (bits[i] == '0') cur = cur->left;
        else cur = cur->right;
        if (cur->left == NULL && cur->right == NULL) {
            result += cur->ch;
            cur = root;
        }
    }
    return result;
}

// build the tree by joining the two smallest counts each time
void runHuffman(string text) {
    int freq[256];
    for (int i = 0; i < 256; i++) {
        freq[i] = 0;
        codes[i] = "";
    }
    for (int i = 0; i < (int)text.length(); i++) freq[(unsigned char)text[i]]++;

    HuffNode* pool[256];
    int count = 0;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) pool[count++] = newHuffNode((char)i, freq[i], NULL, NULL);
    }

    while (count > 1) {
        int first = 0;
        for (int i = 1; i < count; i++) {
            if (pool[i]->freq < pool[first]->freq) first = i;
        }
        HuffNode* a = pool[first];
        pool[first] = pool[count - 1];
        count--;

        int second = 0;
        for (int i = 1; i < count; i++) {
            if (pool[i]->freq < pool[second]->freq) second = i;
        }
        HuffNode* b = pool[second];
        pool[second] = pool[count - 1];
        count--;

        pool[count++] = newHuffNode(0, a->freq + b->freq, a, b);
    }
    HuffNode* root = pool[0];
    makeCodes(root, "");

    cout << pad("Character", 12) << pad("Count", 8) << "Code" << endl;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            string label = (i == ' ') ? "space" : string(1, (char)i);
            cout << pad(label, 12) << pad(to_string(freq[i]), 8) << codes[i] << endl;
        }
    }
    cout << endl;

    string bits = "";
    for (int i = 0; i < (int)text.length(); i++) bits += codes[(unsigned char)text[i]];
    string decoded = huffmanDecode(root, bits);

    int originalBits = (int)text.length() * 8;
    int compressedBits = (int)bits.length();
    cout << "Characters: " << text.length() << endl;
    cout << "Original size: " << originalBits << " bits" << endl;
    cout << "Compressed size: " << compressedBits << " bits" << endl;
    cout << "Compression ratio: " << round2((double)compressedBits / originalBits) << endl;
    cout << "Space saved: " << round2(100.0 * (originalBits - compressedBits) / originalBits) << " percent" << endl;
    if (decoded == text) cout << "Decoded text matches the original: YES" << endl;
    else cout << "Decoded text matches the original: NO" << endl;

    freeHuffTree(root);
}

StudentList records;
ActionStack undoStack;
ActionStack redoStack;
RequestQueue deskQueue;
CourseTree courses;
HNode* hierarchy = NULL;
Student baseData[MAXN];
Student workData[MAXN];

void loadSampleData() {
    Student sample[40] = {
        { 1000, "Ali Khan", 3.2 },{ 1037, "Sara Khan", 2.9 },
        { 1074, "Hamza Khan", 3.5 },{ 1111, "Ayesha Khan", 3.8 },
        { 1148, "Bilal Khan", 2.5 },{ 1185, "Fatima Khan", 3.1 },
        { 1222, "Usman Khan", 3.5 },{ 1259, "Zainab Khan", 2.8 },
        { 1296, "Omar Khan", 3.9 },{ 1333, "Hira Khan", 2.4 },
        { 1370, "Ali Ahmed", 3.0 },{ 1407, "Sara Ahmed", 3.5 },
        { 1444, "Hamza Ahmed", 2.7 },{ 1481, "Ayesha Ahmed", 3.6 },
        { 1518, "Bilal Ahmed", 3.3 },{ 1555, "Fatima Ahmed", 2.6 },
        { 1592, "Usman Ahmed", 3.8 },{ 1629, "Zainab Ahmed", 3.0 },
        { 1666, "Omar Ahmed", 2.9 },{ 1703, "Hira Ahmed", 3.4 },
        { 1740, "Ali Malik", 3.2 },{ 1777, "Sara Malik", 2.2 },
        { 1814, "Hamza Malik", 3.7 },{ 1851, "Ayesha Malik", 3.5 },
        { 1888, "Bilal Malik", 2.8 },{ 1025, "Fatima Malik", 3.1 },
        { 1062, "Usman Malik", 3.9 },{ 1099, "Zainab Malik", 2.5 },
        { 1136, "Omar Malik", 3.3 },{ 1173, "Hira Malik", 3.0 },
        { 1210, "Ali Raza", 3.6 },{ 1247, "Sara Raza", 2.7 },
        { 1284, "Hamza Raza", 3.4 },{ 1321, "Ayesha Raza", 3.8 },
        { 1358, "Bilal Raza", 2.9 },{ 1395, "Fatima Raza", 3.2 },
        { 1432, "Usman Raza", 3.5 },{ 1469, "Zainab Raza", 2.3 },
        { 1506, "Omar Raza", 3.1 },{ 1543, "Hira Raza", 3.7 }
    };
    for (int i = 0; i < 40; i++) records.insert(sample[i]);

    Course list[8] = {
        { "CS201", "Data Structures" },{ "CS101", "Programming Fundamentals" },
        { "CS301", "Operating Systems" },{ "EE101", "Circuit Analysis" },
        { "MG201", "Entrepreneurship" },{ "CS150", "Discrete Mathematics" },
        { "SE301", "Software Design" },{ "EE201", "Digital Logic Design" }
    };
    for (int i = 0; i < 8; i++) courses.insert(list[i]);

    hierarchy = buildHierarchy();
    buildMap();
}

void addStudentMenu() {
    Student s;
    cout << "ID: ";
    s.id = readInt();
    cout << "Name: ";
    s.name = readLine();
    cout << "CGPA: ";
    s.cgpa = readDouble();
    if (records.insert(s)) {
        Action a;
        a.type = 1;
        a.newRec = s;
        undoStack.push(a);
        redoStack.clear();
        cout << "Student added." << endl;
    }
    else {
        cout << "This ID already exists." << endl;
    }
}

void deleteStudentMenu() {
    cout << "ID to delete: ";
    int id = readInt();
    Student removed;
    if (records.remove(id, removed)) {
        Action a;
        a.type = 2;
        a.oldRec = removed;
        undoStack.push(a);
        redoStack.clear();
        cout << "Student deleted." << endl;
    }
    else {
        cout << "ID not found." << endl;
    }
}

void updateStudentMenu() {
    cout << "ID to update: ";
    int id = readInt();
    Node* n = records.search(id);
    if (n == NULL) {
        cout << "ID not found." << endl;
        return;
    }
    Action a;
    a.type = 3;
    a.oldRec = n->data;
    Student s = n->data;
    cout << "New name: ";
    s.name = readLine();
    cout << "New CGPA: ";
    s.cgpa = readDouble();
    a.newRec = s;
    records.update(id, s);
    undoStack.push(a);
    redoStack.clear();
    cout << "Student updated." << endl;
}

void sortRecordsMenu() {
    cout << "Sort by: 1 Name, 2 ID, 3 CGPA : ";
    int key = readInt();
    cout << "Algorithm: 1 Bubble, 2 Insertion, 3 Selection, 4 Shell, 5 Merge, 6 Quick, 7 Heap : ";
    int which = readInt();
    if (key < 1 || key > 3 || which < 1 || which > 7) {
        cout << "Invalid choice." << endl;
        return;
    }
    sortKey = key;
    int n = records.toArray(workData);
    runSort(which, workData, n);
    records.fromArray(workData, n);
    records.display();
    cout << endl;
    cout << sortNames[which - 1] << " sort: " << comparisons << " comparisons, " << swapCount << " swaps" << endl;
}

void menuRecords() {
    int choice = -1;
    while (choice != 0) {
        cout << endl;
        cout << "Student Records" << endl;
        cout << "1. Insert student" << endl;
        cout << "2. Delete student" << endl;
        cout << "3. Search by ID" << endl;
        cout << "4. Display all" << endl;
        cout << "5. Update student" << endl;
        cout << "6. Sort records" << endl;
        cout << "0. Back" << endl;
        cout << "Enter choice: ";
        choice = readInt();
        if (choice == 1) addStudentMenu();
        else if (choice == 2) deleteStudentMenu();
        else if (choice == 3) {
            cout << "ID: ";
            int id = readInt();
            Node* n = records.search(id);
            if (n == NULL) cout << "Not found." << endl;
            else {
                printHeader();
                printStudent(n->data);
            }
        }
        else if (choice == 4) records.display();
        else if (choice == 5) updateStudentMenu();
        else if (choice == 6) sortRecordsMenu();
    }
}

void undoAction() {
    Action a;
    if (!undoStack.pop(a)) {
        cout << "Nothing to undo." << endl;
        return;
    }
    Student temp;
    if (a.type == 1) records.remove(a.newRec.id, temp);
    else if (a.type == 2) records.insert(a.oldRec);
    else records.update(a.oldRec.id, a.oldRec);
    redoStack.push(a);
    cout << "Undo done." << endl;
}

void redoAction() {
    Action a;
    if (!redoStack.pop(a)) {
        cout << "Nothing to redo." << endl;
        return;
    }
    Student temp;
    if (a.type == 1) records.insert(a.newRec);
    else if (a.type == 2) records.remove(a.oldRec.id, temp);
    else records.update(a.newRec.id, a.newRec);
    undoStack.push(a);
    cout << "Redo done." << endl;
}

void menuUndoDesk() {
    int choice = -1;
    while (choice != 0) {
        cout << endl;
        cout << "Undo/Redo and Service Desk" << endl;
        cout << "1. Undo" << endl;
        cout << "2. Redo" << endl;
        cout << "3. Submit request" << endl;
        cout << "4. Serve next request" << endl;
        cout << "5. View next request" << endl;
        cout << "6. Number of requests waiting" << endl;
        cout << "0. Back" << endl;
        cout << "Enter choice: ";
        choice = readInt();
        if (choice == 1) undoAction();
        else if (choice == 2) redoAction();
        else if (choice == 3) {
            Request r;
            cout << "Student ID: ";
            r.studentId = readInt();
            cout << "Request: ";
            r.text = readLine();
            if (deskQueue.enqueue(r)) cout << "Request submitted." << endl;
            else cout << "Queue is full." << endl;
        }
        else if (choice == 4) {
            Request r;
            if (deskQueue.dequeue(r)) cout << "Serving student " << r.studentId << ": " << r.text << endl;
            else cout << "No requests waiting." << endl;
        }
        else if (choice == 5) {
            Request r;
            if (deskQueue.peek(r)) cout << "Next: student " << r.studentId << ": " << r.text << endl;
            else cout << "No requests waiting." << endl;
        }
        else if (choice == 6) cout << deskQueue.size() << " request(s) waiting." << endl;
    }
}

int sortedByIdCopy() {
    int n = records.toArray(workData);
    sortKey = 2;
    insertionSort(workData, n);
    return n;
}

void findStudentAllWays() {
    cout << "ID to find: ";
    int id = readInt();
    int n = sortedByIdCopy();
    long long steps;

    cout << endl;
    cout << pad("Method", 28) << pad("Result", 12) << "Steps" << endl;

    int pos = linearSearch(workData, n, id, steps);
    cout << pad("Linear search", 28) << pad(pos == -1 ? "not found" : "found", 12) << steps << endl;

    pos = binarySearchLoop(workData, n, id, steps);
    cout << pad("Binary search (loop)", 28) << pad(pos == -1 ? "not found" : "found", 12) << steps << endl;

    steps = 0;
    pos = binarySearchRec(workData, 0, n - 1, id, steps);
    cout << pad("Binary search (recursive)", 28) << pad(pos == -1 ? "not found" : "found", 12) << steps << endl;

    ChainTable table(101);
    for (int i = 0; i < n; i++) table.insert(workData[i].id);
    bool found = table.search(id);
    cout << pad("Hash table (chaining)", 28) << pad(found ? "found" : "not found", 12) << table.searchProbes << endl;

    cout << endl << "Binary search works only on data sorted by ID." << endl;
}

void printHashRow(string name, long long collisions, long long insertProbes, long long searchProbes, long long notStored) {
    cout << pad(name, 18) << pad(to_string(collisions), 12) << pad(to_string(insertProbes), 15)
        << pad(to_string(searchProbes), 15) << notStored << endl;
}

void compareHashing() {
    int n = records.toArray(workData);
    int sizes[2] = { 41, 59 };
    for (int s = 0; s < 2; s++) {
        int size = sizes[s];
        ChainTable chain(size);
        OpenTable linear(size, false);
        OpenTable dbl(size, true);
        for (int i = 0; i < n; i++) {
            chain.insert(workData[i].id);
            linear.insert(workData[i].id);
            dbl.insert(workData[i].id);
        }
        for (int i = 0; i < n; i++) {
            chain.search(workData[i].id);
            linear.search(workData[i].id);
            dbl.search(workData[i].id);
        }
        cout << endl;
        cout << "Table size " << size << ", " << n << " IDs, load factor " << round2((double)n / size) << endl;
        cout << pad("Technique", 18) << pad("Collisions", 12) << pad("Insert probes", 15)
            << pad("Search probes", 15) << "Not stored" << endl;
        printHashRow("Chaining", chain.collisions, chain.insertProbes, chain.searchProbes, 0);
        printHashRow("Linear probing", linear.collisions, linear.insertProbes, linear.searchProbes, linear.failed);
        printHashRow("Double hashing", dbl.collisions, dbl.insertProbes, dbl.searchProbes, dbl.failed);
    }
}

void menuLookup() {
    int choice = -1;
    while (choice != 0) {
        cout << endl;
        cout << "Fast Lookup" << endl;
        cout << "1. Find a student (all search methods)" << endl;
        cout << "2. Compare hashing techniques" << endl;
        cout << "0. Back" << endl;
        cout << "Enter choice: ";
        choice = readInt();
        if (choice == 1) findStudentAllWays();
        else if (choice == 2) compareHashing();
    }
}

void menuCourses() {
    int choice = -1;
    while (choice != 0) {
        cout << endl;
        cout << "Course Catalog" << endl;
        cout << "1. Insert course" << endl;
        cout << "2. Search course" << endl;
        cout << "3. Delete course" << endl;
        cout << "4. Inorder traversal" << endl;
        cout << "5. Preorder traversal" << endl;
        cout << "6. Postorder traversal" << endl;
        cout << "7. Level order traversal" << endl;
        cout << "8. Department hierarchy" << endl;
        cout << "0. Back" << endl;
        cout << "Enter choice: ";
        choice = readInt();
        if (choice == 1) {
            Course c;
            cout << "Course code: ";
            c.code = readLine();
            cout << "Course name: ";
            c.name = readLine();
            courses.insert(c);
            cout << "Done." << endl;
        }
        else if (choice == 2) {
            cout << "Course code: ";
            string code = readLine();
            TreeNode* n = courses.search(code);
            if (n == NULL) cout << "Not found." << endl;
            else cout << n->data.code << " " << n->data.name << endl;
        }
        else if (choice == 3) {
            cout << "Course code: ";
            string code = readLine();
            if (courses.remove(code)) cout << "Deleted." << endl;
            else cout << "Not found." << endl;
        }
        else if (choice == 4) courses.showInorder();
        else if (choice == 5) courses.showPreorder();
        else if (choice == 6) courses.showPostorder();
        else if (choice == 7) courses.showLevelOrder();
        else if (choice == 8) printHierarchy(hierarchy, 0);
    }
}

int readBuilding(string label) {
    int b = -1;
    while (b < 0 || b >= V) {
        cout << label << " (0-" << V - 1 << "): ";
        b = readInt();
    }
    return b;
}

void menuMap() {
    int choice = -1;
    while (choice != 0) {
        cout << endl;
        cout << "Campus Map (" << V << " buildings, " << edgeCount << " walkways)" << endl;
        cout << "1. List buildings" << endl;
        cout << "2. Fewest walkways (BFS)" << endl;
        cout << "3. Which buildings can be reached (DFS)" << endl;
        cout << "4. Shortest route by distance (Dijkstra)" << endl;
        cout << "5. Cheapest walkway network (Prim and Kruskal)" << endl;
        cout << "6. Compare BFS and Dijkstra for one pair" << endl;
        cout << "0. Back" << endl;
        cout << "Enter choice: ";
        choice = readInt();
        if (choice == 1) showBuildings();
        else if (choice == 2) {
            showBuildings();
            int a = readBuilding("From");
            int b = readBuilding("To");
            bfs(a, b, true);
        }
        else if (choice == 3) {
            showBuildings();
            int a = readBuilding("From");
            bool visited[V];
            for (int i = 0; i < V; i++) visited[i] = false;
            dfs(a, visited);
            int reached = 0;
            for (int i = 0; i < V; i++) {
                if (visited[i]) {
                    cout << buildingNames[i] << endl;
                    reached++;
                }
            }
            cout << reached << " of " << V << " buildings can be reached." << endl;
        }
        else if (choice == 4) {
            showBuildings();
            int a = readBuilding("From");
            int b = readBuilding("To");
            dijkstra(a, b, true);
        }
        else if (choice == 5) {
            cout << "Prim's algorithm" << endl;
            int p = primMST(true);
            cout << "Total length: " << p << " m" << endl;
            cout << endl << "Kruskal's algorithm" << endl;
            int k = kruskalMST(true);
            cout << "Total length: " << k << " m" << endl;
            cout << endl << "Total of all 28 walkways: " << totalOfAllWalkways() << " m" << endl;
        }
        else if (choice == 6) {
            showBuildings();
            int a = readBuilding("From");
            int b = readBuilding("To");
            cout << "Fewest walkways (BFS):" << endl;
            bfs(a, b, true);
            cout << endl << "Shortest distance (Dijkstra):" << endl;
            dijkstra(a, b, true);
        }
    }
}

string noticeText() {
    return string("Notice to all students: The mid term examinations for the spring semester will begin on Monday morning. ") +
        "Students must bring their university identity cards to every paper and should reach the examination hall at least " +
        "fifteen minutes before the start time. Mobile phones, smart watches and any written material are not allowed inside " +
        "the hall. The library will remain open until ten at night during the examination week and the cafeteria will serve " +
        "extended hours. Students who have any clash between two papers should contact the examination office before Friday " +
        "with a written application. The final date sheet is displayed on the notice board outside the administration block " +
        "and on the student portal. Hostel residents are requested to inform the warden about their leaving dates. " +
        "We wish everyone success in the coming examinations.";
}

void menuCompression() {
    string text = noticeText();
    cout << endl;
    cout << "Notice Compression" << endl;
    cout << "Notice (" << text.length() << " characters):" << endl;
    cout << text << endl << endl;
    runHuffman(text);
}

void makeCase(int n, int type) {
    for (int i = 0; i < n; i++) {
        baseData[i].name = "";
        baseData[i].cgpa = 0;
        if (type == 1) baseData[i].id = (i * 7919) % 10007;
        else if (type == 2) baseData[i].id = i;
        else if (type == 3) baseData[i].id = n - i;
        else baseData[i].id = (i * 7919) % 10007 % 10;
    }
}

void evaluateSorting() {
    string caseNames[4] = { "Random", "Sorted", "Reverse", "Many duplicates" };
    int sizes[3] = { 50, 500, 5000 };
    sortKey = 2;
    cout << "Sorting by ID. The largest sizes take a few seconds." << endl;
    for (int s = 0; s < 3; s++) {
        for (int c = 1; c <= 4; c++) {
            makeCase(sizes[s], c);
            cout << endl;
            cout << "Size " << sizes[s] << ", " << caseNames[c - 1] << endl;
            cout << pad("Algorithm", 12) << pad("Comparisons", 14) << "Swaps" << endl;
            for (int which = 1; which <= 7; which++) {
                for (int i = 0; i < sizes[s]; i++) workData[i] = baseData[i];
                runSort(which, workData, sizes[s]);
                cout << pad(sortNames[which - 1], 12) << pad(to_string(comparisons), 14) << swapCount << endl;
            }
        }
    }
}

void menuEvaluation() {
    int choice = -1;
    while (choice != 0) {
        cout << endl;
        cout << "Evaluation tables" << endl;
        cout << "1. Sorting comparisons and swaps" << endl;
        cout << "2. Searching comparisons (linear and binary)" << endl;
        cout << "3. Hashing collisions and probes" << endl;
        cout << "0. Back" << endl;
        cout << "Enter choice: ";
        choice = readInt();
        if (choice == 1) evaluateSorting();
        else if (choice == 2) findStudentAllWays();
        else if (choice == 3) compareHashing();
    }
}

int main() {
    loadSampleData();
    int choice = -1;
    while (choice != 0) {
        cout << endl;
        cout << "Smart Campus Assistant" << endl;
        cout << "1. Student records" << endl;
        cout << "2. Undo/redo and service desk" << endl;
        cout << "3. Fast lookup" << endl;
        cout << "4. Course catalog" << endl;
        cout << "5. Campus map" << endl;
        cout << "6. Notice compression" << endl;
        cout << "7. Evaluation tables" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        choice = readInt();
        if (choice == 1) menuRecords();
        else if (choice == 2) menuUndoDesk();
        else if (choice == 3) menuLookup();
        else if (choice == 4) menuCourses();
        else if (choice == 5) menuMap();
        else if (choice == 6) menuCompression();
        else if (choice == 7) menuEvaluation();
        else if (choice != 0) cout << "Invalid choice." << endl;
    }
    return 0;
}