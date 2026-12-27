# Data Structures and Algorithms

C++ implementations of sorting, linked lists, stacks, queues, trees, heaps, hashing and graphs, with lab solutions.

Compile any program with `g++ -std=c++17 file.cpp -o program`.

Related project: [ChronoDB](https://github.com/mfarhan-abid/chronodb), a time-travel key-value store built on a persistent AVL tree.

## Topic finder

| Topic | Learn | Code |
|---|---|---|
| Sorting and searching | [Explained](https://mfarhan-abid.github.io/fast-nuces-cs-semester-3/data-structures-and-algorithms/notes/sorting-algorithms-explained.html), [lab final guide](notes/lab-final-sorting-and-searching.pdf) | [Merge](programs/sorting/merge-sort.cpp), [quick](programs/sorting/quick-sort.cpp), [radix](programs/sorting/radix-sort.cpp), [shell](programs/sorting/shell-sort.cpp) |
| Linked lists | [Guide](notes/lab-final-linked-lists.pdf) | [Singly](programs/linked-lists/linked-list.cpp), [doubly](programs/linked-lists/doubly-linked-list.cpp), [circular](programs/linked-lists/circular-linked-list.cpp) |
| Stacks | [Guide](notes/lab-final-stacks.pdf) | [Array](programs/stacks-and-queues/stack-using-array.cpp), [linked list](programs/stacks-and-queues/stack-using-linked-list.cpp) |
| Queues | [Guide](notes/lab-final-queues.pdf) | [Array](programs/stacks-and-queues/queue-using-array.cpp), [linked list](programs/stacks-and-queues/queue-using-linked-list.cpp), [circular](programs/stacks-and-queues/circular-queues.cpp) |
| Recursion and backtracking | [Lab 6](labs/lab-06/) | [Grid paths](programs/recursion/recursive-path-finding-in-grid.cpp), [largest forest](programs/recursion/largest-forest.cpp) |
| Binary search trees | [BST operations](exam-prep/binary-search-tree-operations.cpp) | [BST](programs/trees/binary-search-tree.cpp) |
| AVL trees | [Guide](notes/lab-final-avl-trees.pdf) | [AVL tree](exam-prep/avl-tree.cpp) |
| Heaps | [Full guide](notes/heaps-guide.pdf), [lab final guide](notes/lab-final-heaps.pdf) | [BST to heap](programs/heaps-and-hashing/bst-to-heap-conversion.cpp) |
| Hashing | [Annotated code](notes/hashing-annotated.cpp) | [Chaining](exam-prep/hashing-with-chaining.cpp), [open addressing](exam-prep/hashing-with-open-addressing.cpp) |
| Graphs | [Traces](programs/graphs/graphs-traces.cpp) | [Basics](programs/graphs/graphs-basic.cpp), [advanced](programs/graphs/graphs-advanced.cpp), [Dijkstra](programs/graphs/dijkstra-pq.cpp) |

## Labs

| Lab | Topic |
|---|---|
| [Lab 2](labs/lab-02/) | Dynamic and jagged arrays |
| [Lab 3](labs/lab-03/) | Basic sorting and searching |
| [Lab 4](labs/lab-04/) | Linked lists |
| [Lab 5](labs/lab-05/) | Stacks, queues and expression conversion |
| [Lab 6](labs/lab-06/) | Recursion, rat in a maze and N-Queens |
| [Lab 7](labs/lab-07/) | Radix, merge and quick sort |

**Before the lab final,** read the [revision guide](exam-prep/lab-final-revision-guide.pdf). All five Fall 2024 papers used the same three questions: heaps (20 marks), BST or AVL (40), and hashing with a named sort (40).

## All files

<!-- contents:start -->
### Exam prep

- [Avl tree](exam-prep/avl-tree.cpp)
- [Binary search tree operations](exam-prep/binary-search-tree-operations.cpp)
- [Hash functions](exam-prep/hash-functions.cpp)
- [Hashing with chaining](exam-prep/hashing-with-chaining.cpp)
- [Hashing with open addressing](exam-prep/hashing-with-open-addressing.cpp)
- [Lab final revision guide](exam-prep/lab-final-revision-guide.pdf)
- [Practice questions with solutions](exam-prep/practice-questions-with-solutions.pdf)
- [Practice workbook full](https://mfarhan-abid.github.io/fast-nuces-cs-semester-3/data-structures-and-algorithms/exam-prep/practice-workbook-full.html)
- [Practice workbook](exam-prep/practice-workbook.md)
- [Records with quick sort](exam-prep/records-with-quick-sort.cpp)
- [Words with merge sort](exam-prep/words-with-merge-sort.cpp)

### Labs / lab 02

- [Q1](labs/lab-02/q1.cpp)
- [Q2](labs/lab-02/q2.cpp)
- [Q3](labs/lab-02/q3.cpp)

### Labs / lab 03

- [Q1](labs/lab-03/q1.cpp)
- [Q2](labs/lab-03/q2.cpp)
- [Q3](labs/lab-03/q3.cpp)
- [Q4](labs/lab-03/q4.cpp)

### Labs / lab 04

- [Q1](labs/lab-04/q1.cpp)
- [Q2](labs/lab-04/q2.cpp)
- [Q3](labs/lab-04/q3.cpp)

### Labs / lab 05

- [Q1](labs/lab-05/q1.cpp)
- [Q2](labs/lab-05/q2.cpp)
- [Q3](labs/lab-05/q3.cpp)
- [Q4](labs/lab-05/q4.cpp)
- [Q5](labs/lab-05/q5.cpp)

### Labs / lab 06

- [Q1](labs/lab-06/q1.cpp)
- [Q2](labs/lab-06/q2.cpp)
- [Q3](labs/lab-06/q3.cpp)

### Labs / lab 07

- [Q1](labs/lab-07/q1.cpp)
- [Q2](labs/lab-07/q2.cpp)
- [Q3](labs/lab-07/q3.cpp)
- [Q4](labs/lab-07/q4.cpp)

### Notes

- [Hashing annotated](notes/hashing-annotated.cpp)
- [Heaps guide](notes/heaps-guide.pdf)
- [Lab final avl trees](notes/lab-final-avl-trees.pdf)
- [Lab final heaps](notes/lab-final-heaps.pdf)
- [Lab final linked lists](notes/lab-final-linked-lists.pdf)
- [Lab final queues](notes/lab-final-queues.pdf)
- [Lab final sorting and searching](notes/lab-final-sorting-and-searching.pdf)
- [Lab final stacks](notes/lab-final-stacks.pdf)
- [Sorting algorithms explained](https://mfarhan-abid.github.io/fast-nuces-cs-semester-3/data-structures-and-algorithms/notes/sorting-algorithms-explained.html)

### Programs / graphs

- [Algo only traces](programs/graphs/algo-only-traces.cpp)
- [Algo practice](programs/graphs/algo-practice.cpp)
- [Dijkstra pq](programs/graphs/dijkstra-pq.cpp)
- [Graph classes](programs/graphs/graph-classes.cpp)
- [Graphs advanced](programs/graphs/graphs-advanced.cpp)
- [Graphs basic](programs/graphs/graphs-basic.cpp)
- [Graphs output predict](programs/graphs/graphs-output-predict.cpp)
- [Graphs practice traces](programs/graphs/graphs-practice-traces.cpp)
- [Graphs practice](programs/graphs/graphs-practice.cpp)
- [Graphs scenarios](programs/graphs/graphs-scenarios.cpp)
- [Graphs traces](programs/graphs/graphs-traces.cpp)

### Programs / heaps and hashing

- [Bst to heap conversion](programs/heaps-and-hashing/bst-to-heap-conversion.cpp)
- [Hashing](programs/heaps-and-hashing/hashing.cpp)

### Programs / linked lists

- [Circular linked list](programs/linked-lists/circular-linked-list.cpp)
- [Doubly linked list](programs/linked-lists/doubly-linked-list.cpp)
- [Linked list](programs/linked-lists/linked-list.cpp)

### Programs / recursion

- [Largest forest](programs/recursion/largest-forest.cpp)
- [Recursive path finding in grid](programs/recursion/recursive-path-finding-in-grid.cpp)

### Programs / sorting

- [Insertion sort](programs/sorting/insertion-sort.cpp)
- [Merge sort](programs/sorting/merge-sort.cpp)
- [Optimised bubble sort](programs/sorting/optimised-bubble-sort.cpp)
- [Quick sort](programs/sorting/quick-sort.cpp)
- [Radix sort](programs/sorting/radix-sort.cpp)
- [Selection sort](programs/sorting/selection-sort.cpp)
- [Shell sort](programs/sorting/shell-sort.cpp)

### Programs / stacks and queues

- [Circular queues](programs/stacks-and-queues/circular-queues.cpp)
- [Queue using array](programs/stacks-and-queues/queue-using-array.cpp)
- [Queue using linked list](programs/stacks-and-queues/queue-using-linked-list.cpp)
- [Stack using array](programs/stacks-and-queues/stack-using-array.cpp)
- [Stack using linked list](programs/stacks-and-queues/stack-using-linked-list.cpp)

### Programs / trees

- [Binary search tree](programs/trees/binary-search-tree.cpp)
- [Simple binary tree](programs/trees/simple-binary-tree.cpp)
<!-- contents:end -->

[Back to all courses](../README.md)
