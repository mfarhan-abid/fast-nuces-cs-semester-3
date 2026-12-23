# 11 — Relations

**Weight in finals:** ≈ 4% (10 of 238 marks) in finals (F23 Q2(f), S23 Q2(b)(c), S24 Q2(g)), but **both Mid-2 papers open with a relation question** (M2S24 Q1(a)–(c) 6 marks, M2F24 Q1(a)(i)–(iv) 8 marks), so the instructor clearly likes it. Relations also feed Graphs (digraphs, adjacency matrices).
**Sources:** Week 08 Relations slides; Rosen 7e §9.1, §9.3, §9.5, §9.6; Assignment 2 Q4–Q13, Q15 (Final Solutions); Study Guide — Functions and Relations (24 p); past papers. Every property check below was run by a Python checker over all pairs.

**Notation (slides):** aRb means (a, b) ∈ R; R⁻¹ = inverse; **S∘R = R first, then S** (slides' definition and worked example; the slide's arrow picture labels it the other way — write your convention in the exam); M_R = zero-one matrix.

**Slide slips to know [Certain]:**
1. The "Divides" example slide says reflexivity and transitivity hold "but the relation is not transitive" — a typo for **not symmetric**.
2. The reflexive slide says any relation is vacuously reflexive "even A = ∅" — that is only true when A = ∅. For a non-empty A you must see every (a, a).

---

## Roadmap

| Part | Concept | Past-paper questions |
|---|---|---|
| 1 | Relations, domain and range, four representations (pairs, table, digraph, matrix) | M2S24 Q1(a), S23 Q2(b), M2F24 Q1(a)(i) |
| 2 | The six properties and how to test them | S24 Q2(g), M2F24 Q1(a)(ii) |
| 3 | Combining relations, inverse, composition | M2S24 Q1(c), A2 Q9 |
| 4 | Equivalence relations and classes | M2S24 Q1(b), M2F24 Q1(a)(iii), A2 Q12, Q15 |
| 5 | Partial orders (posets) | S23 Q2(c), M2F24 Q1(a)(iv), F23 Q2(f) |
| 6 | Traps, full-mark layout, mixed test, cheat sheet | all |

**What the instructor likes [Certain, from the papers]:** "a divides b on {1, …, 6}" (S24 Q2(g), M2F24 Q1(a) and A2 Q5 — three times!); read a digraph → pairs + matrix → equivalence or partial order (M2S24); a game relation ("rock beats scissors") as a matrix, then "is it a partial order? show all properties" (S23).

---

# PART 1 — What a relation is and how to show it

## 1.1 The idea
A function says "each input has exactly one output". A relation is **any set of connections**: a student can be linked to many courses, or to none. A relation is just a **list of ordered pairs**.

## 1.2 Definitions (Week 08 slides; Rosen §9.1)
- **Binary relation from A to B:** "a subset R ⊆ A × B." aRb ⇔ (a, b) ∈ R.
- **Relation on a set A:** a subset of A × A.
- **Domain** Dom(R) = {a | (a, b) ∈ R} (first elements used). **Range** Ran(R) = {b | (a, b) ∈ R} (second elements used).
- **Universal relation** = A × A; **empty relation** = ∅.
- **Number of relations on an n-set = 2^(n²)** (subsets of A × A, which has n² pairs). From an m-set to an n-set: 2^(mn).
- Every function is a relation, but a relation is a function only if each element of A appears **exactly once** as a first element.

## 1.3 Four ways to show the same relation
Take A = {1, 2, 3}, R = {(1, 1), (1, 2), (2, 3)}:
```
Pairs:  {(1,1), (1,2), (2,3)}

Table:  from │ related to          Matrix M_R (rows = from, cols = to, order 1,2,3)
        1    │ 1, 2                       1 2 3
        2    │ 3                       1 [1 1 0]
        3    │ —                       2 [0 0 1]
                                       3 [0 0 0]
Digraph:  ⟲1 ──► 2 ──► 3     (loop at 1 = the pair (1,1); arrow tail → head)
```
**Rule:** m_ij = 1 iff (aᵢ, bⱼ) ∈ R. Use the **same order** for rows and columns on a set.

## 1.4 Worked examples

**Example 1.1 (Week 08 slide)** A = {1, 2}, B = {1, 2, 3}, R = {(a, b) | a < b}. R = {(1, 2), (1, 3), (2, 3)}; Dom(R) = {1, 2}; Ran(R) = {2, 3}. 1R3 is **true**; 2R2 is **false** ((2, 2) ∉ R since 2 < 2 fails). *(The slide's printed answer "(2, 2) ∈ R so 2R2" contradicts its own list — trust the list.)*

**Example 1.2 (past paper, S23 Q2(b), 2 marks)** "Rock beats scissors, scissors beat paper, and paper beats rock. Construct the adjacency matrix that represents the 'beats' relation."
R = {(Rock, Scissors), (Scissors, Paper), (Paper, Rock)}. Order: Rock, Paper, Scissors.
```
              R  P  S
     Rock   [ 0  0  1 ]
     Paper  [ 1  0  0 ]
     Scissors[0  1  0 ]
```
(State the order you used — that is part of the answer.)

**Example 1.3 (past paper, M2S24 Q1(a), 2 marks)** "Let R ⊆ A × A, A = {a, b, c, d}, where R is represented by a directed graph in figure #1. Write the relation R in tabular form and using adjacency matrix."
Reading the figure (I checked the scan at high resolution): loops at a, b, c, d; arrows both ways between a and c; arrows both ways between a and d; nothing else.
```
from │ related to            a b c d
a    │ a, c, d            a [1 0 1 1]
b    │ b                  b [0 1 0 0]
c    │ a, c               c [1 0 1 0]
d    │ a, d               d [1 0 0 1]
```
R = {(a,a), (a,c), (a,d), (b,b), (c,a), (c,c), (d,a), (d,d)} — 8 pairs.

**Example 1.4 (past paper, M2F24 Q1(a)(i) and S24 Q2(g) first part = A2 Q5 = Rosen §9.1 Ex 2)** List the pairs of R = {(a, b) | a divides b} on {1, 2, 3, 4, 5, 6} and draw the graph.
R = {(1,1),(1,2),(1,3),(1,4),(1,5),(1,6),(2,2),(2,4),(2,6),(3,3),(3,6),(4,4),(5,5),(6,6)} — **14 pairs**.
Digraph: a loop at every vertex 1–6, plus arrows 1→2, 1→3, 1→4, 1→5, 1→6, 2→4, 2→6, 3→6.
```
            1 2 3 4 5 6
        1 [ 1 1 1 1 1 1 ]
        2 [ 0 1 0 1 0 1 ]
        3 [ 0 0 1 0 0 1 ]
        4 [ 0 0 0 1 0 0 ]
        5 [ 0 0 0 0 1 0 ]
        6 [ 0 0 0 0 0 1 ]
```

## 1.5 Practice — Part 1
1. **Definition:** Define a binary relation from A to B. Define its domain and range.
2. **Justify (T/F):** "Every relation from A to B is a function." Reason?
3. (A2 Q4 = Rosen §9.1 Ex 1) A = {0, 1, 2, 3, 4}, B = {0, 1, 2, 3}. List R if (a) a = b (b) a + b = 4 (c) a > b (f) lcm(a, b) = 2.
4. (Rosen §9.3 Ex 1(b)(d)) Matrices on {1, 2, 3} for (b) {(1, 2), (2, 1), (2, 2), (3, 3)} (d) {(1, 3), (3, 1)}.
5. (A2 Q11(i)) Pairs of the matrix with rows [1 0 1], [0 1 0], [1 0 1] on {1, 2, 3}.
6. How many relations are there on a set with 3 elements? With 4?

### Solutions — Part 1
1. A subset R ⊆ A × B. Dom(R) = {a ∈ A | ∃b (a, b) ∈ R}; Ran(R) = {b ∈ B | ∃a (a, b) ∈ R}.
2. **False.** A relation can relate one element to several (or no) elements; a function needs exactly one. E.g. {(1, a), (1, b)} is a relation but not a function.
3. (a) {(0,0),(1,1),(2,2),(3,3)} (b) {(1,3),(2,2),(3,1),(4,0)} ((0,4) excluded: 4 ∉ B) (c) {(1,0),(2,0),(2,1),(3,0),(3,1),(3,2),(4,0),(4,1),(4,2),(4,3)} (f) {(1,2),(2,1),(2,2)}.
4. (b) rows [0 1 0], [1 1 0], [0 0 1]. (d) rows [0 0 1], [0 0 0], [1 0 0].
5. {(1,1), (1,3), (2,2), (3,1), (3,3)}.
6. 2⁹ = **512**; 2¹⁶ = **65,536**.

---

# PART 2 — The six properties

## 2.1 The idea (digraph pictures)
- **Reflexive:** every vertex has a loop. **Irreflexive:** no vertex has a loop.
- **Symmetric:** every arrow has a return arrow. **Antisymmetric:** no two-way arrows between *different* vertices. **Asymmetric:** no two-way arrows at all and no loops.
- **Transitive:** every two-step path a → b → c has a shortcut a → c.

## 2.2 Definitions (Week 08 slides; Rosen §9.1)
| Property | Definition | Matrix test | Counterexample to show it fails |
|---|---|---|---|
| Reflexive | ∀a ∈ A, (a, a) ∈ R | all diagonal entries 1 | one missing (a, a) |
| Irreflexive | ∀a ∈ A, (a, a) ∉ R | all diagonal entries 0 | one (a, a) present |
| Symmetric | (a, b) ∈ R → (b, a) ∈ R | M = Mᵀ | (a, b) ∈ R, (b, a) ∉ R |
| Antisymmetric | (a, b) ∈ R ∧ (b, a) ∈ R → a = b | no pair i ≠ j with m_ij = m_ji = 1 | (a, b), (b, a) ∈ R with a ≠ b |
| Asymmetric | (a, b) ∈ R → (b, a) ∉ R | antisymmetric + zero diagonal | a loop, or a two-way pair |
| Transitive | (a, b) ∈ R ∧ (b, c) ∈ R → (a, c) ∈ R | (M ⊙ M has no 1 where M has 0) | (a, b), (b, c) ∈ R, (a, c) ∉ R |

**Key fact (slides):** asymmetric = antisymmetric + irreflexive.
**Not opposites:** symmetric and antisymmetric can both hold ({(1,1), (2,2)}) or both fail ({(1,2), (2,1), (3,2)}). Reflexive and irreflexive can both fail ({(1,1)} on {1, 2}).

## 2.3 Why the vacuous cases are true
"If (a, b) ∈ R and (b, a) ∈ R then a = b": when no such pair exists, the "if" part is never true, so the implication is never broken (logic: F → anything is T). That is why ∅ on a non-empty set is symmetric, antisymmetric, asymmetric, transitive and irreflexive — but **not reflexive** (Rosen §9.1 Ex 8).

## 2.4 Recipe — test all properties of a finite relation
1. Write the pairs (or matrix). List the diagonal pairs (a, a).
2. Reflexive / irreflexive: check the diagonal for **every** element of A.
3. Symmetric: for each (a, b), look for (b, a). Antisymmetric: look for any two-way pair with a ≠ b.
4. Transitive: for each pair (a, b), look at every pair starting with b: (b, c) → need (a, c). (Loops (b, b) give (a, b) again — harmless.)
5. **Write the reason for every property** — one supporting pair or one counterexample pair. A bare "Yes/No" loses marks.

## 2.5 Worked examples

**Example 2.1 (past paper, S24 Q2(g), 4 marks)** "List all the ordered pairs in R = {(a, b) | a divides b} on {1, 2, 3, 4, 5, 6} and check whether R is irreflexive, antisymmetric or asymmetric (justify)."
Pairs: the 14 pairs of Example 1.4.
- **Irreflexive? No.** (1, 1) ∈ R (in fact every a | a). One loop is enough to fail.
- **Antisymmetric? Yes.** If a | b and b | a with positive a, b, then a ≤ b and b ≤ a, so a = b. In the list, no pair (a, b) with a ≠ b has its reverse ((1, 2) ∈ R but (2, 1) ∉ R, etc.).
- **Asymmetric? No.** (1, 1) ∈ R and its reverse (1, 1) ∈ R. (Asymmetric needs irreflexive, which fails.)

**Example 2.2 (past paper, M2F24 Q1(a)(ii), 2 marks)** Same R: "Determine whether R on S is symmetric, transitive, asymmetric or antisymmetric. Provide a justification for each."
- **Symmetric: No** — (1, 2) ∈ R but (2, 1) ∉ R (2 does not divide 1).
- **Transitive: Yes** — if a | b and b | c then b = ka, c = lb = (lk)a, so a | c. (Spot check: (1, 2), (2, 6) → (1, 6) ∈ R.)
- **Asymmetric: No** — (1, 1) ∈ R.
- **Antisymmetric: Yes** — as above.

**Example 2.3 (A2 Q6 = Rosen §9.1 Ex 3) on {1, 2, 3, 4}**
| R | Ref | Sym | Anti | Trans | Key reason |
|---|---|---|---|---|---|
| (a) {(2,2),(2,3),(2,4),(3,2),(3,3),(3,4)} | ✗ | ✗ | ✗ | ✓ | (1,1) missing; (2,4) no (4,2); (2,3),(3,2) |
| (b) {(1,1),(1,2),(2,1),(2,2),(3,3),(4,4)} | ✓ | ✓ | ✗ | ✓ | (1,2),(2,1) with 1 ≠ 2 |
| (c) {(2,4),(4,2)} | ✗ | ✓ | ✗ | ✗ | (2,4),(4,2) need (2,2) |
| (d) {(1,2),(2,3),(3,4)} | ✗ | ✗ | ✓ | ✗ | (1,2),(2,3) need (1,3) |
| (e) {(1,1),(2,2),(3,3),(4,4)} | ✓ | ✓ | ✓ | ✓ | identity |
| (f) {(1,3),(1,4),(2,3),(2,4),(3,1),(3,4)} | ✗ | ✗ | ✗ | ✗ | (1,3),(3,1) need (1,1) |

**Example 2.4 (A2 Q7 = Rosen §9.1 Ex 4) on people**
"a is taller than b": irreflexive, asymmetric (so antisymmetric), transitive. "Born on the same day": reflexive, symmetric, transitive (equivalence). "Have a common grandparent": reflexive, symmetric, **not transitive** (a, b share one grandparent; b, c share a different one).

## 2.6 Practice — Part 2
1. **Definition:** Define antisymmetric and asymmetric in quantifiers. How are they related?
2. **Justify (T/F):** "If R is not symmetric, then R is antisymmetric." Reason with an example.
3. **Justify (T/F):** "The empty relation on {1, 2} is reflexive." Reason?
4. (Week 08 slide activity) On {1, 2, 3, 4} decide all six properties for R₂ = {(1,1), (1,2), (2,1)}, R₄ = {(2,1), (3,1), (3,2), (4,1), (4,2), (4,3)}, R₆ = {(3, 4)}.
5. (Rosen §9.1 Ex 7(a)(c)(d)) On ℤ: (a) x = y (c) x = y + 1 or x = y − 1 (d) x ≡ y (mod 7). Which properties hold?
6. (A2 Q8 = Rosen §9.1 Ex 10) Give a relation on {1, 2, 3} that is (a) both symmetric and antisymmetric (b) neither.
7. (Rosen §9.1 Ex 22) Must an asymmetric relation be antisymmetric? Must an antisymmetric relation be asymmetric?

### Solutions — Part 2
1. Antisymmetric: ∀a∀b((a, b) ∈ R ∧ (b, a) ∈ R → a = b). Asymmetric: ∀a∀b((a, b) ∈ R → (b, a) ∉ R). Asymmetric ⇔ antisymmetric and irreflexive.
2. **False.** {(1, 2), (2, 1), (3, 2)} is not symmetric ((3, 2) lacks (2, 3)) and not antisymmetric ((1, 2), (2, 1)).
3. **False.** (1, 1) ∉ ∅. (It would be vacuously true only if the set itself were empty.)
4. R₂: symmetric only (not reflexive: (3,3) missing; not irreflexive: (1,1); not antisymmetric: (1,2),(2,1); not transitive: (2,1),(1,2) need (2,2)). R₄ ("greater than"): irreflexive, antisymmetric, asymmetric, transitive. R₆: irreflexive, antisymmetric, asymmetric, transitive (no two-step path exists — vacuous), not reflexive, not symmetric.
5. (a) reflexive, symmetric, antisymmetric, transitive. (c) symmetric only (not reflexive: x ≠ x ± 1; not transitive: (1,2), (2,1) but (1,1) ∉ R). (d) reflexive, symmetric, transitive (an equivalence relation), not antisymmetric ((0,7), (7,0)).
6. (a) {(1,1), (2,2)} (b) {(1,2), (2,1), (3,2)}.
7. Asymmetric ⇒ antisymmetric: **yes** (the "if" part (a,b),(b,a) ∈ R can never happen). Antisymmetric ⇒ asymmetric: **no** — {(1, 1)} is antisymmetric but not asymmetric.

---

# PART 3 — Combining relations, inverse, composition

## 3.1 The idea
Relations are sets, so ∪, ∩, −, ⊕ work as usual. **Inverse** flips every arrow. **Composition** chains two relations: go along R, then along S.

## 3.2 Definitions (Week 08 slides; Rosen §9.1)
- R₁ ∪ R₂, R₁ ∩ R₂, R₁ − R₂, R₁ ⊕ R₂ (pairs in exactly one; the slide calls it "symmetric complement", the usual name is **symmetric difference**).
- **Inverse:** R⁻¹ = {(b, a) | (a, b) ∈ R}. Matrix: M_{R⁻¹} = (M_R)ᵀ.
- **Composition:** R from A to B, S from B to C. **S∘R = {(a, c) | ∃b: (a, b) ∈ R and (b, c) ∈ S}** — R first, then S.
- **Powers:** R² = R∘R, Rⁿ⁺¹ = Rⁿ∘R. R is transitive iff Rⁿ ⊆ R for all n.

## 3.3 Recipe — composition S∘R
1. Go through R pair by pair: (a, b).
2. For that b, list every pair (b, c) in S.
3. Write (a, c) for each. Remove duplicates.

## 3.4 Worked examples

**Example 3.1 (Week 08 slide; Rosen §9.1 Example 20)** R = {(1,1), (1,4), (2,3), (3,1), (3,4)} from {1,2,3} to {1,2,3,4}; S = {(1,0), (1,2), (2,0), (3,1), (3,2), (4,1)}.
- (1,1) → S from 1: (1,0), (1,2) → (1,0), (1,2)
- (1,4) → S from 4: (4,1) → (1,1)
- (2,3) → S from 3: (3,1), (3,2) → (2,1), (2,2)
- (3,1) → (3,0), (3,2); (3,4) → (3,1)
**S∘R = {(1,0), (1,1), (1,2), (2,1), (2,2), (3,0), (3,1), (3,2)}.**

**Example 3.2 (past paper, M2S24 Q1(c), 2 marks)** "Given relation R = {(1,3), (1,4), (2,3), (2,4), (3,1), (3,4)}. Obtain R⁻¹∘R."
R⁻¹ = {(3,1), (4,1), (3,2), (4,2), (1,3), (4,3)}. R⁻¹∘R means **R first, then R⁻¹**.
| (a, b) ∈ R | R⁻¹ pairs from b | gives |
|---|---|---|
| (1,3) | (3,1), (3,2) | (1,1), (1,2) |
| (1,4) | (4,1), (4,2), (4,3) | (1,1), (1,2), (1,3) |
| (2,3) | (3,1), (3,2) | (2,1), (2,2) |
| (2,4) | (4,1), (4,2), (4,3) | (2,1), (2,2), (2,3) |
| (3,1) | (1,3) | (3,3) |
| (3,4) | (4,1), (4,2), (4,3) | (3,1), (3,2), (3,3) |
**R⁻¹∘R = {(1,1), (1,2), (1,3), (2,1), (2,2), (2,3), (3,1), (3,2), (3,3)}** = {1, 2, 3} × {1, 2, 3}.
(Meaning: (a, c) ∈ R⁻¹∘R iff a and c are related to a common element.)

**Example 3.3 (A2 Q9(i)) on {1, 2, 3}** R₁ = ">" , R₂ = "≥". R₂∘R₁ = {(a, c) | a > b ≥ c for some b} = {(2,1), (3,1), (3,2)} = R₁.

**Example 3.4 (Week 08 slide, combining)** R₁ = {(1,1), (2,2), (3,3)}, R₂ = {(1,1), (1,2), (1,3), (1,4)}: R₁ ∩ R₂ = {(1,1)}; R₁ − R₂ = {(2,2), (3,3)}; R₁ ⊕ R₂ = {(1,2), (1,3), (1,4), (2,2), (3,3)}.

## 3.5 Practice — Part 3
1. **Definition:** Define R⁻¹ and S∘R.
2. **Justify (T/F):** "S∘R = R∘S for all relations on a set." Reason?
3. (Week 08 slide) R = {(a,1), (b,2), (c,1)} from {a,b,c} to {1,2}. Find R⁻¹.
4. Same R as Example 3.2. Find R∘R⁻¹.
5. [New] R = {(1,2), (2,3), (3,4)} on {1,2,3,4}. Find R² = R∘R.
6. (A2 Q9(b)–(f)) On {1, 2, 3}, R₃ = "<", R₆ = "≠". Find R₃ ∪ R₆, R₃ ∩ R₆, R₆ − R₃.

### Solutions — Part 3
1. R⁻¹ = {(b, a) | (a, b) ∈ R}. S∘R = {(a, c) | ∃b ((a, b) ∈ R ∧ (b, c) ∈ S)}.
2. **False.** With R = {(1, 2)}, S = {(2, 3)}: S∘R = {(1, 3)} but R∘S = ∅.
3. {(1,a), (2,b), (1,c)}.
4. R⁻¹ first, then R: (3,1)→(1,3),(1,4) gives (3,3),(3,4); (4,1)→(4,3),(4,4); (3,2)→(3,3),(3,4); (4,2)→(4,3),(4,4); (1,3)→(1,1),(1,4); (4,3)→(4,1),(4,4). **R∘R⁻¹ = {(1,1), (1,4), (3,3), (3,4), (4,1), (4,3), (4,4)}** — different from R⁻¹∘R.
5. (1,2),(2,3) → (1,3); (2,3),(3,4) → (2,4). **R² = {(1,3), (2,4)}**.
6. R₃ ∪ R₆ = R₆ = {(1,2),(1,3),(2,1),(2,3),(3,1),(3,2)}; R₃ ∩ R₆ = R₃ = {(1,2),(1,3),(2,3)}; R₆ − R₃ = {(2,1),(3,1),(3,2)}.

---

# PART 4 — Equivalence relations

## 4.1 The idea
An equivalence relation **sorts things into groups of "the same kind"**: same birthday, same remainder mod 5, same string length. Inside a group everyone is related to everyone; across groups no one is.

## 4.2 Definitions (Week 08 slides; Rosen §9.5)
- "A relation on a set A is called an **equivalence relation** if it is **reflexive, symmetric, and transitive**."
- a ∼ b: a and b are **equivalent**.
- **Equivalence class** [a] = {x | x ∼ a}. The classes split A into disjoint pieces (a partition).
- Slides' main examples: **congruence mod m** (classes = the m remainder groups) and **same string length**.

## 4.3 Why congruence mod m is an equivalence relation (A2 Q15 — proof template)
a ≡ b (mod m) ⇔ m | (a − b).
- **Reflexive:** a − a = 0 = 0·m, so m | 0 and a ≡ a.
- **Symmetric:** if a − b = km, then b − a = (−k)m, so b ≡ a.
- **Transitive:** if a − b = km and b − c = lm, then a − c = (k + l)m, so a ≡ c.
∴ equivalence relation. ∎ Classes mod 5: [0] = {…, −5, 0, 5, 10, …}, [1] = {…, −4, 1, 6, …}, …, [4].

## 4.4 Recipe — "Is R an equivalence relation?"
Check reflexive, symmetric, transitive **in that order**; stop at the first failure and show the counterexample. If all hold, list the classes when asked.

## 4.5 Worked examples

**Example 4.1 (past paper, M2S24 Q1(b) first half, 2 marks with the PO half)** Is the figure #1 relation R = {(a,a), (a,c), (a,d), (b,b), (c,a), (c,c), (d,a), (d,d)} an equivalence relation?
- Reflexive: ✓ all four loops.
- Symmetric: ✓ (a,c)/(c,a) and (a,d)/(d,a) both present; M = Mᵀ.
- Transitive: ✗ — (c, a) ∈ R and (a, d) ∈ R but **(c, d) ∉ R**.
∴ **Not an equivalence relation.**

**Example 4.2 (past paper, M2F24 Q1(a)(iii), 2 marks)** "Is R (a divides b) an equivalence relation on integers?"
**No.** It is not symmetric: 2 | 4 but 4 ∤ 2. (One failed property is enough; mention reflexive and transitive hold for positive integers.)

**Example 4.3 (A2 Q12; Week 08 slide)** Strings, aRb ⇔ l(a) = l(b). Reflexive: l(a) = l(a). Symmetric: l(a) = l(b) ⇒ l(b) = l(a). Transitive: l(a) = l(b), l(b) = l(c) ⇒ l(a) = l(c). **Equivalence relation**; classes = all strings of length 0, of length 1, of length 2, …

**Example 4.4 (Rosen §9.5 Ex 1) on {0, 1, 2, 3}**
(a) {(0,0),(1,1),(2,2),(3,3)} ✓ equivalence. (b) {(0,0),(0,2),(2,0),(2,2),(2,3),(3,2),(3,3)} ✗ not reflexive ((1,1)), not transitive ((0,2),(2,3) need (0,3)). (c) {(0,0),(1,1),(1,2),(2,1),(2,2),(3,3)} ✓ equivalence, classes {0}, {1, 2}, {3}. (d) … (1,3),(3,2) but (1,2) missing → ✗ not transitive. (e) (0,1) ∈ R, (1,0) ∈ R, but (1,2) ∈ R and (2,1) ∉ R → ✗ not symmetric.

## 4.6 Practice — Part 4
1. **Definition:** Define an equivalence relation and an equivalence class.
2. **Justify (T/F):** "'a and b have a common grandparent' is an equivalence relation on people." Reason?
3. [New] On {1, 2, 3, 4, 5, 6}, aRb ⇔ 3 | (a − b). Show R is an equivalence relation and list the classes.
4. (Rosen §9.5 Ex 2(a)(d)) On people: (a) same age (d) have met. Equivalence relations?
5. **Proof:** On ℤ, aRb ⇔ a + b is even. Prove R is an equivalence relation and give the classes.

### Solutions — Part 4
1. Reflexive, symmetric and transitive. [a] = {x ∈ A | xRa}.
2. **False.** Not transitive: a and b may share one grandparent and b and c another, while a and c share none (A2 Q7(d)).
3. Reflexive: 3 | 0. Symmetric: 3 | (a − b) ⇒ 3 | (b − a). Transitive: 3 | (a − b), 3 | (b − c) ⇒ 3 | (a − c) (sum). Classes: **{1, 4}, {2, 5}, {3, 6}** (12 pairs in R).
4. (a) Yes (= same number). (d) No: not transitive (a met b, b met c, a never met c); reflexivity is also doubtful.
5. Reflexive: a + a = 2a even. Symmetric: a + b = b + a. Transitive: a + b = 2k and b + c = 2l ⇒ a + c = 2k + 2l − 2b = 2(k + l − b), even. Classes: **even integers** and **odd integers**. ∎

---

# PART 5 — Partial orders (posets)

## 5.1 The idea
A partial order **ranks things**, but not every pair has to be comparable. "Divides" ranks 1 below 2 below 4, but 2 and 3 are not comparable — that is the "partial".

## 5.2 Definition (Week 08 slides; Rosen §9.6)
"A relation R on a set S is called a **partial ordering** if it is **reflexive, antisymmetric, and transitive**. A set together with a partial ordering is a **poset** (S, R)."
Standard posets (slides): (ℤ, ≥), (ℤ⁺, |), (P(S), ⊆).

## 5.3 Equivalence vs partial order — the one difference
| | Reflexive | Transitive | Middle property |
|---|---|---|---|
| Equivalence | ✓ | ✓ | **symmetric** |
| Partial order | ✓ | ✓ | **antisymmetric** |
A relation can be both only if it is the identity-like relation {(a, a)}.

## 5.4 Worked examples

**Example 5.1 (past paper, S23 Q2(c), 2 marks)** "Is the 'beats' relation in part (b) a partial order relation? Show all properties."
R = {(Rock, Scissors), (Scissors, Paper), (Paper, Rock)}.
- **Reflexive: No** — (Rock, Rock) ∉ R (nothing beats itself; the diagonal is all 0).
- **Antisymmetric: Yes** — no pair appears in both directions.
- **Transitive: No** — (Rock, Scissors) and (Scissors, Paper) ∈ R but (Rock, Paper) ∉ R (in fact paper beats rock).
∴ **Not a partial order** (it fails reflexivity and transitivity). Extra: it is irreflexive and asymmetric.

**Example 5.2 (past paper, M2F24 Q1(a)(iv), 2 marks)** "Check properties for POSET for the given relation R (divides on {1, …, 6})."
- **Reflexive ✓:** a = 1·a, so a | a for every a ∈ S (all six loops present).
- **Antisymmetric ✓:** a | b and b | a with positive integers ⇒ a ≤ b ≤ a ⇒ a = b.
- **Transitive ✓:** b = ka and c = lb ⇒ c = (lk)a ⇒ a | c.
∴ ({1, …, 6}, |) **is a poset**.

**Example 5.3 (past paper, M2S24 Q1(b) second half)** Figure #1 relation: **not a partial order** — not antisymmetric ((a, c) and (c, a) with a ≠ c) and not transitive ((c, a), (a, d), but (c, d) missing).
Full answer to M2S24 Q1(b): "**Neither** an equivalence relation (not transitive) **nor** a partial order (not antisymmetric, not transitive)."

**Example 5.4 (past paper, F23 Q2(f), 2 marks)** "Is the composition g∘f = {(2, 5), (3, 5)} a POSET relation?" **No.** It is a relation from {2, 3} to {5}, not on one set; even on {2, 3, 5} it is not reflexive ((2, 2) ∉). (Full solution in guide 10, Example 4.5.)

## 5.5 Practice — Part 5
1. **Definition:** Define a partial order and a poset.
2. **Justify (T/F):** "'<' on ℤ is a partial order." Reason?
3. (Rosen §9.6 Ex 1) Which relations on {0, 1, 2, 3} are partial orders? (a) {(0,0),(1,1),(2,2),(3,3)} (b) {(0,0),(1,1),(2,0),(2,2),(2,3),(3,2),(3,3)} (c) {(0,0),(1,1),(1,2),(2,2),(3,3)} (d) {(0,0),(1,1),(1,2),(1,3),(2,2),(2,3),(3,3)}.
4. (Week 08 slide) Show that (P(S), ⊆) is a poset.
5. [New] On {1, 2, 3, 4}, R = "≤". Is it an equivalence relation? A partial order? Justify each property.

### Solutions — Part 5
1. Reflexive, antisymmetric and transitive; a set with such a relation is a poset (S, R).
2. **False.** Not reflexive: 1 < 1 is false. (≤ is a partial order; < is not.)
3. (a) ✓ (b) ✗ not antisymmetric ((2,3),(3,2)) and not transitive ((3,2),(2,0) need (3,0)) (c) ✓ (d) ✓.
4. Reflexive: A ⊆ A. Antisymmetric: A ⊆ B and B ⊆ A ⇒ A = B (definition of set equality). Transitive: A ⊆ B, B ⊆ C ⇒ A ⊆ C. ∎
5. Reflexive ✓ (a ≤ a), antisymmetric ✓ (a ≤ b ≤ a ⇒ a = b), transitive ✓. Not symmetric (1 ≤ 2, 2 ≰ 1). So **partial order, not equivalence**.

---

# PART 6 — Traps, full-mark layout, mixed test, cheat sheet

## 6.1 Traps
1. **Reflexive needs every element of A**, including ones that appear nowhere else (b in figure #1 has its loop — check it!).
2. **Antisymmetric ≠ "not symmetric".** Both can hold or both can fail.
3. **Asymmetric forbids loops.** Divides is antisymmetric but not asymmetric.
4. **Transitive: check pairs through loops and two-way arrows** — (c, a), (a, c) forces (c, c); (c, a), (a, d) forces (c, d).
5. **Composition order:** S∘R = R first. R⁻¹∘R ≠ R∘R⁻¹ (Example 3.2 vs Practice 3.4).
6. **State the matrix order** (Rock, Paper, Scissors) — a different order gives a different-looking matrix.
7. **Vacuous truth:** {(3, 4)} is transitive (no two-step path exists).
8. **"Show all properties"** = write all three (reflexive, antisymmetric, transitive) with a reason each, even after the first failure.

## 6.2 How a full-mark property answer looks (S24 Q2(g) style)
```
Irreflexive: NO — (1,1) ∈ R.                                  ← verdict + witness pair
Antisymmetric: YES — a|b and b|a (a,b > 0) ⇒ a ≤ b ≤ a ⇒ a = b. ← verdict + general reason
Asymmetric: NO — (1,1) ∈ R, so (a,b) ∈ R does not force (b,a) ∉ R.
```

## 6.3 Mixed test (20 minutes, 6 × 2 marks)
1. On A = {1, 2, 3}, R = {(1,1), (1,2), (2,1), (2,2), (3,3)}. Write M_R. Is R an equivalence relation? If yes, give the classes.
2. R = {(1,2), (2,3), (1,3), (3,3)} on {1, 2, 3}. Test reflexive, irreflexive, symmetric, antisymmetric, asymmetric, transitive.
3. R = {(1,2), (2,2), (3,1)}, S = {(1,3), (2,1), (2,3)} on {1, 2, 3}. Find S∘R and R⁻¹.
4. On ℤ, aRb ⇔ a − b is even. Prove R is an equivalence relation.
5. Is "a | b" on {2, 3, 4, 6, 8} a partial order? Justify each property.
6. How many relations are there on a set with 5 elements? How many of them are reflexive? (Hint: the n diagonal pairs are forced.)

### Solutions — mixed test
1. M_R rows [1 1 0], [1 1 0], [0 0 1]. Reflexive ✓, symmetric ✓ (M = Mᵀ), transitive ✓ (checked all chains, e.g. (1,2),(2,1) → (1,1) ∈ R). **Equivalence**; classes **{1, 2}, {3}**.
2. Reflexive ✗ ((1,1) missing); irreflexive ✗ ((3,3) ∈ R); symmetric ✗ ((1,2) without (2,1)); antisymmetric ✓ (no two-way pair); asymmetric ✗ ((3,3)); transitive ✓ ((1,2),(2,3) → (1,3) ✓; (2,3),(3,3) → (2,3) ✓; (1,3),(3,3) → (1,3) ✓).
3. (1,2)→S from 2: (2,1),(2,3) → (1,1),(1,3); (2,2)→(2,1),(2,3); (3,1)→(1,3) → (3,3). **S∘R = {(1,1), (1,3), (2,1), (2,3), (3,3)}**. R⁻¹ = {(2,1), (2,2), (1,3)}.
4. Reflexive: a − a = 0 = 2·0. Symmetric: a − b = 2k ⇒ b − a = 2(−k). Transitive: a − b = 2k, b − c = 2l ⇒ a − c = 2(k + l). ∎ (Classes: evens and odds.)
5. Reflexive ✓ (a | a). Antisymmetric ✓ (positive integers). Transitive ✓ (e.g. 2 | 4, 4 | 8 ⇒ 2 | 8; in general c = lb = lka). **Yes, a poset.**
6. 2^(5²) = 2²⁵ = **33,554,432**; reflexive ones: the 5 diagonal pairs are fixed, the other 20 are free: 2²⁰ = **1,048,576**.

## 6.4 Cheat sheet
```
RELATION R ⊆ A × B ; on A: R ⊆ A × A ; # relations on n-set = 2^(n²)
SHOW IT: pairs | table | digraph (loop = (a,a)) | matrix m_ij = 1 iff (aᵢ,aⱼ) ∈ R (state the order)
REFLEXIVE   every (a,a)            diagonal all 1        fail: one missing loop
IRREFLEXIVE no (a,a)               diagonal all 0
SYMMETRIC   (a,b) → (b,a)          M = Mᵀ                fail: (a,b) without (b,a)
ANTISYM     (a,b)&(b,a) → a=b      no off-diagonal 1–1 mirror
ASYMMETRIC  = antisymmetric + irreflexive (no loops, no two-way)
TRANSITIVE  (a,b)&(b,c) → (a,c)    fail: name the chain and the missing shortcut
INVERSE R⁻¹ = flip pairs (Mᵀ).  COMPOSITION S∘R: R first, then S: (a,b)∈R,(b,c)∈S → (a,c)
EQUIVALENCE = ref + SYM + trans → classes (partition). mod m, same length, same birthday
PARTIAL ORDER = ref + ANTISYM + trans → poset. ≤, ≥, |, ⊆. (<, "beats" are NOT)
REPEATS: divides on {1..6}: 14 pairs; ref ✓ anti ✓ trans ✓ sym ✗ irr ✗ asym ✗ → POSET, not equivalence
         rock-paper-scissors: ref ✗ anti ✓ trans ✗ → not PO
         M2S24 figure: ref ✓ sym ✓ trans ✗ ((c,a),(a,d), no (c,d)) → neither
         R⁻¹∘R (M2S24) = {1,2,3} × {1,2,3}
```
