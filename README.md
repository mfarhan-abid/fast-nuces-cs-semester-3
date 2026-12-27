# FAST-NUCES CS Semester 3: study guide

Notes, working code and exam practice for the third semester of BS Computer Science at FAST-NUCES Karachi. I made these while taking the courses in Fall 2026, and I'm sharing them so your semester is easier.

**[Read it as a website](https://mfarhan-abid.github.io/fast-nuces-cs-semester-3/)**

If this helps you, a star helps other students find it.

## Start here

| I want to... | Go to |
|---|---|
| Learn a topic from zero | [Course guides](#courses), then the topic finder on each course page |
| Know what to study first for an exam | [What past exams focused on](#what-past-exams-focused-on) |
| Practise questions with answers | [Practice sets](#practice-sets) |
| Run working C++ code | [Data structures programs](data-structures-and-algorithms/programs/) |
| Prepare with only a few days left | [Short on time](#short-on-time) |
| Find past papers and slides | [Other useful repositories](#other-useful-repositories) |

## Courses

| Course | Short name | What is inside |
|---|---|---|
| [Data Structures and Algorithms](data-structures-and-algorithms/) | DSA | C++ programs, lab solutions, lab final guides, practice workbook |
| [Computer Organization and Assembly Language](computer-organization-and-assembly/) | COAL | MASM and Irvine32 notes, lab guides, final prep workbooks |
| [Discrete Structures](discrete-structures/) | Discrete | 14 topic guides and 6 practice packs |
| [Linear Algebra](linear-algebra/) | LA | 13 short notes with worked examples |

## What past exams focused on

These numbers come from the past papers I studied while writing the notes. Your paper can be different, so check your own course outline first.

**Discrete Structures** (three finals: Fall 2023, Spring 2023 and Spring 2024)

| Topic | Share of marks | Guide |
|---|---:|---|
| Number theory | about 18% | [Part 1](discrete-structures/notes/06-number-theory-1.md), [Part 2](discrete-structures/notes/07-number-theory-2.md) |
| Logic | about 15% | [Logic](discrete-structures/notes/01-logic.md) |
| Graphs | about 14% | [Graphs](discrete-structures/notes/13-graphs.md) |
| Trees | about 13% | [Trees](discrete-structures/notes/14-trees.md) |
| Counting and pigeonhole | about 10% | [Counting](discrete-structures/notes/09-counting-and-pigeonhole.md) |
| Proofs | about 8% | [Proofs](discrete-structures/notes/02-proofs.md) |

The [Discrete page](discrete-structures/) lists the rest.

**Data Structures lab final** (five Fall 2024 papers, all with the same shape)

| Question | Marks | Topic | Guide |
|---|---:|---|---|
| 1 | 20 | Heaps | [Heaps](data-structures-and-algorithms/notes/lab-final-heaps.pdf) |
| 2 | 40 | BST or AVL tree | [AVL trees](data-structures-and-algorithms/notes/lab-final-avl-trees.pdf) |
| 3 | 40 | Hashing and a named sort | [Hashing](data-structures-and-algorithms/notes/hashing-annotated.cpp), [Sorting](data-structures-and-algorithms/notes/lab-final-sorting-and-searching.pdf) |

**COAL lab final** (two Fall 2024 papers): Labs 8 to 11 carried the questions. Start with [Lab 10](computer-organization-and-assembly/labs/lab-10-advanced-procedures.pdf) and [Lab 11](computer-organization-and-assembly/labs/lab-11-strings-arrays-sort-and-search.pdf), because they had the 15-mark questions.

## Practice sets

| Course | Practice |
|---|---|
| DSA | [40-question workbook](data-structures-and-algorithms/exam-prep/practice-workbook.md), [questions with solutions](data-structures-and-algorithms/exam-prep/practice-questions-with-solutions.pdf), [graph practice](data-structures-and-algorithms/programs/graphs/graphs-practice.cpp) |
| COAL | [40 questions](https://mfarhan-abid.github.io/fast-nuces-cs-semester-3/computer-organization-and-assembly/exam-prep/40-practice-questions-with-solutions.html), [lab final practice](computer-organization-and-assembly/exam-prep/lab-final-practice-questions.pdf), [Lab 11 workbook](computer-organization-and-assembly/exam-prep/lab-11-practice-workbook.pdf) |
| Discrete | [Logic and proofs](discrete-structures/practice-packs/1-logic-and-proofs.pdf), [graphs and trees](discrete-structures/practice-packs/2-graphs-and-trees.pdf), [counting](discrete-structures/practice-packs/3-counting.pdf), [mixed revision](discrete-structures/practice-packs/6-mixed-revision.md) |

## Short on time

A simple order that works for any of these courses:

1. **Pick topics by marks.** Use the tables above and your own course outline.
2. **Read one guide, then close it.** Write the main idea or code from memory.
3. **Do questions before reading the answers.** Mark what you got wrong.
4. **Spend the last day on those mistakes,** not on new topics.

For COAL there is a ready-made plan: [day 1](computer-organization-and-assembly/exam-prep/final-prep-1-stack-and-procedures.pdf), [day 2](computer-organization-and-assembly/exam-prep/final-prep-2-arithmetic-recursion-and-strings.pdf) and [day 3](computer-organization-and-assembly/exam-prep/final-prep-3-revision-and-mock-exam.pdf).

## Free tools and books

| For | Resource |
|---|---|
| DSA | [VisuAlgo](https://visualgo.net/en) and [USFCA visualizations](https://www.cs.usfca.edu/~galles/visualization/Algorithms.html) animate each structure |
| DSA | [Recursion visualizer](https://recursion.vercel.app/) draws the call tree |
| C++ | [LearnCpp](https://www.learncpp.com/) for the language, [Python Tutor](https://pythontutor.com/cpp.html) to step through code |
| COAL | [Kip Irvine's site](http://asmirvine.com/) for Irvine32 setup, [x86 reference](https://www.felixcloutier.com/x86/) for every instruction |
| Discrete | [Discrete Mathematics: An Open Introduction](https://discrete.openmathbooks.org/dmoi4.html), a free book |
| LA | [3Blue1Brown](https://www.3blue1brown.com/topics/linear-algebra) for intuition, [Interactive Linear Algebra](https://textbooks.math.gatech.edu/ila/) for a free book |

## Other useful repositories

- [FAST-KHI-Semester-3](https://github.com/FAST-NUCES-Hub/FAST-KHI-Semester-3) by FAST-NUCES-Hub is a large archive of past papers, slides and lab tasks. The idea of organising this page as a semester guide came from there.
- [ChronoDB](https://github.com/mfarhan-abid/chronodb) shows AVL trees and hash tables from this semester in a real project.
- [Stack Smash Lab](https://github.com/mfarhan-abid/stack-smash-lab) shows the COAL stack chapter as a security simulator.

## Opening the files

The [website](https://mfarhan-abid.github.io/fast-nuces-cs-semester-3/) is the easiest way to read the notes, especially on a phone. Links to code open on GitHub. Files ending in `.asm.txt` are assembly programs: copy the code into your Visual Studio project.

## About this material

- These are student notes and solutions, not official course material. Check anything important against your textbook or instructor.
- Many of the study guides were prepared with the help of AI tools.
- Some assembly code is marked UNVERIFIED because it was traced by hand. Run it before you rely on it.
- Textbooks, lecture slides, lab manuals, full exam papers and graded assignment solutions are not included. Some guides discuss past exam questions.
- Please use the solutions to learn, and follow your own course's rules on academic honesty.

## Help improve it

Found a mistake or want a topic added? [Open an issue](https://github.com/mfarhan-abid/fast-nuces-cs-semester-3/issues/new) or read [how to contribute](CONTRIBUTING.md).

Made by **[Farhan Abid](https://github.com/mfarhan-abid)**, CS student at FAST-NUCES Karachi.
