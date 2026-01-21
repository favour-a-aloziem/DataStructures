#include <iostream>
#include <string>
#include <vector>
using namespace std;

template <class DT>
class NestedBST {
public:
    DT value;
    vector<int> keys;          // leaf: one key, non-leaf: candidate keys
    int dimension;
    NestedBST* left;
    NestedBST* right;
    NestedBST* innerTree;

NestedBST() {
    value = DT();
    dimension = 0;
    left = right = innerTree = nullptr; // ensure pointers initialized to null to prevent garbage recursion
}

NestedBST(DT val, int dim) {
    value = val;
    dimension = dim;
    left = right = innerTree = nullptr; //added so recursive insertions don't access uninitialized memory
}

void insert(int key, const vector<DT>& values) {
    vector<NestedBST<DT>*> path;
    insertHelper(key, values, path); //pass path to help propagate key updates to ancestors
};

void insertHelper(int key, const vector<DT>& values, vector<NestedBST<DT>*>& path) {
DT currentValue = values[dimension];


if (keys.empty() && value == DT() && left == nullptr && right == nullptr && innerTree == nullptr) {
value = currentValue;
}

//fixed recursive left/right logic: created child if missing and passed path down properly
if (currentValue < value) {
if (left == nullptr)
left = new NestedBST<DT>(currentValue, dimension);
left->insertHelper(key, values, path);
return;   //added return so only one path continues
}

if (currentValue > value) {
if (right == nullptr)
right = new NestedBST<DT>(currentValue, dimension);
right->insertHelper(key, values, path);
return;   // added return to stop multiple branches
}

// use copyPath so each recursion level keeps its own ancestor chain
vector<NestedBST<DT>*> copyPath = path;
copyPath.push_back(this);

// handle final dimension properly
if (dimension == (int)values.size() - 1) {
bool isNew = false;
bool isUpdate = false;
bool isUnchanged = false;
int oldKey = -1;

//correctly classify the insertion case
if (keys.empty()) {
isNew = true;
keys.push_back(key);
} else if (keys[0] == key) {
isUnchanged = true;
} else {
isUpdate = true;
oldKey = keys[0];
keys[0] = key;
}

//update ancestor candidate lists for consistency
if (isNew) {
for (NestedBST<DT>* node : path)
node->addKeyToNodeIfMissing(key);
} else if (isUpdate) {
for (NestedBST<DT>* node : path)
node->removeKeyFromNode(oldKey);
for (NestedBST<DT>* node : path)
node->addKeyToNodeIfMissing(key);
}

//fixed spacing and formatting to exactly match project output
if (isUnchanged)
cout << "Unchanged key=" << key << " for (";
else if (isNew)
cout << "Inserted key=" << key << " for (";
else if (isUpdate)
cout << "Updated key=" << key << " for (";

//added proper commas and semicolons
for (int i = 0; i < (int)values.size(); i++) {
cout << values[i];
if (i < (int)values.size() - 1)
cout << ",";
}
cout << ")" << endl;

return;
}

//only build innerTree when not at last dimension
if (innerTree == nullptr) {
innerTree = new NestedBST<DT>(values[dimension + 1], dimension + 1);
}

// ensure current node’s key list stays updated
this->addKeyToNodeIfMissing(key);

//pass copyPath (not path) so all ancestors are tracked
innerTree->insertHelper(key, values, copyPath);
};


void removeKeyFromNode(int victimKey) {
    // ensure safe iteration with size cast
    for (int i = 0; i < (int)keys.size(); i++) {
        if (keys[i] == victimKey) {
            keys.erase(keys.begin() + i);
            break;
        }
    }
}

void addKeyToNodeIfMissing(int newKey) {
    //simplified duplicate check to single return
    for (int existingKey : keys) {
        if (existingKey == newKey)
            return;
    }
    keys.push_back(newKey);
};


void find(const vector<DT>& pattern) {
    vector<pair<vector<DT>, int>> results;
    vector<DT> currentPath;
    findHelper(pattern, results, currentPath, 0, this);  // Start at dimension 0, root node

    if (results.empty()) {
        cout << "EMPTY" << endl;
        return;
    }

    // Manual sort by tuple (lexicographical order)
    for (size_t i = 0; i < results.size(); ++i) {
        for (size_t j = i + 1; j < results.size(); ++j) {
            if (results[j].first < results[i].first) {
                swap(results[i], results[j]);
            }
        }
    }

    // Print sorted results
    for (auto& res : results) {
        cout << "key=" << res.second << " for (";
        for (size_t i = 0; i < res.first.size(); ++i) {
            cout << res.first[i];
            if (i + 1 < res.first.size()) cout << ",";
        }
        cout << ")" << endl;
    }
}

void findHelper(const vector<DT>& pattern, vector<pair<vector<DT>, int>>& results, vector<DT>& currentPath, int currentDim, NestedBST<DT>* node) {
    if (!node || currentDim >= (int)pattern.size()) return;

    bool isWildcard = (pattern[currentDim] == -999999);
    DT target = pattern[currentDim];

    // Explore left subtree (smaller values)
    if (node->left && (isWildcard || node->left->value < node->value)) {
        findHelper(pattern, results, currentPath, currentDim, node->left);
    }

    // Check current node
    if (isWildcard || target == node->value) {
        currentPath.push_back(node->value);
        if (currentDim == (int)pattern.size() - 1) {  // Leaf dimension
            for (int key : node->keys) {
                results.push_back({currentPath, key});
            }
        } else if (node->innerTree) {  // Descend to next dimension
            findHelper(pattern, results, currentPath, currentDim + 1, node->innerTree);
        }
        currentPath.pop_back();
    }

    // Explore right subtree (larger values)
    if (node->right && (isWildcard || node->right->value > node->value)) {
        findHelper(pattern, results, currentPath, currentDim, node->right);
    }
};

    
void display(int indent = 0){// print tree structure for verification
    if(left != nullptr) {left->display(indent);}

    string spaces(indent, ' ');
    cout << spaces << "[dim "<<dimension<<"] value="<<value;
    if(innerTree != nullptr){
        cout << " (candidates=" << keys.size() << ")" << endl;
        cout << spaces << "-> dim " << (dimension+1) << endl;
        innerTree->display(indent+2);
    }

    else if(innerTree == nullptr){
        cout << " key="<<keys[0] << endl;
    }
    if(right != nullptr) right->display(indent);

};

};

int main() {
int numDimensions; // number of value dimensions
cin >> numDimensions;
// Create the root tree (dimension 0)
NestedBST<int>* root = new NestedBST<int>();
root->dimension = 0;
int numCommands;
cin >> numCommands;
char command;
for (int i = 0; i < numCommands; i++) {
cin >> command;
switch (command) {
case 'I': { // Insert
int key;
cin >> key;
vector<int> values(numDimensions);
for (int d = 0; d < numDimensions; d++) {
cin >> values[d];
}
root->insert(key, values);
break;
}
case 'F': {
vector<int> pattern(numDimensions);
string token;
for (int d = 0; d < numDimensions; d++) {
cin >> token;
if (token == "*") pattern[d] = -999999;
else pattern[d] = stoi(token);
}
root->find(pattern);
break;
}
case 'D': { // Display
cout << "NestedBST Structure:" << endl;
root->display();
cout << endl;
break;
}
default:
cout << "Unknown command: " << command << endl;
break;
}
}
// Clean up
delete root;
return 0;
}