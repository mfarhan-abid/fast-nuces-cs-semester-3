#include <iostream>
#include <string>
using namespace std;

struct Node {
    int key;
    string desc;
    int height;
    Node* left;
    Node* right;
    Node(int k, string d = "") : key(k), desc(d), height(1), left(nullptr), right(nullptr) {}
};

bool showTrace = false;

int getHeight(Node* n) {
    if (n == nullptr) return 0;
    return n->height;
}

void updateHeight(Node* n) {
    n->height = 1 + max(getHeight(n->left), getHeight(n->right));
}

int getBalance(Node* n) {
    if (n == nullptr) return 0;
    return getHeight(n->left) - getHeight(n->right);
}

Node* rightRotate(Node* oldParent) {
    Node* newParent = oldParent->left;
    Node* orphan = newParent->right;
    newParent->right = oldParent;
    oldParent->left = orphan;
    updateHeight(oldParent);
    updateHeight(newParent);
    return newParent;
}

Node* leftRotate(Node* oldParent) {
    Node* newParent = oldParent->right;
    Node* orphan = newParent->left;
    newParent->left = oldParent;
    oldParent->right = orphan;
    updateHeight(oldParent);
    updateHeight(newParent);
    return newParent;
}

Node* rebalance(Node* r) {
    updateHeight(r);
    int balance = getBalance(r);

    if (balance > 1) {
        if (getBalance(r->left) < 0) {
            if (showTrace) cout << "[LR case at " << r->key << ": left rotation on " << r->left->key << ", then right rotation]" << endl;
            r->left = leftRotate(r->left);
        } else {
            if (showTrace) cout << "[LL case at " << r->key << ": right rotation]" << endl;
        }
        return rightRotate(r);
    }

    if (balance < -1) {
        if (getBalance(r->right) > 0) {
            if (showTrace) cout << "[RL case at " << r->key << ": right rotation on " << r->right->key << ", then left rotation]" << endl;
            r->right = rightRotate(r->right);
        } else {
            if (showTrace) cout << "[RR case at " << r->key << ": left rotation]" << endl;
        }
        return leftRotate(r);
    }

    return r;
}

Node* insert(Node* r, int k, string d = "") {
    if (r == nullptr) return new Node(k, d);
    if (k < r->key) {
        r->left = insert(r->left, k, d);
    } else if (k > r->key) {
        r->right = insert(r->right, k, d);
    } else {
        cout << "Duplicate: " << k << endl;
        return r;
    }
    return rebalance(r);
}

Node* findMin(Node* r) {
    if (r == nullptr || r->left == nullptr) return r;
    return findMin(r->left);
}

Node* search(Node* r, int k) {
    if (r == nullptr || r->key == k) return r;
    if (k < r->key) return search(r->left, k);
    return search(r->right, k);
}

Node* deleteNode(Node* r, int k) {
    if (r == nullptr) {
        cout << k << " not found" << endl;
        return nullptr;
    }
    if (k < r->key) {
        r->left = deleteNode(r->left, k);
    } else if (k > r->key) {
        r->right = deleteNode(r->right, k);
    } else {
        if (r->left == nullptr) {
            Node* child = r->right;
            delete r;
            return child;
        }
        if (r->right == nullptr) {
            Node* child = r->left;
            delete r;
            return child;
        }
        Node* s = findMin(r->right);
        r->key = s->key;
        r->desc = s->desc;
        r->right = deleteNode(r->right, s->key);
    }
    return rebalance(r);
}

void inorder(Node* r) {
    if (r == nullptr) return;
    inorder(r->left);
    cout << r->key << " ";
    inorder(r->right);
}

void preorder(Node* r) {
    if (r == nullptr) return;
    cout << r->key << "(" << getBalance(r) << ") ";
    preorder(r->left);
    preorder(r->right);
}

void deleteTree(Node* r) {
    if (r == nullptr) return;
    deleteTree(r->left);
    deleteTree(r->right);
    delete r;
}

void printLevel(Node* r, int k) {
    if (r == nullptr) return;
    if (k == 0) {
        cout << r->key << "(" << getBalance(r) << ") ";
        return;
    }
    printLevel(r->left, k - 1);
    printLevel(r->right, k - 1);
}

void printLevelOrderBF(Node* root) {
    int h = getHeight(root);
    for (int level = 0; level < h; level++) {
        if (level > 0) cout << "| ";
        printLevel(root, level);
    }
    cout << endl;
}

bool isAVL(Node* r, long long lo, long long hi) {
    if (r == nullptr) return true;
    if (r->key <= lo || r->key >= hi) return false;
    if (r->height != 1 + max(getHeight(r->left), getHeight(r->right))) return false;
    int b = getBalance(r);
    if (b < -1 || b > 1) return false;
    return isAVL(r->left, lo, r->key) && isAVL(r->right, r->key, hi);
}

void printRange(Node* r, int L, int R) {
    if (r == nullptr) return;
    if (L < r->key) printRange(r->left, L, R);
    if (L <= r->key && r->key <= R) cout << r->key << " ";
    if (r->key < R) printRange(r->right, L, R);
}

int countRange(Node* r, int L, int R) {
    if (r == nullptr) return 0;
    if (r->key < L) return countRange(r->right, L, R);
    if (r->key > R) return countRange(r->left, L, R);
    return 1 + countRange(r->left, L, R) + countRange(r->right, L, R);
}

int sumRange(Node* r, int L, int R) {
    if (r == nullptr) return 0;
    if (r->key < L) return sumRange(r->right, L, R);
    if (r->key > R) return sumRange(r->left, L, R);
    return r->key + sumRange(r->left, L, R) + sumRange(r->right, L, R);
}

void kthSmallest(Node* r, int& k, int& ans) {
    if (r == nullptr || k <= 0) return;
    kthSmallest(r->left, k, ans);
    k--;
    if (k == 0) {
        ans = r->key;
        return;
    }
    kthSmallest(r->right, k, ans);
}

Node* deleteLeaves(Node* r) {
    if (r == nullptr) return nullptr;
    if (r->left == nullptr && r->right == nullptr) {
        delete r;
        return nullptr;
    }
    r->left = deleteLeaves(r->left);
    r->right = deleteLeaves(r->right);
    return rebalance(r);
}

void collectRange(Node* r, int L, int R, int out[], int& cnt) {
    if (r == nullptr) return;
    if (L < r->key) collectRange(r->left, L, R, out, cnt);
    if (L <= r->key && r->key <= R) {
        out[cnt] = r->key;
        cnt++;
    }
    if (r->key < R) collectRange(r->right, L, R, out, cnt);
}

Node* deleteRange(Node* root, int L, int R) {
    int keys[1000];
    int cnt = 0;
    collectRange(root, L, R, keys, cnt);
    for (int i = 0; i < cnt; i++) root = deleteNode(root, keys[i]);
    return root;
}

Node* insertPlainBST(Node* r, int k) {
    if (r == nullptr) return new Node(k);
    if (k < r->key) r->left = insertPlainBST(r->left, k);
    else if (k > r->key) r->right = insertPlainBST(r->right, k);
    updateHeight(r);
    return r;
}

int storeInorder(Node* r, int a[], int i) {
    if (r == nullptr) return i;
    i = storeInorder(r->left, a, i);
    a[i] = r->key;
    i++;
    return storeInorder(r->right, a, i);
}

Node* buildBalancedTree(int a[], int lo, int hi) {
    if (lo > hi) return nullptr;
    int mid = (lo + hi) / 2;
    Node* r = new Node(a[mid]);
    r->left = buildBalancedTree(a, lo, mid - 1);
    r->right = buildBalancedTree(a, mid + 1, hi);
    updateHeight(r);
    return r;
}

int main() {
    const long long LO = -2147483649LL;
    const long long HI = 2147483648LL;

    cout << "===== TRACE B: insert 15 20 24 10 13 7 30 36 25 =====" << endl;
    showTrace = true;
    Node* root = nullptr;
    int b[] = {15, 20, 24, 10, 13, 7, 30, 36, 25};
    for (int i = 0; i < 9; i++) root = insert(root, b[i]);
    printLevelOrderBF(root);
    cout << "isAVL " << isAVL(root, LO, HI) << endl;

    cout << "===== DELETES 24 20 13 7 =====" << endl;
    int d[] = {24, 20, 13, 7};
    for (int i = 0; i < 4; i++) {
        cout << "del " << d[i] << " -> ";
        root = deleteNode(root, d[i]);
        printLevelOrderBF(root);
    }
    cout << "isAVL " << isAVL(root, LO, HI) << endl;
    deleteTree(root);

    cout << "===== 2 DEC: RANGE SUM =====" << endl;
    root = nullptr;
    int amounts[] = {200, 50, 300, 400, 700, 150};
    for (int i = 0; i < 6; i++) root = insert(root, amounts[i]);
    printLevelOrderBF(root);
    cout << "range [100,500]: ";
    printRange(root, 100, 500);
    cout << "| count " << countRange(root, 100, 500) << " | sum " << sumRange(root, 100, 500) << endl;
    int k = 2, ans = -1;
    kthSmallest(root, k, ans);
    cout << "2nd smallest " << ans << endl;
    deleteTree(root);

    cout << "===== DELETE ALL LEAVES =====" << endl;
    showTrace = false;
    root = nullptr;
    for (int key = 1; key <= 15; key++) root = insert(root, key);
    cout << "before: ";
    printLevelOrderBF(root);
    showTrace = true;
    root = deleteLeaves(root);
    cout << "after:  ";
    printLevelOrderBF(root);
    cout << "isAVL " << isAVL(root, LO, HI) << endl;
    deleteTree(root);

    cout << "===== DELETE RANGE [3,9] =====" << endl;
    showTrace = false;
    root = nullptr;
    for (int key = 1; key <= 10; key++) root = insert(root, key);
    cout << "before: ";
    printLevelOrderBF(root);
    showTrace = true;
    root = deleteRange(root, 3, 9);
    cout << "after:  ";
    printLevelOrderBF(root);
    cout << "isAVL " << isAVL(root, LO, HI) << endl;
    deleteTree(root);

    cout << "===== LAB 9 PART 1: BALANCE A SKEWED BST =====" << endl;
    Node* skewed = nullptr;
    int s[] = {10, 8, 7, 6, 5};
    for (int i = 0; i < 5; i++) skewed = insertPlainBST(skewed, s[i]);
    cout << "skewed: ";
    printLevelOrderBF(skewed);
    cout << "isAVL " << isAVL(skewed, LO, HI) << endl;
    int arr[100];
    int n = storeInorder(skewed, arr, 0);
    Node* balanced = buildBalancedTree(arr, 0, n - 1);
    cout << "balanced: ";
    printLevelOrderBF(balanced);
    cout << "isAVL " << isAVL(balanced, LO, HI) << endl;
    deleteTree(skewed);
    deleteTree(balanced);
    return 0;
}