# DSA Practice Workbook (C++)

40 questions across four parts, 10 each: sorting with binary search, linked lists, array-based stack and queue, and pointers with jagged arrays and OOP. Every solution was compiled and run with g++ (C++17), and the sample outputs in the comments are real outputs.

**Code assumption.** Snippets assume `#include <bits/stdc++.h>` and `using namespace std;`. In the exam, include the specific headers your lab allows.

## What your past papers actually test \[Certain, from the four files\]

| Paper | Q1 (16 marks) | Q2 (16 marks) | Q3 (18 marks) |
| --- | --- | --- | --- |
| Shift I-A | Sort by date with tie-break, binary search by name | Doubly linked list expression calculator with brackets | Palindrome in a matrix (recursion) |
| Shift I-B | Sort descending, binary search, no bubble sort | Nested doubly linked lists, PEMDAS | Find strings and their counts in a matrix (backtracking) |
| Shift II-A | Replace array values by rank | Card class and linked-list card game | Best-health path in a 6x6 grid |
| Shift II-B | Stable frequency sort against a second array | Card game with points | Best-energy path in a 6x6 grid |

What this means for your preparation:

1. **Q1 is always sorting plus searching on an array of structs or values.** Part A covers it. A1 to A4 are rebuilt from these papers.
2. **Q2 is always a linked list, usually doubly, with a class design on top.** Part B covers it. B1 and B2 are rebuilt from these papers. D4 is the card game.
3. **Q3 is recursion, backtracking or path-finding on a grid in all four papers (18 of 50 marks).** You told me it is not on your syllabus, so this workbook excludes it. Confirm that against your course outline, because the same instructors wrote these papers. \[Likely\]
4. **Stack/queue on arrays and jagged arrays do not appear in these four papers at all.** I kept them because you listed them. If time is tight, cut Part C's stretch problems before touching Parts A, B or D4.
5. **The papers contain ambiguities.** For example, the rank-replacement example text and its sample output disagree. The instructions say to write your assumptions on the paper, and marks usually follow a clear assumption plus working code.

The papers are LeetCode easy to medium problems wrapped in a story. Questions marked "stretch" are harder than what the papers ask, so do the core questions first.

## How to use it

1. Attempt each question for 20 minutes before reading its solution. Questions come first and solutions after, so you are not tempted to peek.
2. Draw before coding: boxes and arrows for linked lists, the array after each pass for sorting.
3. After reading a solution, close it and retype it from memory the next day. That is what makes it stick.
4. Mark each problem Solved alone, Solved with hint, or Needed the solution. Repeat only the last two.

## Suggested split for your two days

| Day | Parts | Do first | Do last if time remains |
| --- | --- | --- | --- |
| 1 | A and B | A1 to A6, B1 to B6 | A7 to A10, B7 to B10 |
| 2 | C and D | D4, D2, D3, C1 to C7, D5 to D10 | C8 to C10 |

The riskiest assumption is that Day 2 holds two full parts. If Part C runs long, hard-stop it at 3 hours.

---

## Part A: Sorting and Binary Search

Questions A1 to A4 are rebuilt from your past papers. A5 and A6 are the theory-tracing questions. A7 to A10 are LeetCode-style stretch problems.

### Questions

**A1 (past paper, Shift I-A).** Hammad's boutique has `n` customers, each with a name, order day and order month. Sort them by date, earliest first. If two dates are equal, the customer with the longer name goes first. Assign hanger numbers 1..n in the served order. Write `findHanger(name)` using binary search that returns the hanger number, or -1 if the customer is not found. Bubble sort is not allowed.

**A2 (past paper, Shift I-B, harder).** Assignments have a name and a due day number. Sort them in descending order of due day with selection sort. Then write a binary search that returns the position of the FIRST assignment with a given due day (duplicates exist), or -1. Is your selection sort stable? Give an input that proves your answer.

**A3 (past paper, Shift II-A).** An array holds values in \[0, 1000\]. Replace each element by its rank: the smallest value becomes 0, the next distinct value becomes 1, and equal values share a rank. Do it in O(n + 1000) without a comparison sort.

**A4 (past paper, Shift II-B).** Given arrays `a` and `b`, put the elements of `a` that appear in `b` first, ordered by frequency in `a` (descending). Ties keep the order of first appearance in `a`. The remaining elements follow in their original order. For `a={5,3,5,2,3,4,2}` and `b={3,5,2}` the answer is `{5,5,3,3,2,2,4}`.

**A5 (theory trace + code).** Trace Shell sort (gap = n/2) by hand on `{23,12,1,8,34,54,2,3}`, writing the array after every gap. Then code it, print the array after each gap, and count comparisons and shifts. Verify against your trace.

**A6 (theory trace + code).** Implement comb sort with shrink factor 1.3 that prints the array after every pass and returns the pass count. Run it on a reversed array of 10 elements. State the exact loop-termination condition and explain why `gap == 1` alone is not enough.

**A7 (LeetCode 1636, stretch).** Sort an array by increasing frequency. Values with equal frequency go in decreasing order. You may not call `std::sort`.

**A8 (LeetCode 969, stretch).** Pancake sorting: the only operation is reversing a prefix of length `k`. Return a sequence of `k` values that sorts the array.

**A9 (LeetCode 33 and 153, stretch).** A sorted array of distinct values was rotated at an unknown pivot. Find a target in O(log n). Then find the index of the minimum in O(log n).

**A10 (LeetCode 56, stretch).** Merge overlapping intervals. Write your own insertion sort for the intervals by start time.

### Solutions

**A1.** The trap is that the array is sorted by date, so binary search by name is invalid on it. Keep a second copy sorted by name and search that.

```cpp
struct Cust { string name; int day, month, hanger; };

bool servedBefore(const Cust& a, const Cust& b) {
    if (a.month != b.month) return a.month < b.month;
    if (a.day != b.day) return a.day < b.day;
    return a.name.size() > b.name.size();      // longer name first
}
bool nameLess(const Cust& a, const Cust& b) { return a.name < b.name; }

void insertionSort(Cust c[], int n, bool (*before)(const Cust&, const Cust&)) {
    for (int i = 1; i < n; i++) {
        Cust key = c[i];
        int j = i - 1;
        while (j >= 0 && before(key, c[j])) { c[j + 1] = c[j]; j--; }
        c[j + 1] = key;
    }
}

int findHanger(Cust byName[], int n, const string& name) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (byName[mid].name == name) return byName[mid].hanger;
        if (byName[mid].name < name) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

int main() {
    Cust c[5] = {{"Mubeen",9,9,0},{"Ali",1,9,0},{"Shaheer",15,9,0},{"Sadiq",8,9,0},{"Romaan",20,9,0}};
    insertionSort(c, 5, servedBefore);
    for (int i = 0; i < 5; i++) c[i].hanger = i + 1;      // hanger = served order
    Cust byName[5];
    for (int i = 0; i < 5; i++) byName[i] = c[i];
    insertionSort(byName, 5, nameLess);
    cout << findHanger(byName, 5, "Mubeen") << ' ' << findHanger(byName, 5, "Zed") << '\n';  // 3 -1
}
```

**A2.** The binary search must keep going left after a hit, so it finds the first occurrence. Selection sort is NOT stable because the long-distance swap can jump an element over an equal one. Input `{A:5, B:5, C:3}` sorted descending: the first pass swaps position 0 with the max, and later passes can reorder equal keys. Use `{B:3, A:5, C:5}` to see A and C swap relative order.

```cpp
struct Asg { char name; int due; };

void selectionSortDesc(Asg a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int mx = i;
        for (int j = i + 1; j < n; j++) if (a[j].due > a[mx].due) mx = j;
        swap(a[i], a[mx]);
    }
}

int firstPosDesc(Asg a[], int n, int due) {
    int lo = 0, hi = n - 1, ans = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid].due == due) { ans = mid; hi = mid - 1; }   // keep looking left
        else if (a[mid].due > due) lo = mid + 1;              // descending order
        else hi = mid - 1;
    }
    return ans;
}

int main() {
    Asg a[5] = {{'A',9},{'B',7},{'C',5},{'D',15},{'E',2}};
    selectionSortDesc(a, 5);
    for (int i = 0; i < 5; i++) cout << a[i].name << ' ';    // D A B C E
    cout << '\n' << firstPosDesc(a, 5, 7) << ' ' << firstPosDesc(a, 5, 8) << '\n';  // 2 -1
}
```

**A3.** Counting presence over the value range gives dense ranks in one pass. The paper's own example is self-contradictory (its text gives 8 the rank 2 and 12 the rank 3, but its sample output `{2,0,1,0,3,1}` is dense rank), so write your assumption in the exam. Dense rank is used here.

```cpp
void rankReplace(int a[], int n) {
    bool present[1001] = {false};
    int rk[1001];
    for (int i = 0; i < n; i++) present[a[i]] = true;
    int r = 0;
    for (int v = 0; v <= 1000; v++) if (present[v]) rk[v] = r++;
    for (int i = 0; i < n; i++) a[i] = rk[a[i]];
}

int main() {
    int a[6] = {12, 5, 8, 5, 15, 8};
    rankReplace(a, 6);
    for (int x : a) cout << x << ' ';        // 2 0 1 0 3 1
}
```

**A4.** Build distinct values in first-appearance order with counts. Keep only those present in `b`. Use a stable insertion sort with a STRICT comparison (`<`), which is what preserves the tie order. Then append the leftovers.

```cpp
vector<int> freqSort(const vector<int>& a, const vector<int>& b) {
    vector<int> val, cnt;
    for (int x : a) {
        int k = -1;
        for (int i = 0; i < (int)val.size(); i++) if (val[i] == x) { k = i; break; }
        if (k < 0) { val.push_back(x); cnt.push_back(1); } else cnt[k]++;
    }
    auto inB = [&](int x) { return find(b.begin(), b.end(), x) != b.end(); };
    vector<int> v, c;
    for (int i = 0; i < (int)val.size(); i++) if (inB(val[i])) { v.push_back(val[i]); c.push_back(cnt[i]); }
    for (int i = 1; i < (int)v.size(); i++) {
        int kv = v[i], kc = c[i], j = i - 1;
        while (j >= 0 && c[j] < kc) { v[j + 1] = v[j]; c[j + 1] = c[j]; j--; }   // strict: stable
        v[j + 1] = kv; c[j + 1] = kc;
    }
    vector<int> out;
    for (int i = 0; i < (int)v.size(); i++) for (int t = 0; t < c[i]; t++) out.push_back(v[i]);
    for (int x : a) if (!inB(x)) out.push_back(x);
    return out;
}

int main() {
    for (int x : freqSort({5,3,5,2,3,4,2}, {3,5,2})) cout << x << ' ';   // 5 5 3 3 2 2 4
    cout << '\n';
    for (int x : freqSort({5,3,5,2,3,4,2}, {5,2})) cout << x << ' ';     // 5 5 2 2 3 3 4
}
```

**A5.** After each gap the array is gap-sorted, so the last pass (gap 1) is a plain insertion sort on an almost-sorted array. That is why Shell sort beats insertion sort.

```cpp
void shellSort(int a[], int n) {
    long cmp = 0, mv = 0;
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int tmp = a[i], j = i;
            while (j >= gap) {
                cmp++;
                if (a[j - gap] > tmp) { a[j] = a[j - gap]; mv++; j -= gap; }
                else break;
            }
            a[j] = tmp;
        }
        cout << "gap " << gap << ": ";
        for (int i = 0; i < n; i++) cout << a[i] << ' ';
        cout << '\n';
    }
    cout << "comparisons=" << cmp << " shifts=" << mv << '\n';
}

int main() {
    int a[8] = {23, 12, 1, 8, 34, 54, 2, 3};
    shellSort(a, 8);
}
```

**A6.** The loop ends only when `gap == 1` AND a full pass made no swap. At gap 1 comb sort is bubble sort, and a pass without swaps proves the array is sorted. A gap above 1 with no swaps proves nothing, because larger gaps only roughly sort.

```cpp
int combSort(int a[], int n) {
    int gap = n, pass = 0;
    bool swapped = true;
    while (gap > 1 || swapped) {
        gap = max(1, (int)(gap / 1.3));
        swapped = false;
        pass++;
        for (int i = 0; i + gap < n; i++)
            if (a[i] > a[i + gap]) { swap(a[i], a[i + gap]); swapped = true; }
        cout << "pass " << pass << " (gap " << gap << "): ";
        for (int i = 0; i < n; i++) cout << a[i] << ' ';
        cout << '\n';
    }
    return pass;
}

int main() {
    int a[10] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    int passes = combSort(a, 10);
    cout << "passes = " << passes << '\n';
}
```

**A7.** Build (value, count) pairs, then insertion sort with a two-key rule. The key moves ahead of `j` when `j` has the higher count, or an equal count and the smaller value.

```cpp
vector<int> freqAsc(const vector<int>& a) {
    vector<int> v, c;
    for (int x : a) {
        int k = -1;
        for (int i = 0; i < (int)v.size(); i++) if (v[i] == x) { k = i; break; }
        if (k < 0) { v.push_back(x); c.push_back(1); } else c[k]++;
    }
    int m = v.size();
    for (int i = 1; i < m; i++) {
        int kv = v[i], kc = c[i], j = i - 1;
        while (j >= 0 && (c[j] > kc || (c[j] == kc && v[j] < kv))) {
            v[j + 1] = v[j]; c[j + 1] = c[j]; j--;
        }
        v[j + 1] = kv; c[j + 1] = kc;
    }
    vector<int> r;
    for (int i = 0; i < m; i++) for (int t = 0; t < c[i]; t++) r.push_back(v[i]);
    return r;
}

int main() {
    for (int x : freqAsc({1,1,2,2,2,3})) cout << x << ' ';   // 3 1 1 2 2 2
    cout << '\n';
    for (int x : freqAsc({2,3,1,3,2})) cout << x << ' ';     // 1 3 3 2 2
}
```

**A8.** This is selection sort where "swap" becomes up to two flips. For each size from n down to 2, flip the max to the front, then flip it to position `size-1`. At most 2n flips.

```cpp
vector<int> pancake(vector<int> a) {
    vector<int> res;
    for (int size = a.size(); size > 1; size--) {
        int mx = 0;
        for (int i = 0; i < size; i++) if (a[i] > a[mx]) mx = i;
        if (mx == size - 1) continue;
        if (mx > 0) { reverse(a.begin(), a.begin() + mx + 1); res.push_back(mx + 1); }
        reverse(a.begin(), a.begin() + size); res.push_back(size);
    }
    return res;
}

int main() {
    for (int k : pancake({3, 2, 4, 1})) cout << k << ' ';
    cout << '\n';
}
```

**A9.** One half of `[lo, hi]` is always sorted. Check which half, then check whether the target lies inside it. The minimum search compares `a[mid]` with `a[hi]`.

```cpp
int searchRotated(const vector<int>& a, int t) {
    int lo = 0, hi = (int)a.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == t) return mid;
        if (a[lo] <= a[mid]) {                       // left half sorted
            if (a[lo] <= t && t < a[mid]) hi = mid - 1; else lo = mid + 1;
        } else {                                     // right half sorted
            if (a[mid] < t && t <= a[hi]) lo = mid + 1; else hi = mid - 1;
        }
    }
    return -1;
}

int minIndex(const vector<int>& a) {
    int lo = 0, hi = (int)a.size() - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] > a[hi]) lo = mid + 1; else hi = mid;
    }
    return lo;
}

int main() {
    vector<int> a = {4, 5, 6, 7, 0, 1, 2};
    cout << searchRotated(a, 0) << ' ' << searchRotated(a, 3) << ' ' << minIndex(a) << '\n';  // 4 -1 4
}
```

**A10.** After sorting by start, an interval either overlaps the last merged one (extend its end with `max`) or starts a new one.

```cpp
struct Iv { int s, e; };

vector<Iv> mergeIntervals(vector<Iv> v) {
    for (int i = 1; i < (int)v.size(); i++) {
        Iv key = v[i];
        int j = i - 1;
        while (j >= 0 && v[j].s > key.s) { v[j + 1] = v[j]; j--; }
        v[j + 1] = key;
    }
    vector<Iv> r;
    for (auto& x : v) {
        if (r.empty() || r.back().e < x.s) r.push_back(x);
        else r.back().e = max(r.back().e, x.e);
    }
    return r;
}

int main() {
    for (auto& x : mergeIntervals({{1,3},{8,10},{2,6},{15,18}})) cout << '[' << x.s << ',' << x.e << "] ";
    // [1,6] [8,10] [15,18]
}
```

## Part B: Linked Lists (singly, doubly, circular)

B1 and B2 are rebuilt from your past papers. Draw boxes and arrows before writing any pointer code.

### Questions

**B1 (past paper, Shift I-A).** A doubly linked list holds an expression, one token per node: numbers, operators (`add`, `minus`, `multiply`, `divide`) and brackets. Evaluate it, with brackets solved innermost first and `*` `/` before `+` `-`. Example: `10 add ( 12 multiply ( 2 ) minus 2 )` gives 32. Create separate `Node` and `List` classes.

**B2 (past paper, Shift I-B).** An outer doubly linked list has nodes that each hold an inner doubly linked list with one expression such as `12 + 13 - 5`. Evaluate every inner expression with PEMDAS (no brackets) and print the sum of all results. Inner `12 + 13 - 5` and `12 / 2 * 3` give 20 + 18 = 38. Note the uploaded paper's drawing says `15` but its text says `5`; the answer 38 only works with 5.

**B3 (LeetCode 25).** Reverse a singly linked list in groups of `k`. A final group shorter than `k` stays as it is.

**B4 (LeetCode 143).** Reorder `L0 -> L1 -> ... -> Ln` into `L0 -> Ln -> L1 -> Ln-1 -> ...` in place, without extra storage.

**B5 (LeetCode 142).** Return the node where a cycle begins, or null. Then remove the cycle. Explain why Floyd's second phase works.

**B6 (LeetCode 445).** Add two numbers stored as singly linked lists with the most significant digit first. You may not reverse the inputs. Use array-based stacks.

**B7 (LeetCode 430).** A doubly linked list node also has a `child` pointer to another doubly list. Flatten it into one doubly list, inserting each child list right after its parent.

**B8 (LeetCode 146).** Design an LRU cache with `get` and `put` in O(1). Use your own doubly linked list.

**B9 (circular, LeetCode 1823).** `n` people stand in a circle. Starting at person 1, every `k`-th person is eliminated. Use a circular singly linked list, print the elimination order and return the survivor.

**B10 (LeetCode 148).** Sort a singly linked list in O(n log n) time by relinking nodes, not by copying values into an array.

### Solutions

Helper for B3 to B6 and B10 (the other solutions define their own types):

```cpp
//@helper
struct ListNode { int val; ListNode* next; ListNode(int v) : val(v), next(nullptr) {} };
ListNode* build(initializer_list<int> xs) {
    ListNode d(0), *t = &d;
    for (int x : xs) { t->next = new ListNode(x); t = t->next; }
    return d.next;
}
void show(ListNode* h) {
    for (; h; h = h->next) cout << h->val << (h->next ? " -> " : "");
    cout << '\n';
}
```

**B1.** Recursive descent has three levels: `expr` handles `+ -`, `term` handles `* /`, `factor` handles a number or a bracketed `expr`. The shared cursor walks the list once. Assumptions to write in the exam: each number is a whole node, no negative literals, no division by zero.

```cpp
struct Node {
    string d; Node *next = nullptr, *prev = nullptr;
    Node(string s) : d(s) {}
};
class List {
public:
    Node *head = nullptr, *tail = nullptr;
    void add(const string& s) {
        Node* n = new Node(s);
        if (!head) head = tail = n; else { tail->next = n; n->prev = tail; tail = n; }
    }
    ~List() { while (head) { Node* t = head; head = head->next; delete t; } }
};

static Node* cur;
char opOf(const string& s) {
    if (s == "add" || s == "+") return '+';
    if (s == "minus" || s == "-") return '-';
    if (s == "multiply" || s == "*") return '*';
    if (s == "divide" || s == "/") return '/';
    return 0;
}
long long expr();
long long factor() {
    if (cur->d == "(") {
        cur = cur->next;
        long long v = expr();
        if (cur && cur->d == ")") cur = cur->next;
        return v;
    }
    long long v = stoll(cur->d);
    cur = cur->next;
    return v;
}
long long term() {
    long long v = factor();
    while (cur && (opOf(cur->d) == '*' || opOf(cur->d) == '/')) {
        char o = opOf(cur->d); cur = cur->next;
        long long r = factor();
        v = (o == '*') ? v * r : v / r;
    }
    return v;
}
long long expr() {
    long long v = term();
    while (cur && (opOf(cur->d) == '+' || opOf(cur->d) == '-')) {
        char o = opOf(cur->d); cur = cur->next;
        long long r = term();
        v = (o == '+') ? v + r : v - r;
    }
    return v;
}
long long evaluate(List& l) { cur = l.head; return expr(); }

int main() {
    List l;
    for (string s : {"10","add","(","12","multiply","(","2",")","minus","2",")"}) l.add(s);
    cout << evaluate(l) << '\n';   // 32
}
```

**B2.** Without brackets, PEMDAS needs two passes. Pass 1 folds `*` and `/` into the running left operand. Pass 2 does `+` and `-` left to right. Both levels are doubly linked as required.

```cpp
struct Tok { string d; Tok *next = nullptr, *prev = nullptr; };
struct Expr {                              // OUTER node, owns an inner doubly list
    Tok *head = nullptr, *tail = nullptr;
    Expr *next = nullptr, *prev = nullptr;
    void add(const string& s) {
        Tok* t = new Tok{s};
        if (!head) head = tail = t; else { tail->next = t; t->prev = tail; tail = t; }
    }
};

long long solve(Expr* e) {
    long long nums[100]; char ops[100]; int n = 0, m = 0;
    for (Tok* t = e->head; t; t = t->next) {
        if (isdigit((unsigned char)t->d[0])) nums[n++] = stoll(t->d); else ops[m++] = t->d[0];
    }
    long long n2[100]; char o2[100]; int cn = 0, co = 0;
    n2[cn++] = nums[0];
    for (int i = 0; i < m; i++) {                         // pass 1: * and /
        if (ops[i] == '*') n2[cn - 1] *= nums[i + 1];
        else if (ops[i] == '/') n2[cn - 1] /= nums[i + 1];
        else { o2[co++] = ops[i]; n2[cn++] = nums[i + 1]; }
    }
    long long r = n2[0];
    for (int i = 0; i < co; i++) r = (o2[i] == '+') ? r + n2[i + 1] : r - n2[i + 1];   // pass 2
    return r;
}

int main() {
    Expr *a = new Expr, *b = new Expr;
    a->next = b; b->prev = a;
    for (string s : {"12","+","13","-","5"}) a->add(s);
    for (string s : {"12","/","2","*","3"}) b->add(s);
    long long total = 0;
    for (Expr* e = a; e; e = e->next) total += solve(e);
    cout << total << '\n';   // 38
}
```

**B3.** First check that `k` nodes exist. If not, return the head untouched. Otherwise reverse the group so it points at the already-processed rest of the list.

```cpp
ListNode* reverseKGroup(ListNode* head, int k) {
    ListNode* p = head;
    int cnt = 0;
    while (p && cnt < k) { p = p->next; cnt++; }
    if (cnt < k) return head;
    ListNode *prev = reverseKGroup(p, k), *cur = head;
    while (cnt--) { ListNode* nx = cur->next; cur->next = prev; prev = cur; cur = nx; }
    return prev;
}

int main() {
    show(reverseKGroup(build({1,2,3,4,5}), 2));   // 2 -> 1 -> 4 -> 3 -> 5
    show(reverseKGroup(build({1,2,3,4,5}), 3));   // 3 -> 2 -> 1 -> 4 -> 5
}
```

**B4.** Three known pieces combined: find the middle, reverse the second half, interleave. Cut the first half with `slow->next = nullptr` before reversing, or you create a cycle.

```cpp
void reorderList(ListNode* head) {
    if (!head || !head->next) return;
    ListNode *slow = head, *fast = head;
    while (fast->next && fast->next->next) { slow = slow->next; fast = fast->next->next; }
    ListNode* second = slow->next;
    slow->next = nullptr;
    ListNode* prev = nullptr;
    while (second) { ListNode* nx = second->next; second->next = prev; prev = second; second = nx; }
    ListNode *a = head, *b = prev;
    while (b) {
        ListNode *an = a->next, *bn = b->next;
        a->next = b; b->next = an;
        a = an; b = bn;
    }
}

int main() {
    ListNode* h = build({1,2,3,4,5});
    reorderList(h);
    show(h);   // 1 -> 5 -> 2 -> 4 -> 3
}
```

**B5.** Let `L` be the distance from the head to the cycle entry, `C` the cycle length, and `x` how far past the entry the slow pointer is when they meet. Fast has gone twice as far: `2(L+x) = L + x + kC`, so `L = kC - x`. A pointer from the head and one from the meeting point, both moving one step at a time, therefore meet at the entry.

```cpp
ListNode* detectCycle(ListNode* head) {
    ListNode *s = head, *f = head;
    while (f && f->next) {
        s = s->next; f = f->next->next;
        if (s == f) {
            s = head;
            while (s != f) { s = s->next; f = f->next; }
            return s;
        }
    }
    return nullptr;
}
void removeCycle(ListNode* head) {
    ListNode* start = detectCycle(head);
    if (!start) return;
    ListNode* p = start;
    while (p->next != start) p = p->next;
    p->next = nullptr;
}

int main() {
    ListNode* h = build({1,2,3,4,5});
    ListNode* n3 = h->next->next;
    ListNode* t = h; while (t->next) t = t->next;
    t->next = n3;                                   // 5 points back to 3
    cout << detectCycle(h)->val << '\n';            // 3
    removeCycle(h);
    show(h);                                        // 1 -> 2 -> 3 -> 4 -> 5
}
```

**B6.** Pushing digits onto two array stacks gives the least significant digit on top without reversing anything. Pop both, add with a carry, and prepend each result digit to the answer.

```cpp
ListNode* addForward(ListNode* a, ListNode* b) {
    int s1[200], s2[200], t1 = 0, t2 = 0;          // assumption: at most 200 digits per number
    for (; a; a = a->next) s1[t1++] = a->val;
    for (; b; b = b->next) s2[t2++] = b->val;
    ListNode* res = nullptr;
    int carry = 0;
    while (t1 > 0 || t2 > 0 || carry) {
        int sum = carry;
        if (t1 > 0) sum += s1[--t1];
        if (t2 > 0) sum += s2[--t2];
        ListNode* n = new ListNode(sum % 10);
        n->next = res; res = n;
        carry = sum / 10;
    }
    return res;
}

int main() {
    show(addForward(build({7,2,4,3}), build({5,6,4})));   // 7 -> 8 -> 0 -> 7
}
```

**B7.** Walk the list. At each node with a child, splice the child list between `cur` and `cur->next`. Fix `prev` pointers on both ends and clear `child`. The walk then continues into the spliced nodes.

```cpp
struct DNode { int val; DNode *prev, *next, *child; };

DNode* flatten(DNode* head) {
    for (DNode* cur = head; cur; cur = cur->next) {
        if (cur->child) {
            DNode *nx = cur->next, *c = cur->child;
            cur->next = c; c->prev = cur; cur->child = nullptr;
            DNode* t = c;
            while (t->next) t = t->next;
            t->next = nx;
            if (nx) nx->prev = t;
        }
    }
    return head;
}

int main() {
    DNode a{1,0,0,0}, b{2,0,0,0}, c{3,0,0,0}, x{10,0,0,0}, y{11,0,0,0};
    a.next = &b; b.prev = &a; b.next = &c; c.prev = &b;
    b.child = &x; x.next = &y; y.prev = &x;
    for (DNode* p = flatten(&a); p; p = p->next) cout << p->val << ' ';   // 1 2 10 11 3
    cout << '\n';
}
```

**B8.** A hash map finds a node in O(1), and the doubly list moves it to the front in O(1) because removal needs `prev`. Sentinel head and tail nodes remove every edge case. If your lab forbids STL, replace the map with a linear search; it is O(n) but correct.

```cpp
class LRUCache {
    struct N { int k, v; N *prev, *next; };
    int cap;
    unordered_map<int, N*> mp;
    N *head, *tail;                                // sentinels
    void unlink(N* n) { n->prev->next = n->next; n->next->prev = n->prev; }
    void pushFront(N* n) {
        n->next = head->next; n->prev = head;
        head->next->prev = n; head->next = n;
    }
public:
    LRUCache(int c) : cap(c) {
        head = new N{0, 0, nullptr, nullptr};
        tail = new N{0, 0, nullptr, nullptr};
        head->next = tail; tail->prev = head;
    }
    int get(int k) {
        auto it = mp.find(k);
        if (it == mp.end()) return -1;
        N* n = it->second; unlink(n); pushFront(n);
        return n->v;
    }
    void put(int k, int v) {
        auto it = mp.find(k);
        if (it != mp.end()) { N* n = it->second; n->v = v; unlink(n); pushFront(n); return; }
        if ((int)mp.size() == cap) {
            N* lru = tail->prev; unlink(lru); mp.erase(lru->k); delete lru;
        }
        N* n = new N{k, v, nullptr, nullptr};
        pushFront(n); mp[k] = n;
    }
};

int main() {
    LRUCache c(2);
    c.put(1, 1); c.put(2, 2);
    cout << c.get(1) << ' ';      // 1
    c.put(3, 3);
    cout << c.get(2) << ' ';      // -1
    c.put(4, 4);
    cout << c.get(1) << ' ' << c.get(3) << ' ' << c.get(4) << '\n';   // -1 3 4
}
```

**B9.** Track `prev` so the eliminated node can be unlinked. The last remaining node is the one whose `next` is itself.

```cpp
struct CNode { int id; CNode* next; };

int josephus(int n, int k) {
    CNode *head = new CNode{1, nullptr}, *t = head;
    for (int i = 2; i <= n; i++) { t->next = new CNode{i, nullptr}; t = t->next; }
    t->next = head;                                // make it circular
    CNode *prev = t, *cur = head;
    while (cur->next != cur) {
        for (int s = 1; s < k; s++) { prev = cur; cur = cur->next; }
        cout << cur->id << ' ';
        prev->next = cur->next;
        delete cur;
        cur = prev->next;
    }
    int w = cur->id;
    delete cur;
    return w;
}

int main() {
    int w = josephus(5, 2);
    cout << "-> winner " << w << '\n';   // 2 4 1 5 -> winner 3
}
```

**B10.** Split at the middle with slow and fast pointers, sort each half recursively, then merge by relinking. Starting `fast` one step ahead of `slow` makes `slow` stop at the end of the first half for even lengths.

```cpp
ListNode* mergeL(ListNode* a, ListNode* b) {
    ListNode dummy(0), *t = &dummy;
    while (a && b) {
        if (a->val <= b->val) { t->next = a; a = a->next; }
        else { t->next = b; b = b->next; }
        t = t->next;
    }
    t->next = a ? a : b;
    return dummy.next;
}
ListNode* sortList(ListNode* h) {
    if (!h || !h->next) return h;
    ListNode *slow = h, *fast = h->next;
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    ListNode* mid = slow->next;
    slow->next = nullptr;
    return mergeL(sortList(h), sortList(mid));
}

int main() {
    show(sortList(build({4,2,1,3})));   // 1 -> 2 -> 3 -> 4
}
```

## Part C: Stack and Queue Using Arrays

No past paper asks for this directly, so these follow the standard LeetCode design problems. Use raw arrays with `top`, `front` and `rear` indexes, not `std::stack` or `std::queue`.

### Questions

**C1 (LeetCode 155).** Design a stack with `push`, `pop`, `top` and `getMin` all in O(1), with overflow and underflow checks.

**C2 (LeetCode 1381).** Design a stack with a fixed capacity and `increment(k, val)`, which adds `val` to the bottom `k` elements. All operations must be O(1).

**C3 (LeetCode 622).** Implement a circular queue on a fixed array. Explain why a linear queue wastes space and why using only `front` and `rear` makes full and empty look the same.

**C4 (LeetCode 232).** Implement a queue using two array stacks. Why is `pop` amortized O(1)?

**C5 (LeetCode 225).** Implement a stack using one array-based queue only.

**C6 (exam classic).** Convert an infix expression with `+ - * / ^` and brackets to postfix with an array stack. `^` is right-associative. Then evaluate the postfix result with a second array stack. Operands are single digits.

**C7 (LeetCode 739).** For each day, find how many days until a warmer temperature, or 0. Do it in O(n) with a monotonic stack.

**C8 (LeetCode 84, stretch).** Find the largest rectangle in a histogram of bar heights.

**C9 (LeetCode 735, stretch).** Positive asteroids move right, negative move left, and the sign is the direction. When two meet, the smaller (by absolute size) explodes, and equal sizes both explode. Return the survivors.

**C10 (LeetCode 239, stretch).** Return the maximum of every sliding window of size `k`, using an array-based deque of indices.

### Solutions

**C1.** Keep a second array where `m[i]` is the minimum of everything from the bottom up to position `i`. Popping just lowers `top`, so the minimum is always `m[top]`.

```cpp
class MinStack {
    int a[1000], m[1000], top = -1;
public:
    void push(int x) {
        if (top == 999) { cout << "overflow\n"; return; }
        top++;
        a[top] = x;
        m[top] = (top == 0) ? x : min(x, m[top - 1]);
    }
    void pop() {
        if (top == -1) { cout << "underflow\n"; return; }
        top--;
    }
    int peek() const { return a[top]; }
    int getMin() const { return m[top]; }
    bool empty() const { return top == -1; }
};

int main() {
    MinStack s;
    s.push(-2); s.push(0); s.push(-3);
    cout << s.getMin() << ' ';   // -3
    s.pop();
    cout << s.peek() << ' ' << s.getMin() << '\n';   // 0 -2
}
```

**C2.** The trick is lazy increments. Store the pending increment at position `k-1`. When popping, add it to the returned value and pass it down to the element below.

```cpp
class CustomStack {
    int *a, *inc, top, cap;
public:
    CustomStack(int c) : top(-1), cap(c) { a = new int[c]; inc = new int[c](); }
    ~CustomStack() { delete[] a; delete[] inc; }
    CustomStack(const CustomStack&) = delete;
    CustomStack& operator=(const CustomStack&) = delete;
    void push(int x) { if (top + 1 < cap) { a[++top] = x; inc[top] = 0; } }
    int pop() {
        if (top < 0) return -1;
        int v = a[top] + inc[top];
        if (top > 0) inc[top - 1] += inc[top];
        inc[top] = 0;
        top--;
        return v;
    }
    void increment(int k, int val) {
        int i = min(k, top + 1) - 1;
        if (i >= 0) inc[i] += val;
    }
};

int main() {
    CustomStack s(3);
    s.push(1); s.push(2);
    cout << s.pop() << ' ';        // 2
    s.push(2); s.push(3); s.push(4);   // 4 is rejected, capacity 3
    s.increment(5, 100); s.increment(2, 100);
    cout << s.pop() << ' ' << s.pop() << ' ' << s.pop() << ' ' << s.pop() << '\n';   // 103 202 201 -1
}
```

**C3.** A linear queue moves `front` forward on dequeue but never reuses the freed slots, so it reports full while empty slots exist at the front. With only `front` and `rear` on a circular array, `front == rear` can mean empty or full, so either waste one slot or keep a count. A count is used here.

```cpp
class MyCircularQueue {
    int *a, cap, front, cnt;
public:
    MyCircularQueue(int k) : cap(k), front(0), cnt(0) { a = new int[k]; }
    ~MyCircularQueue() { delete[] a; }
    MyCircularQueue(const MyCircularQueue&) = delete;
    MyCircularQueue& operator=(const MyCircularQueue&) = delete;
    bool enQueue(int v) {
        if (cnt == cap) return false;
        a[(front + cnt) % cap] = v; cnt++;
        return true;
    }
    bool deQueue() {
        if (!cnt) return false;
        front = (front + 1) % cap; cnt--;
        return true;
    }
    int Front() const { return cnt ? a[front] : -1; }
    int Rear() const { return cnt ? a[(front + cnt - 1) % cap] : -1; }
    bool isEmpty() const { return cnt == 0; }
    bool isFull() const { return cnt == cap; }
};

int main() {
    MyCircularQueue q(3);
    cout << q.enQueue(1) << q.enQueue(2) << q.enQueue(3) << q.enQueue(4) << ' ';   // 1110
    cout << q.Rear() << ' ' << q.isFull() << ' ';                                   // 3 1
    q.deQueue();
    cout << q.enQueue(4) << ' ' << q.Rear() << '\n';                                // 1 4
}
```

**C4.** Push goes onto `in`. For `pop` or `peek`, if `out` is empty, move everything from `in` to `out`, which reverses the order. Each element moves at most once, so n operations cost O(n) in total, which is O(1) amortized.

```cpp
class MyQueue {
    int in[1000], out[1000], ti = 0, to = 0;
    void shift() { if (to == 0) while (ti > 0) out[to++] = in[--ti]; }
public:
    void push(int x) { in[ti++] = x; }
    int pop() { shift(); return out[--to]; }
    int peek() { shift(); return out[to - 1]; }
    bool empty() const { return ti == 0 && to == 0; }
};

int main() {
    MyQueue q;
    q.push(1); q.push(2);
    cout << q.peek() << ' ' << q.pop() << ' ';   // 1 1
    q.push(3);
    cout << q.pop() << ' ' << q.pop() << ' ' << q.empty() << '\n';   // 2 3 1
}
```

**C5.** After pushing the new element to the rear, rotate the previous `n-1` elements behind it. The newest element is now at the front, so `top` is just the front.

```cpp
class MyStack {
    static const int CAP = 1000;
    int q[CAP], f = 0, r = 0, n = 0;
    void enq(int x) { q[r] = x; r = (r + 1) % CAP; n++; }
    int deq() { int v = q[f]; f = (f + 1) % CAP; n--; return v; }
public:
    void push(int x) { enq(x); for (int i = 0; i < n - 1; i++) enq(deq()); }
    int pop() { return deq(); }
    int top() const { return q[f]; }
    bool empty() const { return n == 0; }
};

int main() {
    MyStack s;
    s.push(1); s.push(2); s.push(3);
    cout << s.top() << ' ' << s.pop() << ' ' << s.pop() << ' ' << s.empty() << '\n';   // 3 3 2 0
}
```

**C6.** Rule for a new operator `c`: pop while the stack top has higher precedence, or equal precedence and `c` is left-associative. `^` is right-associative, so it does not pop equal ones. Closing bracket pops until the opening bracket.

```cpp
int prec(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}
string toPostfix(const string& s) {
    char st[200]; int top = -1;
    string out;
    for (char c : s) {
        if (isalnum((unsigned char)c)) out += c;
        else if (c == '(') st[++top] = c;
        else if (c == ')') { while (top >= 0 && st[top] != '(') out += st[top--]; top--; }
        else if (c != ' ') {
            while (top >= 0 && st[top] != '(' &&
                   (prec(st[top]) > prec(c) || (prec(st[top]) == prec(c) && c != '^')))
                out += st[top--];
            st[++top] = c;
        }
    }
    while (top >= 0) out += st[top--];
    return out;
}
int evalPostfix(const string& p) {
    int st[200], top = -1;
    for (char c : p) {
        if (isdigit((unsigned char)c)) st[++top] = c - '0';
        else {
            int b = st[top--], a = st[top--];
            switch (c) {
                case '+': st[++top] = a + b; break;
                case '-': st[++top] = a - b; break;
                case '*': st[++top] = a * b; break;
                case '/': st[++top] = a / b; break;
                case '^': st[++top] = (int)pow(a, b); break;
            }
        }
    }
    return st[top];
}

int main() {
    string p = toPostfix("2+3*(4-1)^2");
    cout << p << ' ' << evalPostfix(p) << '\n';         // 2341-2^*+ 29
    cout << toPostfix("2^3^2") << '\n';                  // 232^^
}
```

**C7.** The stack holds indices of days still waiting for a warmer day, with temperatures decreasing from bottom to top. A warmer day resolves everything colder on top of the stack. Each index is pushed and popped once, so it is O(n).

```cpp
vector<int> dailyTemperatures(const vector<int>& t) {
    int n = t.size();
    vector<int> ans(n, 0), st(n);
    int top = -1;
    for (int i = 0; i < n; i++) {
        while (top >= 0 && t[st[top]] < t[i]) { int j = st[top--]; ans[j] = i - j; }
        st[++top] = i;
    }
    return ans;
}

int main() {
    for (int x : dailyTemperatures({73,74,75,71,69,72,76,73})) cout << x << ' ';   // 1 1 4 2 1 1 0 0
    cout << '\n';
}
```

**C8.** A bar's rectangle extends left and right until a shorter bar. A stack of increasing heights finds both boundaries: when a shorter bar arrives, pop and compute the area of the popped bar with the new top as the left boundary. The appended 0 flushes everything at the end.

```cpp
int largestRect(vector<int> h) {
    h.push_back(0);
    vector<int> st(h.size());
    int top = -1, best = 0;
    for (int i = 0; i < (int)h.size(); i++) {
        while (top >= 0 && h[st[top]] >= h[i]) {
            int ht = h[st[top--]];
            int left = (top >= 0) ? st[top] : -1;
            best = max(best, ht * (i - left - 1));
        }
        st[++top] = i;
    }
    return best;
}

int main() {
    cout << largestRect({2,1,5,6,2,3}) << ' ' << largestRect({2,4}) << '\n';   // 10 4
}
```

**C9.** Collisions only happen when the stack top moves right and the new asteroid moves left. Loop while the new asteroid is still alive and a collision is possible.

```cpp
vector<int> asteroidCollision(const vector<int>& a) {
    vector<int> st(a.size());
    int top = -1;
    for (int x : a) {
        bool alive = true;
        while (alive && x < 0 && top >= 0 && st[top] > 0) {
            if (st[top] < -x) top--;                       // top explodes, x continues
            else if (st[top] == -x) { top--; alive = false; }   // both explode
            else alive = false;                            // x explodes
        }
        if (alive) st[++top] = x;
    }
    return vector<int>(st.begin(), st.begin() + top + 1);
}

int main() {
    for (int x : asteroidCollision({5, 10, -5})) cout << x << ' ';      // 5 10
    cout << '\n';
    for (int x : asteroidCollision({10, 2, -5})) cout << x << ' ';      // 10
    cout << '\n';
}
```

**C10.** The deque holds indices whose values decrease from front to back. The front is the window maximum. Drop the front if it left the window, and drop smaller values from the back before inserting, because they can never be a maximum again.

```cpp
vector<int> maxSliding(const vector<int>& a, int k) {
    int n = a.size();
    vector<int> dq(n), res;
    int f = 0, r = 0;                                      // deque is dq[f..r-1]
    for (int i = 0; i < n; i++) {
        if (r > f && dq[f] <= i - k) f++;
        while (r > f && a[dq[r - 1]] <= a[i]) r--;
        dq[r++] = i;
        if (i >= k - 1) res.push_back(a[dq[f]]);
    }
    return res;
}

int main() {
    for (int x : maxSliding({1,3,-1,-3,5,3,6,7}, 3)) cout << x << ' ';   // 3 3 5 5 6 7
    cout << '\n';
}
```

## Part D: Pointers, Jagged Arrays and OOP

D4 is rebuilt from your Shift II-A paper (the card game). The others cover what instructors usually test: output prediction, deep copy, inheritance and operator overloading.

### Questions

**D1 (jagged arrays).** Build Pascal's triangle with `n` rows as a jagged array, where row `i` has `i+1` columns, allocated with `new`. Print it, then free it. Write `int* flatten(int** a, int* len, int rows, int& total)` that copies all rows into one new array. Explain the difference from a 2D array.

**D2 (output prediction).** Predict the output of each snippet by hand before running it. Snippet 6 is the trap: what does `sizeof` give inside a function that receives an array?

```cpp
// 1
int a[]={10,20,30,40,50}; int*p=a+1;
cout<<*p++<<"\n"; cout<<*p<<"\n"; cout<<*(p+2)<<"\n"; cout<<p[-1]<<"\n";
// 2
int a[]={1,2,3,4,5}; int*p=a,*q=a+4;
cout<<q-p<<"\n"; *q-- = 9; cout<<*q<<" "<<a[4]<<"\n";
// 3
char s[]="DSA"; char*p=s; while(*p) p++;
cout<<(p-s)<<" "<<sizeof(s)<<"\n";
// 4
int x=5,y=7; int*p=&x; int**pp=&p; **pp=10; *pp=&y; **pp+=1;
cout<<x<<" "<<y<<" "<<*p<<"\n";
// 5
int m[2][3]={{1,2,3},{4,5,6}}; int*p=&m[0][0];
cout<<*(p+4)<<" "<<*(*(m+1)+1)<<" "<<sizeof(m)/sizeof(m[0])<<"\n";
// 6
void f(int a[]){ cout<<sizeof(a)/sizeof(a[0])<<" "; a[0]=99; }
int a[5]={1,2,3,4,5}; f(a); cout<<a[0]<<" "<<sizeof(a)/sizeof(a[0])<<"\n";
```

**D3 (rule of three).** Write a `Matrix` class on a jagged `int**` with a constructor, copy constructor, copy assignment, destructor, `operator*` and `operator<<`. Explain what breaks if you delete the copy constructor and still return a `Matrix` by value.

**D4 (past paper, Shift II-A).** Create a `Card` class (rank 2 to 14, suit `h d c s`). Generate 52 unique cards randomly. Two players get 5 cards each in separate linked lists. Players take turns placing cards, starting with Player 1. If the two cards have the same suit, the player with the higher rank places the next card. If not, both cards go to the hand of the player who placed first, and that player plays again. The first player to run out of cards wins.

**D5 (inheritance trace).** Predict the exact output, including constructor and destructor order. Explain what changes if `~A` is not virtual.

```cpp
class A{ public: A(){cout<<"A() ";} virtual ~A(){cout<<"~A ";}
         virtual void f(){cout<<"A::f ";} void g(){cout<<"A::g ";} };
class B:public A{ public: B(){cout<<"B() ";} ~B(){cout<<"~B ";}
         void f() override {cout<<"B::f ";} void g(){cout<<"B::g ";} };
int main(){ A*p=new B(); p->f(); p->g(); delete p; cout<<"\n";
            B b; A&r=b; r.f(); r.g(); cout<<"\n"; }
```

**D6 (operator overloading).** Write a `Poly` class on a dynamic array with `operator+`, `operator*` and `operator<<`. `(x + 1) * (x - 1)` should print `x^2 - 1`.

**D7 (templates and exceptions).** Write `template<class T> class Stack` backed by a dynamic array that doubles its capacity when full, and throws `underflow_error` on pop from empty.

**D8 (spot the bugs).** Find all five bugs in this class, then write the corrected version.

```cpp
class Buf{ int*d; int n;
public:
  Buf(int n):n(n){ d=new int[n]; }
  ~Buf(){ delete d; }
  Buf& operator=(const Buf&o){ delete[] d; n=o.n; d=new int[n];
                               for(int i=0;i<n;i++) d[i]=o.d[i]; return *this; }
  int& at(int i){ return d[i]; }
};
```

**D9 (triangular storage).** Store an `n x n` lower triangular matrix in a 1D array of `n(n+1)/2` ints. Write `get(i,j)`, `set(i,j,v)`, a `row(i)` that returns a pointer to the start of row `i`, and a multiply that returns another lower triangular matrix.

**D10 (pointer parameters).** Write `grow(int*& arr, int& cap)` to double a dynamic array, `rotateLeft(int* a, int n, int k)` using three reversals through pointers, and `int* findMax(int* b, int* e)` returning a pointer to the maximum in `[b, e)`.

### Solutions

**D1.** A 2D array `int a[3][3]` is one contiguous block with equal row lengths. A jagged array is an array of pointers, each row allocated separately with its own length, so rows can differ in size and sit anywhere in memory.

```cpp
int* flatten(int** a, int* len, int rows, int& total) {
    total = 0;
    for (int i = 0; i < rows; i++) total += len[i];
    int* out = new int[total];
    int k = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < len[i]; j++) out[k++] = a[i][j];
    return out;
}

int main() {
    int n = 5;
    int** p = new int*[n];
    int* len = new int[n];
    for (int i = 0; i < n; i++) {
        len[i] = i + 1;
        p[i] = new int[len[i]];
        p[i][0] = p[i][i] = 1;
        for (int j = 1; j < i; j++) p[i][j] = p[i - 1][j - 1] + p[i - 1][j];
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < len[i]; j++) cout << p[i][j] << ' ';
        cout << '\n';
    }
    int total;
    int* flat = flatten(p, len, n, total);
    for (int i = 0; i < total; i++) cout << flat[i] << ' ';
    cout << "(" << total << " values)\n";
    for (int i = 0; i < n; i++) delete[] p[i];
    delete[] p; delete[] len; delete[] flat;
}
```

**D2.** Check your hand answers against this program. It prints one line per snippet.

Expected: `20 30 50 20` (snippet 1, one per line), then `4` and `4 9` (snippet 2), `3` and `4` (snippet 3), `10 8 8` (snippet 4), `5 5 2` (snippet 5), `2 99 5` (snippet 6). Snippet 6 prints `2` on a 64-bit system, because `a` decays to a pointer (8 bytes) and `sizeof(a[0])` is 4. It would print 1 on a 32-bit system. \[Likely\]

```cpp
void f(int a[]) { cout << sizeof(a) / sizeof(a[0]) << " "; a[0] = 99; }

int main() {
    { int a[] = {10,20,30,40,50}; int* p = a + 1;
      cout << *p++ << "\n"; cout << *p << "\n"; cout << *(p + 2) << "\n"; cout << p[-1] << "\n"; }
    { int a[] = {1,2,3,4,5}; int *p = a, *q = a + 4;
      cout << q - p << "\n"; *q-- = 9; cout << *q << " " << a[4] << "\n"; }
    { char s[] = "DSA"; char* p = s; while (*p) p++;
      cout << (p - s) << " " << sizeof(s) << "\n"; }
    { int x = 5, y = 7; int* p = &x; int** pp = &p; **pp = 10; *pp = &y; **pp += 1;
      cout << x << " " << y << " " << *p << "\n"; }
    { int m[2][3] = {{1,2,3},{4,5,6}}; int* p = &m[0][0];
      cout << *(p + 4) << " " << *(*(m + 1) + 1) << " " << sizeof(m) / sizeof(m[0]) << "\n"; }
    { int a[5] = {1,2,3,4,5}; f(a); cout << a[0] << " " << sizeof(a) / sizeof(a[0]) << "\n"; }
}
```

**D3.** Without a copy constructor the compiler copies the `d` pointer only (shallow copy), so both matrices free the same rows and the program crashes at the second destructor. Returning by value from `operator*` is exactly when a copy can happen (unless the compiler elides it), so deleting the copy constructor makes the code fail to compile on older standards.

```cpp
class Matrix {
    int r, c; int** d;
    void alloc() { d = new int*[r]; for (int i = 0; i < r; i++) d[i] = new int[c](); }
    void freeAll() { for (int i = 0; i < r; i++) delete[] d[i]; delete[] d; }
public:
    Matrix(int rows, int cols) : r(rows), c(cols) { alloc(); }
    Matrix(const Matrix& o) : r(o.r), c(o.c) {
        alloc();
        for (int i = 0; i < r; i++) for (int j = 0; j < c; j++) d[i][j] = o.d[i][j];
    }
    Matrix& operator=(const Matrix& o) {
        if (this == &o) return *this;
        freeAll(); r = o.r; c = o.c; alloc();
        for (int i = 0; i < r; i++) for (int j = 0; j < c; j++) d[i][j] = o.d[i][j];
        return *this;
    }
    ~Matrix() { freeAll(); }
    int& at(int i, int j) { return d[i][j]; }
    Matrix operator*(const Matrix& o) const {
        if (c != o.r) throw invalid_argument("dimension mismatch");
        Matrix res(r, o.c);
        for (int i = 0; i < r; i++)
            for (int j = 0; j < o.c; j++)
                for (int k = 0; k < c; k++) res.d[i][j] += d[i][k] * o.d[k][j];
        return res;
    }
    friend ostream& operator<<(ostream& os, const Matrix& m) {
        for (int i = 0; i < m.r; i++) {
            for (int j = 0; j < m.c; j++) os << m.d[i][j] << ' ';
            os << '\n';
        }
        return os;
    }
};

int main() {
    Matrix a(2, 3), b(3, 2);
    int v = 1;
    for (int i = 0; i < 2; i++) for (int j = 0; j < 3; j++) a.at(i, j) = v++;
    v = 1;
    for (int i = 0; i < 3; i++) for (int j = 0; j < 2; j++) b.at(i, j) = v++;
    Matrix c = a * b;
    cout << c;       // 22 28 / 49 64
}
```

**D4.** Fisher-Yates shuffle of 52 indices guarantees unique cards with no checking. Rules I assumed because the paper is ambiguous: after resolving a round, if either hand is empty that player wins. If both are empty after a same-suit round, the player with the higher rank wins. The loop is capped at 1000 rounds because this game can cycle forever.

```cpp
class Card {
public:
    int rank; char suit;
    Card(int r = 2, char s = 'h') : rank(r), suit(s) {}
};
struct CNode { Card c; CNode* next; CNode(Card cd) : c(cd), next(nullptr) {} };

class Hand {
    CNode *head = nullptr, *tail = nullptr;
    int n = 0;
public:
    Hand() {}
    Hand(const Hand&) = delete;
    Hand& operator=(const Hand&) = delete;
    void add(Card c) {
        CNode* x = new CNode(c);
        if (!tail) head = tail = x; else { tail->next = x; tail = x; }
        n++;
    }
    Card play() {
        CNode* x = head;
        Card c = x->c;
        head = head->next;
        if (!head) tail = nullptr;
        delete x; n--;
        return c;
    }
    bool empty() const { return n == 0; }
    ~Hand() { while (head) play(); }
};

int main() {
    srand(time(0));
    Card deck[52];
    const char suits[4] = {'h', 'd', 'c', 's'};
    for (int i = 0; i < 52; i++) deck[i] = Card(2 + i % 13, suits[i / 13]);
    for (int i = 51; i > 0; i--) swap(deck[i], deck[rand() % (i + 1)]);   // Fisher-Yates

    Hand h[2];
    for (int i = 0; i < 5; i++) { h[0].add(deck[i]); h[1].add(deck[5 + i]); }

    int lead = 0, winner = -1;
    for (int round = 1; round <= 1000 && winner < 0; round++) {
        int foll = 1 - lead;
        Card a = h[lead].play(), b = h[foll].play();
        cout << "Round " << round << ": P" << lead + 1 << " " << a.rank << a.suit
             << " vs P" << foll + 1 << " " << b.rank << b.suit << '\n';
        if (a.suit == b.suit) {
            if (b.rank > a.rank) lead = foll;       // higher rank leads next, cards discarded
        } else {
            h[lead].add(a); h[lead].add(b);         // leader keeps both and leads again
        }
        bool e0 = h[0].empty(), e1 = h[1].empty();
        if (e0 && e1) winner = lead;
        else if (e0) winner = 0;
        else if (e1) winner = 1;
    }
    if (winner >= 0) cout << "Winner: Player " << winner + 1 << ", loser: Player " << 2 - winner << '\n';
    else cout << "Draw (round cap reached)\n";
}
```

**D5.** Expected output:

```
A() B() B::f A::g ~B ~A 
A() B() B::f A::g 
~B ~A 
```

`f` is virtual, so the call through `A*` and `A&` reaches `B::f`. `g` is not virtual, so the static type decides and you get `A::g`. Construction runs base then derived, destruction runs derived then base. The last line appears after the second newline because `b` is destroyed when `main` returns. If `~A` were not virtual, `delete p` through an `A*` would only run `~A`, skipping `~B`, which is undefined behaviour and leaks whatever `B` owns.

```cpp
class A { public: A() { cout << "A() "; } virtual ~A() { cout << "~A "; }
          virtual void f() { cout << "A::f "; } void g() { cout << "A::g "; } };
class B : public A { public: B() { cout << "B() "; } ~B() { cout << "~B "; }
          void f() override { cout << "B::f "; } void g() { cout << "B::g "; } };

int main() {
    A* p = new B(); p->f(); p->g(); delete p; cout << "\n";
    B b; A& r = b; r.f(); r.g(); cout << "\n";
}
```

**D6.** Coefficient `c[i]` belongs to `x^i`. The assignment operator uses copy-and-swap, which handles self-assignment and exceptions in one line.

```cpp
class Poly {
    int deg; int* c;
public:
    Poly(int d = 0) : deg(d) { c = new int[d + 1](); }
    Poly(const Poly& o) : deg(o.deg) { c = new int[deg + 1]; copy(o.c, o.c + deg + 1, c); }
    Poly& operator=(Poly o) { swap(deg, o.deg); swap(c, o.c); return *this; }
    ~Poly() { delete[] c; }
    int& operator[](int i) { return c[i]; }
    Poly operator+(const Poly& o) const {
        Poly r(max(deg, o.deg));
        for (int i = 0; i <= deg; i++) r.c[i] += c[i];
        for (int i = 0; i <= o.deg; i++) r.c[i] += o.c[i];
        return r;
    }
    Poly operator*(const Poly& o) const {
        Poly r(deg + o.deg);
        for (int i = 0; i <= deg; i++) for (int j = 0; j <= o.deg; j++) r.c[i + j] += c[i] * o.c[j];
        return r;
    }
    friend ostream& operator<<(ostream& os, const Poly& p) {
        bool first = true;
        for (int i = p.deg; i >= 0; i--) {
            if (!p.c[i]) continue;
            if (!first) os << (p.c[i] > 0 ? " + " : " - ");
            else if (p.c[i] < 0) os << "-";
            int a = abs(p.c[i]);
            if (a != 1 || i == 0) os << a;
            if (i > 0) os << "x";
            if (i > 1) os << "^" << i;
            first = false;
        }
        if (first) os << 0;
        return os;
    }
};

int main() {
    Poly a(1), b(1);
    a[1] = 1; a[0] = 1;       // x + 1
    b[1] = 1; b[0] = -1;      // x - 1
    cout << a * b << '\n';    // x^2 - 1
    cout << a + b << '\n';    // 2x
}
```

**D7.** `grow` allocates a new array, copies, frees the old one and updates `cap`. Copying is disabled because a shallow copy of `a` would double-free.

```cpp
template <class T>
class Stack {
    T* a; int top, cap;
    void grow() {
        T* b = new T[cap * 2];
        for (int i = 0; i <= top; i++) b[i] = a[i];
        delete[] a; a = b; cap *= 2;
    }
public:
    Stack(int c = 2) : top(-1), cap(c) { a = new T[c]; }
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    ~Stack() { delete[] a; }
    void push(const T& x) { if (top + 1 == cap) grow(); a[++top] = x; }
    T pop() { if (top < 0) throw underflow_error("stack empty"); return a[top--]; }
    T& peek() { if (top < 0) throw underflow_error("stack empty"); return a[top]; }
    bool empty() const { return top < 0; }
};

int main() {
    Stack<string> s;
    s.push("a"); s.push("b"); s.push("c");    // forces a grow from capacity 2
    cout << s.pop() << s.pop() << s.pop() << '\n';   // cba
    try { s.pop(); } catch (const underflow_error& e) { cout << "caught: " << e.what() << '\n'; }
}
```

**D8.** The five bugs: (1) no copy constructor, so copying `Buf` shares `d` and double-frees; (2) `delete d` on an array must be `delete[] d`; (3) `b = b` deletes `d` and then reads from the freed memory in `o.d`; (4) the array is uninitialised, so the contents are garbage; (5) `at` has no bounds check.

```cpp
class Buf {
    int* d; int n;
public:
    Buf(int sz) : n(sz) { d = new int[n](); }                  // fix 4: value-initialised
    Buf(const Buf& o) : n(o.n) {                                // fix 1
        d = new int[n];
        for (int i = 0; i < n; i++) d[i] = o.d[i];
    }
    ~Buf() { delete[] d; }                                      // fix 2
    Buf& operator=(const Buf& o) {
        if (this == &o) return *this;                           // fix 3
        int* nd = new int[o.n];
        for (int i = 0; i < o.n; i++) nd[i] = o.d[i];
        delete[] d; d = nd; n = o.n;
        return *this;
    }
    int& at(int i) {
        if (i < 0 || i >= n) throw out_of_range("Buf::at");     // fix 5
        return d[i];
    }
};

int main() {
    Buf a(3), b(3);
    a.at(0) = 7;
    b = a; b = b;
    Buf c(b);
    cout << c.at(0) << '\n';   // 7
    try { c.at(3); } catch (const out_of_range&) { cout << "out of range\n"; }
}
```

**D9.** Row `i` starts after `1 + 2 + ... + i = i(i+1)/2` earlier elements, so `(i, j)` with `j <= i` lives at index `i(i+1)/2 + j`. Entries above the diagonal are 0 and never stored. In the product, `C[i][j]` only sums `k` from `j` to `i`, because the other terms multiply a zero.

```cpp
class LowerTri {
    int n; int* a;
public:
    LowerTri(int sz) : n(sz) { a = new int[n * (n + 1) / 2](); }
    ~LowerTri() { delete[] a; }
    LowerTri(const LowerTri&) = delete;
    LowerTri& operator=(const LowerTri&) = delete;
    int* row(int i) { return a + i * (i + 1) / 2; }
    void set(int i, int j, int v) { if (j <= i) row(i)[j] = v; }
    int get(int i, int j) const { return j <= i ? a[i * (i + 1) / 2 + j] : 0; }
    LowerTri* mul(const LowerTri& o) const {
        LowerTri* r = new LowerTri(n);
        for (int i = 0; i < n; i++)
            for (int j = 0; j <= i; j++) {
                int s = 0;
                for (int k = j; k <= i; k++) s += get(i, k) * o.get(k, j);
                r->set(i, j, s);
            }
        return r;
    }
    void print() const {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) cout << get(i, j) << ' ';
            cout << '\n';
        }
    }
};

int main() {
    LowerTri a(3), b(3);
    int v = 1;
    for (int i = 0; i < 3; i++) for (int j = 0; j <= i; j++) { a.set(i, j, v); b.set(i, j, v); v++; }
    LowerTri* c = a.mul(b);
    c->print();     // 1 0 0 / 8 9 0 / 38 45 36
    delete c;
}
```

**D10.** `int*& arr` is a reference to the caller's pointer, so reassigning `arr` inside `grow` changes the caller's pointer. With plain `int* arr` you would only change a local copy. Rotating left by `k` is: reverse the first `k`, reverse the rest, reverse everything.

```cpp
void grow(int*& arr, int& cap) {
    int* b = new int[cap * 2];
    for (int i = 0; i < cap; i++) b[i] = arr[i];
    delete[] arr;
    arr = b;
    cap *= 2;
}
void rev(int* b, int* e) { while (b < e) { swap(*b, *e); b++; e--; } }   // e is inclusive
void rotateLeft(int* a, int n, int k) {
    if (n <= 0) return;
    k %= n;
    if (k == 0) return;
    rev(a, a + k - 1);
    rev(a + k, a + n - 1);
    rev(a, a + n - 1);
}
int* findMax(int* b, int* e) {
    int* m = b;
    for (int* p = b + 1; p < e; p++) if (*p > *m) m = p;
    return m;
}

int main() {
    int cap = 2, n = 0;
    int* a = new int[cap];
    for (int i = 1; i <= 10; i++) { if (n == cap) grow(a, cap); a[n++] = i; }
    rotateLeft(a, n, 3);
    for (int i = 0; i < n; i++) cout << a[i] << ' ';          // 4 5 6 7 8 9 10 1 2 3
    cout << "| max at index " << findMax(a, a + n) - a << '\n';   // 6
    delete[] a;
}
```