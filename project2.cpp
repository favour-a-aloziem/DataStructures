#include <iostream>
#include <string>
using namespace std;

class timeValueNode {
public:
    int value;
    int timeFrame;
    timeValueNode* _next;

    timeValueNode(int val, int tFrame) : value(val), timeFrame(tFrame), _next(nullptr) {}

    ~timeValueNode() {}

    void display() {
        timeValueNode* temp = this;
        while (temp != nullptr) {
            cout << "(" << temp->value << ", " << temp->timeFrame << ")";
            if (temp->_next != nullptr) cout << " -> ";
            temp = temp->_next;
        }
    }

    friend ostream& operator<<(ostream& os, const timeValueNode& node) {
        os << "(" << node.value << ", " << node.timeFrame << ")";
        return os;
    }

    int size() {
        int count = 0;
        timeValueNode* temp = this;
        while (temp != nullptr) {
            count++;
            temp = temp->_next;
        }
        return count;
    }

    void remove(int tFrame, timeValueNode*& head) {
        timeValueNode* temp = head;
        timeValueNode* prev = nullptr;

        while (temp != nullptr && temp->timeFrame != tFrame) {
            prev = temp;
            temp = temp->_next;
        }

        if (temp == nullptr) return; // Not found

        if (prev == nullptr) {
            head = temp->_next;
        } else {
            prev->_next = temp->_next;
        }
        delete temp;
    }

    int find(int tFrame) {
        int final = 0;
        timeValueNode* temp = this;
        while (temp != nullptr && temp->timeFrame <= tFrame) {
            final = temp->value;
            temp = temp->_next;
        }
        return final;
    }

    void addAtEnd(int val, int tFrame, timeValueNode*& head) {
        timeValueNode* newNode = new timeValueNode(val, tFrame);
        timeValueNode* temp = head;
        timeValueNode* prev = nullptr;

        while (temp != nullptr && temp->timeFrame < tFrame) {
            prev = temp;
            temp = temp->_next;
        }

        if (temp != nullptr && temp->timeFrame == tFrame) {
            temp->value = val;
            delete newNode;
            return;
        }

        newNode->_next = temp;
        if (prev == nullptr) {
            head = newNode;
        } else {
            prev->_next = newNode;
        }
    }
};

class sparseRow {
public:
    int rowIndex;
    int colIndex;
    timeValueNode* head;

    sparseRow() : rowIndex(-1), colIndex(-1), head(nullptr) {}

    sparseRow(int rIndex, int cIndex) : rowIndex(rIndex), colIndex(cIndex), head(nullptr) {}

    ~sparseRow() {
        timeValueNode* temp = head;
        while (temp != nullptr) {
            timeValueNode* nextNode = temp->_next;
            delete temp;
            temp = nextNode;
        }
        head = nullptr;
    }

    // Delete copy constructor and assignment operator to prevent shallow copies
    sparseRow(const sparseRow&) = delete;
    sparseRow& operator=(const sparseRow&) = delete;

    // Move constructor
    sparseRow(sparseRow&& other) noexcept
        : rowIndex(other.rowIndex), colIndex(other.colIndex), head(other.head) {
        other.head = nullptr;
        other.rowIndex = -1;
        other.colIndex = -1;
    }

    // Move assignment operator
    sparseRow& operator=(sparseRow&& other) noexcept {
        if (this != &other) {
            // Free existing resources
            timeValueNode* temp = head;
            while (temp != nullptr) {
                timeValueNode* nextNode = temp->_next;
                delete temp;
                temp = nextNode;
            }
            // Move resources
            rowIndex = other.rowIndex;
            colIndex = other.colIndex;
            head = other.head;
            other.head = nullptr;
            other.rowIndex = -1;
            other.colIndex = -1;
        }
        return *this;
    }

    void display() {
        cout << "Row: " << rowIndex << ", Col: " << colIndex << " -> ";
        timeValueNode* temp = head;
        while (temp != nullptr) {
            cout << *temp;
            if (temp->_next != nullptr) cout << " ";
            temp = temp->_next;
        }
        cout << endl;
    }

    friend ostream& operator<<(ostream& os, const sparseRow& row) {
        os << "Row: " << row.rowIndex << ", Col: " << row.colIndex << " -> ";
        timeValueNode* temp = row.head;
        while (temp != nullptr) {
            os << *temp;
            if (temp->_next != nullptr) os << " ";
            temp = temp->_next;
        }
        return os;
    }

    int size() {
        int count = 0;
        timeValueNode* temp = head;
        while (temp != nullptr) {
            count++;
            temp = temp->_next;
        }
        return count;
    }
};

class TemporalSparseMatrix {
public:
    int rows;
    int cols;
    int MAX_NONZERO;
    int currNZ;
    sparseRow* entries;
    int highestTimeSeen;

    TemporalSparseMatrix(int numRows, int numCols, int maxNZ)
        : rows(numRows), cols(numCols), MAX_NONZERO(maxNZ), currNZ(0), highestTimeSeen(-1) {
        entries = new sparseRow[MAX_NONZERO];
    }

    ~TemporalSparseMatrix() {
        for (int i = 0; i < currNZ; i++) {
            entries[i].~sparseRow();
        }
        delete[] entries;
    }

    void insert(int rIndex, int cIndex, int val, int tFrame) {
        if (rIndex < 0 || rIndex >= rows || cIndex < 0 || cIndex >= cols || tFrame < 0) {
            cout << "Invalid insert parameters" << endl;
            return;
        }

        for (int i = 0; i < currNZ; i++) {
            if (entries[i].rowIndex == rIndex && entries[i].colIndex == cIndex) {
                if (entries[i].head == nullptr) {
                    entries[i].head = new timeValueNode(val, tFrame);
                } else {
                    entries[i].head->addAtEnd(val, tFrame, entries[i].head);
                }
                highestTimeSeen = max(highestTimeSeen, tFrame);
                return;
            }
        }

        if (currNZ < MAX_NONZERO) {
            entries[currNZ] = sparseRow(rIndex, cIndex);
            entries[currNZ].head = new timeValueNode(val, tFrame);
            currNZ++;
            highestTimeSeen = max(highestTimeSeen, tFrame);
        }
    }

    void remove(int rIndex, int cIndex, int tFrame) {
        for (int i = 0; i < currNZ; i++) {
            if (entries[i].rowIndex == rIndex && entries[i].colIndex == cIndex) {
                if (entries[i].head == nullptr) return;

                entries[i].head->remove(tFrame, entries[i].head);

                if (entries[i].head == nullptr) {
                    entries[i].~sparseRow(); // Explicitly destroy the sparseRow
                    for (int j = i; j < currNZ - 1; j++) {
                        // Move instead of copy to avoid double-free
                        entries[j] = std::move(entries[j + 1]);
                    }
                    currNZ--;
                }

                if (tFrame == highestTimeSeen) {
                    highestTimeSeen = -1;
                    for (int j = 0; j < currNZ; j++) {
                        timeValueNode* temp = entries[j].head;
                        while (temp != nullptr) {
                            highestTimeSeen = max(highestTimeSeen, temp->timeFrame);
                            temp = temp->_next;
                        }
                    }
                }
                return;
            }
        }
    }

    int find(int rIndex, int cIndex, int tFrame) {
        for (int i = 0; i < currNZ; i++) {
            if (entries[i].rowIndex == rIndex && entries[i].colIndex == cIndex) {
                return entries[i].head ? entries[i].head->find(tFrame) : 0;
            }
        }
        return 0;
    }

    void display() {
        cout << "Temporal Sparse Matrix:" << endl;
        if (currNZ == 0) return;
        for (int i = 0; i < currNZ; i++) {
            cout << entries[i] << endl;
        }
    }

    int size() {
        return currNZ;
    }

    friend ostream& operator<<(ostream& os, const TemporalSparseMatrix& matrix) {
        if (matrix.currNZ == 0) {
            os << "Temporal Sparse Matrix:" << endl;
            return os;
        }
        for (int i = 0; i < matrix.currNZ; i++) {
            os << matrix.entries[i] << endl;
        }
        return os;
    }
};

int main() {
    int numRows, numCols, maxNZ;
    cin >> numRows >> numCols >> maxNZ;

    if (numRows <= 0 || numCols <= 0 || maxNZ < 0) {
        cout << "Invalid matrix dimensions or capacity" << endl;
        return 1;
    }

    TemporalSparseMatrix tsm(numRows, numCols, maxNZ);
    int numCommands;
    char command;
    cin >> numCommands;

    if (numCommands < 0) {
        cout << "Invalid number of commands" << endl;
        return 1;
    }

    for (int i = 0; i < numCommands; i++) {
        cin >> command;
        switch (command) {
        case 'I': {
            int rIndex, cIndex, val, tFrame;
            cin >> rIndex >> cIndex >> val >> tFrame;
            tsm.insert(rIndex, cIndex, val, tFrame);
            cout << "Inserted value " << val << " at (" << rIndex << ", " << cIndex << ") for timeframe " << tFrame
                 << endl;
            break;
        }
        case 'R': {
            int rIndex, cIndex, tFrame;
            cin >> rIndex >> cIndex >> tFrame;
            tsm.remove(rIndex, cIndex, tFrame);
            cout << "Removed value at (" << rIndex << ", " << cIndex << ") for timeframe " << tFrame << endl;
            break;
        }
        case 'F': {
            int rIndex, cIndex, tFrame;
            cin >> rIndex >> cIndex >> tFrame;
            int foundValue = tsm.find(rIndex, cIndex, tFrame);
            cout << "Found value at (" << rIndex << ", " << cIndex << ") for timeframe " << tFrame << ": "
                 << foundValue << endl;
            break;
        }
        case 'D': {
            tsm.display();
            break;
        }
        case 'S': {
            int currentSize = tsm.size();
            cout << "Current number of non-zero entries: " << currentSize << endl;
            break;
        }
        default:
            cout << "Unknown command: " << command << endl;
            break;
        }
    }

    return 0;
}