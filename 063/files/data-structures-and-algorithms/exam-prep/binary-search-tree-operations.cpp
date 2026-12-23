#include <iostream>
#include <string>
using namespace std;

struct Node {
    int key;
    string desc;
    Node* left;
    Node* right;
    Node(int k, string d = "") : key(k), desc(d), left(nullptr), right(nullptr) {}
};

int absValue(int x) {
    if (x < 0) return -x;
    return x;
}

Node* insert(Node* root, int k, string d = "") {
    if (root == nullptr) return new Node(k, d);
    if (k < root->key) {
        root->left = insert(root->left, k, d);
    } else if (k > root->key) {
        root->right = insert(root->right, k, d);
    } else {
        cout << "Already issued: " << k << endl;
    }
    return root;
}

Node* buildBalanced(int a[], int lo, int hi) {
    if (lo > hi) return nullptr;
    int mid = (lo + hi) / 2;
    Node* r = new Node(a[mid]);
    r->left = buildBalanced(a, lo, mid - 1);
    r->right = buildBalanced(a, mid + 1, hi);
    return r;
}

Node* buildBSTFromPreorder(int pre[], int n, int& i, long long lo, long long hi) {
    if (i >= n) return nullptr;
    if (pre[i] <= lo || pre[i] >= hi) return nullptr;
    Node* r = new Node(pre[i]);
    i++;
    r->left = buildBSTFromPreorder(pre, n, i, lo, r->key);
    r->right = buildBSTFromPreorder(pre, n, i, r->key, hi);
    return r;
}

Node* search(Node* r, int k) {
    if (r == nullptr || r->key == k) return r;
    if (k < r->key) return search(r->left, k);
    return search(r->right, k);
}

Node* findMin(Node* r) {
    if (r == nullptr || r->left == nullptr) return r;
    return findMin(r->left);
}

Node* findMax(Node* r) {
    if (r == nullptr || r->right == nullptr) return r;
    return findMax(r->right);
}

void seatFinder(Node* r, int k, int compared = 0, Node* smaller = nullptr, Node* bigger = nullptr) {
    if (r == nullptr) {
        cout << k << ": Not found, " << compared << " compared, smaller ";
        if (smaller != nullptr) cout << smaller->key;
        else cout << "None";
        cout << ", bigger ";
        if (bigger != nullptr) cout << bigger->key;
        else cout << "None";
        cout << "." << endl;
        return;
    }
    compared++;
    if (k == r->key) {
        cout << k << ": Found, " << compared << " compared." << endl;
        return;
    }
    if (k < r->key) seatFinder(r->left, k, compared, smaller, r);
    else seatFinder(r->right, k, compared, r, bigger);
}

void inorder(Node* r) {
    if (r == nullptr) return;
    inorder(r->left);
    cout << r->key << " ";
    inorder(r->right);
}

void preorder(Node* r) {
    if (r == nullptr) return;
    cout << r->key << " ";
    preorder(r->left);
    preorder(r->right);
}

void postorder(Node* r) {
    if (r == nullptr) return;
    postorder(r->left);
    postorder(r->right);
    cout << r->key << " ";
}

void reverseInorder(Node* r) {
    if (r == nullptr) return;
    reverseInorder(r->right);
    cout << r->key << " ";
    reverseInorder(r->left);
}

int heightEdges(Node* r) {
    if (r == nullptr) return -1;
    return 1 + max(heightEdges(r->left), heightEdges(r->right));
}

int heightNodes(Node* r) {
    if (r == nullptr) return 0;
    return 1 + max(heightNodes(r->left), heightNodes(r->right));
}

void printLevel(Node* r, int k) {
    if (r == nullptr) return;
    if (k == 0) {
        cout << r->key << " ";
        return;
    }
    printLevel(r->left, k - 1);
    printLevel(r->right, k - 1);
}

void levelOrder(Node* root) {
    int h = heightEdges(root);
    for (int level = 0; level <= h; level++) {
        cout << "Level " << level << ": ";
        printLevel(root, level);
        cout << endl;
    }
}

void horizontalRange(Node* r, int hd, int& minHd, int& maxHd) {
    if (r == nullptr) return;
    if (hd < minHd) minHd = hd;
    if (hd > maxHd) maxHd = hd;
    horizontalRange(r->left, hd - 1, minHd, maxHd);
    horizontalRange(r->right, hd + 1, minHd, maxHd);
}

void printAt(Node* r, int hd, int dep, int targetHd, int targetDep) {
    if (r == nullptr) return;
    if (hd == targetHd && dep == targetDep) cout << r->key << " ";
    printAt(r->left, hd - 1, dep + 1, targetHd, targetDep);
    printAt(r->right, hd + 1, dep + 1, targetHd, targetDep);
}

void verticalOrderTraversal(Node* root) {
    if (root == nullptr) return;
    int minHd = 0, maxHd = 0;
    horizontalRange(root, 0, minHd, maxHd);
    int h = heightEdges(root);
    for (int c = minHd; c <= maxHd; c++) {
        cout << "Column " << c << ": ";
        for (int d = 0; d <= h; d++) printAt(root, 0, 0, c, d);
        cout << endl;
    }
}

int toArray(Node* r, int a[], int i) {
    if (r == nullptr) return i;
    i = toArray(r->left, a, i);
    a[i] = r->key;
    i++;
    return toArray(r->right, a, i);
}

int countNodes(Node* r) {
    if (r == nullptr) return 0;
    return 1 + countNodes(r->left) + countNodes(r->right);
}

int countLeaves(Node* r) {
    if (r == nullptr) return 0;
    if (r->left == nullptr && r->right == nullptr) return 1;
    return countLeaves(r->left) + countLeaves(r->right);
}

int countInternal(Node* r) {
    if (r == nullptr) return 0;
    if (r->left == nullptr && r->right == nullptr) return 0;
    return 1 + countInternal(r->left) + countInternal(r->right);
}

int countOneChild(Node* r) {
    if (r == nullptr) return 0;
    int me = 0;
    if (r->left != nullptr && r->right == nullptr) me = 1;
    if (r->left == nullptr && r->right != nullptr) me = 1;
    return me + countOneChild(r->left) + countOneChild(r->right);
}

int countTwoChild(Node* r) {
    if (r == nullptr) return 0;
    int me = 0;
    if (r->left != nullptr && r->right != nullptr) me = 1;
    return me + countTwoChild(r->left) + countTwoChild(r->right);
}

int sumAll(Node* r) {
    if (r == nullptr) return 0;
    return r->key + sumAll(r->left) + sumAll(r->right);
}

int depth(Node* r, int k) {
    if (r == nullptr) return -1;
    if (k == r->key) return 0;
    int sub;
    if (k < r->key) sub = depth(r->left, k);
    else sub = depth(r->right, k);
    if (sub == -1) return -1;
    return sub + 1;
}

bool isBalanced(Node* r) {
    if (r == nullptr) return true;
    int diff = heightNodes(r->left) - heightNodes(r->right);
    if (diff < -1 || diff > 1) return false;
    return isBalanced(r->left) && isBalanced(r->right);
}

int diameter(Node* r, int& best) {
    if (r == nullptr) return 0;
    int L = diameter(r->left, best);
    int R = diameter(r->right, best);
    if (L + R > best) best = L + R;
    return 1 + max(L, R);
}

bool isFull(Node* r) {
    if (r == nullptr) return true;
    if (r->left == nullptr && r->right != nullptr) return false;
    if (r->left != nullptr && r->right == nullptr) return false;
    return isFull(r->left) && isFull(r->right);
}

bool isBST(Node* r, long long lo, long long hi) {
    if (r == nullptr) return true;
    if (r->key <= lo || r->key >= hi) return false;
    return isBST(r->left, lo, r->key) && isBST(r->right, r->key, hi);
}

bool sameTree(Node* a, Node* b) {
    if (a == nullptr && b == nullptr) return true;
    if (a == nullptr || b == nullptr) return false;
    if (a->key != b->key) return false;
    return sameTree(a->left, b->left) && sameTree(a->right, b->right);
}

void mirror(Node* r) {
    if (r == nullptr) return;
    swap(r->left, r->right);
    mirror(r->left);
    mirror(r->right);
}

Node* copyTree(Node* r) {
    if (r == nullptr) return nullptr;
    Node* c = new Node(r->key, r->desc);
    c->left = copyTree(r->left);
    c->right = copyTree(r->right);
    return c;
}

struct Info {
    bool isBST;
    int size;
    int mn;
    int mx;
};

Info largestBSTInfo(Node* r, int& best) {
    if (r == nullptr) return {true, 0, 0, 0};
    Info L = largestBSTInfo(r->left, best);
    Info R = largestBSTInfo(r->right, best);
    bool leftOk = L.isBST && (L.size == 0 || L.mx < r->key);
    bool rightOk = R.isBST && (R.size == 0 || R.mn > r->key);
    if (leftOk && rightOk) {
        int size = L.size + R.size + 1;
        if (size > best) best = size;
        int mn = r->key;
        int mx = r->key;
        if (L.size > 0) mn = L.mn;
        if (R.size > 0) mx = R.mx;
        return {true, size, mn, mx};
    }
    return {false, 0, 0, 0};
}

int findLargestBSTSubtree(Node* root) {
    int best = 0;
    largestBSTInfo(root, best);
    return best;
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

void kthLargest(Node* r, int& k, int& ans) {
    if (r == nullptr || k <= 0) return;
    kthLargest(r->right, k, ans);
    k--;
    if (k == 0) {
        ans = r->key;
        return;
    }
    kthLargest(r->left, k, ans);
}

int secondLargest(Node* root) {
    int k = 2, ans = -1;
    kthLargest(root, k, ans);
    return ans;
}

Node* floorNode(Node* r, int k) {
    if (r == nullptr) return nullptr;
    if (r->key == k) return r;
    if (r->key > k) return floorNode(r->left, k);
    Node* better = floorNode(r->right, k);
    if (better != nullptr) return better;
    return r;
}

Node* ceilNode(Node* r, int k) {
    if (r == nullptr) return nullptr;
    if (r->key == k) return r;
    if (r->key < k) return ceilNode(r->right, k);
    Node* better = ceilNode(r->left, k);
    if (better != nullptr) return better;
    return r;
}

Node* successor(Node* r, int k) {
    if (r == nullptr) return nullptr;
    if (k < r->key) {
        Node* better = successor(r->left, k);
        if (better != nullptr) return better;
        return r;
    }
    return successor(r->right, k);
}

Node* predecessor(Node* r, int k) {
    if (r == nullptr) return nullptr;
    if (k > r->key) {
        Node* better = predecessor(r->right, k);
        if (better != nullptr) return better;
        return r;
    }
    return predecessor(r->left, k);
}

Node* closest(Node* r, int t, Node* best = nullptr) {
    if (r == nullptr) return best;
    if (best == nullptr) best = r;
    int d = absValue(r->key - t);
    int bd = absValue(best->key - t);
    if (d < bd || (d == bd && r->key < best->key)) best = r;
    if (t == r->key) return best;
    if (t < r->key) return closest(r->left, t, best);
    return closest(r->right, t, best);
}

Node* farthest(Node* root, int t) {
    Node* a = findMin(root);
    Node* b = findMax(root);
    int da = absValue(t - a->key);
    int db = absValue(b->key - t);
    if (db > da) return b;
    return a;
}

Node* lca(Node* r, int a, int b) {
    if (r == nullptr) return nullptr;
    if (a < r->key && b < r->key) return lca(r->left, a, b);
    if (a > r->key && b > r->key) return lca(r->right, a, b);
    return r;
}

int findDistanceBetweenNodes(Node* root, int a, int b) {
    if (search(root, a) == nullptr || search(root, b) == nullptr) return -1;
    Node* meet = lca(root, a, b);
    return depth(meet, a) + depth(meet, b);
}

bool printPath(Node* r, int k) {
    if (r == nullptr) {
        cout << "X (not found)" << endl;
        return false;
    }
    cout << r->key;
    if (k == r->key) {
        cout << endl;
        return true;
    }
    cout << " -> ";
    if (k < r->key) return printPath(r->left, k);
    return printPath(r->right, k);
}

bool twoSumBST(Node* r, Node* root, int target, int& a, int& b) {
    if (r == nullptr) return false;
    Node* other = search(root, target - r->key);
    if (other != nullptr && other != r) {
        a = min(r->key, other->key);
        b = max(r->key, other->key);
        return true;
    }
    if (twoSumBST(r->left, root, target, a, b)) return true;
    return twoSumBST(r->right, root, target, a, b);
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

void printKInRange(Node* r, int L, int R, int& k) {
    if (r == nullptr || k <= 0) return;
    if (L < r->key) printKInRange(r->left, L, R, k);
    if (k > 0 && L <= r->key && r->key <= R) {
        cout << r->key << " ";
        k--;
    }
    if (r->key < R) printKInRange(r->right, L, R, k);
}

void printKNotInRange(Node* r, int L, int R, int& k) {
    if (r == nullptr || k <= 0) return;
    printKNotInRange(r->left, L, R, k);
    if (k > 0 && (r->key < L || r->key > R)) {
        cout << r->key << " ";
        k--;
    }
    printKNotInRange(r->right, L, R, k);
}

bool hasChar(string s, char c) {
    for (int i = 0; i < (int)s.length(); i++)
        if (s[i] == c) return true;
    return false;
}

void printWithoutChar(Node* r, char c) {
    if (r == nullptr) return;
    printWithoutChar(r->left, c);
    if (!hasChar(r->desc, c)) cout << r->key << "(" << r->desc << ") ";
    printWithoutChar(r->right, c);
}

bool swapDesc(Node* root, int a, int b) {
    Node* x = search(root, a);
    Node* y = search(root, b);
    if (x == nullptr || y == nullptr) return false;
    swap(x->desc, y->desc);
    return true;
}

void findSwapped(Node* r, Node*& prev, Node*& first, Node*& second) {
    if (r == nullptr) return;
    findSwapped(r->left, prev, first, second);
    if (prev != nullptr && prev->key > r->key) {
        if (first == nullptr) first = prev;
        second = r;
    }
    prev = r;
    findSwapped(r->right, prev, first, second);
}

void recoverBST(Node* root) {
    Node* prev = nullptr;
    Node* first = nullptr;
    Node* second = nullptr;
    findSwapped(root, prev, first, second);
    if (first != nullptr && second != nullptr) swap(first->key, second->key);
}

void convertBSTToDLL(Node* r, Node*& head, Node*& prev) {
    if (r == nullptr) return;
    convertBSTToDLL(r->left, head, prev);
    if (prev == nullptr) {
        head = r;
    } else {
        prev->right = r;
        r->left = prev;
    }
    prev = r;
    convertBSTToDLL(r->right, head, prev);
}

void printDLL(Node* head) {
    if (head == nullptr) return;
    cout << head->key;
    if (head->right != nullptr) cout << " <-> ";
    printDLL(head->right);
}

void deleteDLL(Node* head) {
    if (head == nullptr) return;
    deleteDLL(head->right);
    delete head;
}

Node* mergeBSTs(Node* a, Node* b) {
    int na = countNodes(a);
    int nb = countNodes(b);
    int* A = new int[na];
    int* B = new int[nb];
    int* C = new int[na + nb];
    toArray(a, A, 0);
    toArray(b, B, 0);
    int i = 0, j = 0, k = 0;
    while (i < na && j < nb) {
        if (A[i] < B[j]) {
            C[k++] = A[i++];
        } else if (A[i] > B[j]) {
            C[k++] = B[j++];
        } else {
            C[k++] = A[i++];
            j++;
        }
    }
    while (i < na) C[k++] = A[i++];
    while (j < nb) C[k++] = B[j++];
    Node* result = buildBalanced(C, 0, k - 1);
    delete[] A;
    delete[] B;
    delete[] C;
    return result;
}

Node* deleteNode(Node* r, int k) {
    if (r == nullptr) {
        cout << k << " Code not found" << endl;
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
    return r;
}

Node* deleteLeaves(Node* r) {
    if (r == nullptr) return nullptr;
    if (r->left == nullptr && r->right == nullptr) {
        delete r;
        return nullptr;
    }
    r->left = deleteLeaves(r->left);
    r->right = deleteLeaves(r->right);
    return r;
}

Node* deleteOneChildNodes(Node* r) {
    if (r == nullptr) return nullptr;
    r->left = deleteOneChildNodes(r->left);
    r->right = deleteOneChildNodes(r->right);
    if (r->left != nullptr && r->right == nullptr) {
        Node* child = r->left;
        delete r;
        return child;
    }
    if (r->left == nullptr && r->right != nullptr) {
        Node* child = r->right;
        delete r;
        return child;
    }
    return r;
}

Node* trimOutside(Node* r, int L, int R) {
    if (r == nullptr) return nullptr;
    r->left = trimOutside(r->left, L, R);
    r->right = trimOutside(r->right, L, R);
    if (r->key < L) {
        Node* child = r->right;
        delete r;
        return child;
    }
    if (r->key > R) {
        Node* child = r->left;
        delete r;
        return child;
    }
    return r;
}

void collectMultiples(Node* r, int n, bool wantMultiple, int out[], int& cnt, int m) {
    if (r == nullptr || cnt >= m) return;
    collectMultiples(r->left, n, wantMultiple, out, cnt, m);
    bool isMultiple = (r->key % n == 0);
    if (cnt < m && isMultiple == wantMultiple) {
        out[cnt] = r->key;
        cnt++;
    }
    collectMultiples(r->right, n, wantMultiple, out, cnt, m);
}

Node* deleteMMultiples(Node* root, int m, int n, bool wantMultiple) {
    int keys[1000];
    int cnt = 0;
    collectMultiples(root, n, wantMultiple, keys, cnt, m);
    for (int i = 0; i < cnt; i++) root = deleteNode(root, keys[i]);
    return root;
}

void deleteTree(Node* r) {
    if (r == nullptr) return;
    deleteTree(r->left);
    deleteTree(r->right);
    delete r;
}

int main() {
    Node* root = nullptr;
    int in[] = {50, 30, 70, 20, 40, 60, 80, 30, 65};
    string d[] = {"apple", "kiwi", "mango", "pear", "plum", "fig", "lime", "kiwi", "date"};
    for (int i = 0; i < 9; i++) root = insert(root, in[i], d[i]);

    cout << "===== TRAVERSALS =====" << endl;
    cout << "Inorder:   ";
    inorder(root);
    cout << endl;
    cout << "Preorder:  ";
    preorder(root);
    cout << endl;
    cout << "Postorder: ";
    postorder(root);
    cout << endl;
    cout << "Desc:      ";
    reverseInorder(root);
    cout << endl;
    levelOrder(root);
    verticalOrderTraversal(root);

    cout << "===== COUNTS AND SHAPE =====" << endl;
    cout << "nodes " << countNodes(root) << ", leaves " << countLeaves(root)
         << ", internal " << countInternal(root) << ", one-child " << countOneChild(root)
         << ", two-child " << countTwoChild(root) << ", sum " << sumAll(root) << endl;
    int best = 0;
    diameter(root, best);
    cout << "height(edges) " << heightEdges(root) << ", height(nodes) " << heightNodes(root)
         << ", depth(65) " << depth(root, 65) << ", balanced " << isBalanced(root)
         << ", full " << isFull(root) << ", diameter " << best << endl;

    cout << "===== VALIDATE AND BUILD =====" << endl;
    cout << "isBST " << isBST(root, -2147483649LL, 2147483648LL) << endl;
    int pre[] = {50, 30, 20, 40, 70, 60, 65, 80};
    int idx = 0;
    Node* backup = buildBSTFromPreorder(pre, 8, idx, -2147483649LL, 2147483648LL);
    if (sameTree(root, backup)) cout << "Backup from preorder is safe" << endl;
    else cout << "Backup from preorder is wrong" << endl;
    deleteTree(backup);
    Node* m = copyTree(root);
    mirror(m);
    cout << "Mirror inorder: ";
    inorder(m);
    cout << " isBST " << isBST(m, -2147483649LL, 2147483648LL) << endl;
    deleteTree(m);

    cout << "===== ORDER STATISTICS =====" << endl;
    int k = 3, ans = -1;
    kthSmallest(root, k, ans);
    cout << "3rd smallest " << ans;
    k = 3;
    ans = -1;
    kthLargest(root, k, ans);
    cout << ", 3rd largest " << ans;
    cout << ", 2nd largest " << secondLargest(root) << endl;
    cout << "floor(64) " << floorNode(root, 64)->key << ", ceil(64) " << ceilNode(root, 64)->key
         << ", succ(50) " << successor(root, 50)->key << ", pred(50) " << predecessor(root, 50)->key << endl;

    cout << "===== DISTANCE =====" << endl;
    cout << "closest(56) " << closest(root, 56)->key << ", closest(55) " << closest(root, 55)->key
         << ", farthest(56) " << farthest(root, 56)->key << endl;
    cout << "lca(20,40) " << lca(root, 20, 40)->key << ", lca(20,65) " << lca(root, 20, 65)->key
         << ", distance(20,40) " << findDistanceBetweenNodes(root, 20, 40)
         << ", distance(20,65) " << findDistanceBetweenNodes(root, 20, 65) << endl;
    cout << "path to 65: ";
    printPath(root, 65);
    cout << "path to 66: ";
    printPath(root, 66);
    int a = 0, b = 0;
    if (twoSumBST(root, root, 100, a, b)) cout << "twoSum 100: " << a << " + " << b << endl;
    else cout << "twoSum 100: no pair" << endl;
    if (twoSumBST(root, root, 1000, a, b)) cout << "twoSum 1000: " << a << " + " << b << endl;
    else cout << "twoSum 1000: no pair" << endl;

    cout << "===== RANGE =====" << endl;
    cout << "range[35,65]: ";
    printRange(root, 35, 65);
    cout << "| count " << countRange(root, 35, 65) << " | sum " << sumRange(root, 35, 65) << endl;
    k = 2;
    cout << "first 2 in [35,65]: ";
    printKInRange(root, 35, 65, k);
    cout << endl;
    k = 3;
    cout << "first 3 NOT in [35,65]: ";
    printKNotInRange(root, 35, 65, k);
    cout << endl;

    cout << "===== DESCRIPTIONS =====" << endl;
    cout << "desc without 'i': ";
    printWithoutChar(root, 'i');
    cout << endl;
    swapDesc(root, 20, 80);
    cout << "after swapDesc(20,80): 20=" << search(root, 20)->desc << " 80=" << search(root, 80)->desc << endl;

    cout << "===== RECOVER / LARGEST BST / DLL / MERGE =====" << endl;
    Node* broken = copyTree(root);
    swap(search(broken, 20)->key, search(broken, 65)->key);
    cout << "broken inorder: ";
    inorder(broken);
    cout << " isBST " << isBST(broken, -2147483649LL, 2147483648LL) << endl;
    recoverBST(broken);
    cout << "recovered inorder: ";
    inorder(broken);
    cout << " isBST " << isBST(broken, -2147483649LL, 2147483648LL) << endl;
    deleteTree(broken);

    Node* g = new Node(10);
    g->left = new Node(5);
    g->right = new Node(15);
    g->left->left = new Node(1);
    g->left->right = new Node(8);
    g->right->right = new Node(7);
    cout << "largest BST subtree size: " << findLargestBSTSubtree(g) << endl;
    deleteTree(g);

    Node* list = copyTree(root);
    Node* head = nullptr;
    Node* prev = nullptr;
    convertBSTToDLL(list, head, prev);
    cout << "DLL: ";
    printDLL(head);
    cout << endl;
    deleteDLL(head);

    int s1[] = {1, 3, 5};
    int s2[] = {2, 4, 5, 8};
    Node* t1 = buildBalanced(s1, 0, 2);
    Node* t2 = buildBalanced(s2, 0, 3);
    Node* merged = mergeBSTs(t1, t2);
    cout << "merged inorder: ";
    inorder(merged);
    cout << "| preorder: ";
    preorder(merged);
    cout << endl;
    deleteTree(t1);
    deleteTree(t2);
    deleteTree(merged);

    cout << "===== LAB 8 TASK 2 =====" << endl;
    Node* seats = nullptr;
    int sv[] = {45, 20, 60, 10, 30, 50, 70, 25, 35};
    for (int i = 0; i < 9; i++) seats = insert(seats, sv[i]);
    seatFinder(seats, 35);
    seatFinder(seats, 55);
    seatFinder(seats, 5);
    seatFinder(seats, 70);
    deleteTree(seats);

    cout << "===== LAB 8 TASK 3 =====" << endl;
    Node* w = nullptr;
    int wv[] = {50, 30, 70, 20, 40, 60, 80, 35, 45, 65};
    for (int i = 0; i < 10; i++) w = insert(w, wv[i]);
    int rm[] = {20, 70, 30, 50, 99};
    for (int i = 0; i < 5; i++) w = deleteNode(w, rm[i]);
    cout << "Remaining: ";
    preorder(w);
    cout << endl;
    cout << "Height " << heightEdges(w) << endl;
    deleteTree(w);

    cout << "===== DELETES =====" << endl;
    Node* t3 = copyTree(root);
    t3 = deleteOneChildNodes(t3);
    cout << "deleteOneChildNodes: ";
    preorder(t3);
    cout << endl;
    deleteTree(t3);
    root = deleteNode(root, 99);
    root = deleteNode(root, 50);
    cout << "after delete 50: ";
    preorder(root);
    cout << endl;
    Node* t4 = copyTree(root);
    t4 = deleteLeaves(t4);
    cout << "deleteLeaves: ";
    preorder(t4);
    cout << endl;
    deleteTree(t4);
    t4 = copyTree(root);
    t4 = trimOutside(t4, 30, 65);
    cout << "trim [30,65]: ";
    preorder(t4);
    cout << endl;
    deleteTree(t4);
    root = deleteMMultiples(root, 2, 20, true);
    cout << "delete 2 multiples of 20: ";
    inorder(root);
    cout << endl;

    int sorted[] = {1, 2, 3, 4, 5, 6, 7};
    Node* bal = buildBalanced(sorted, 0, 6);
    cout << "balanced from sorted: ";
    preorder(bal);
    cout << " height(edges) " << heightEdges(bal) << endl;
    deleteTree(bal);

    deleteTree(root);
    return 0;
}