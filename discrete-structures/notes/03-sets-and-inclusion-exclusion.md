# 08 — Sets and Inclusion–Exclusion

**Weight in finals:** Sets ≈ 2.5% + Inclusion–Exclusion ≈ 3% (F23 Q1(g)(h), Q2(a); S23 Q1(g)(h); S24 Q2(f)). Sets ideas are also used in Functions, Relations, Counting and Probability-style IE questions.
**Sources:** Rosen 7e §2.1 (sets), §2.2 (set operations), §6.1 (subtraction rule), §8.5 (inclusion–exclusion); Week 15 Combinatorics slides (inclusion–exclusion / subtraction rule); Assignment 3 Q20(b), Q22; past papers. The Sets slide weeks (5–6) are not in your zip, so the book fills the gap. Every set and count below was checked with Python.

**Notation:** Aᶜ (or Ā) = complement, A − B = difference, A ⊕ B = symmetric difference, |A| = cardinality, U = universal set, ∅ = empty set.

---

## Roadmap

| Part | Concept | Past-paper questions |
|---|---|---|
| 1 | Sets, elements, subsets, cardinality | definitions / T-F |
| 2 | Power set and Cartesian product | (feeds Relations) |
| 3 | Set operations and Venn diagrams | F23 Q2(a), S23 Q1(h) |
| 4 | Set identities and how to prove them | F23 Q1(g), S23 Q1(g) |
| 5 | Inclusion–exclusion (2 and 3 sets) | F23 Q1(h), S24 Q2(f), A3 Q20(b), Q22 |
| 6 | Traps, mixed test, cheat sheet | all |

---

# PART 1 — Sets, elements, subsets, cardinality

## 1.1 The idea
A set is a **bag of distinct objects**. Order does not matter and repeats are ignored: {1, 3, 3, 5} = {5, 3, 1}.

## 1.2 Definitions (Rosen §2.1)
- **Set:** an unordered collection of distinct objects (elements). x ∈ A means x is an element of A.
- **Roster form:** {1, 2, 3}. **Set-builder form:** {x | x is a positive integer less than 4}.
- **Empty set ∅ = {}** has no elements. **{∅} is not empty**: it has one element (the empty set).
- **Subset:** **A ⊆ B iff every element of A is in B** (∀x (x ∈ A → x ∈ B)). Proper subset A ⊂ B: A ⊆ B and A ≠ B.
- **Equal sets:** A = B iff A ⊆ B and B ⊆ A.
- **Cardinality |A|:** number of distinct elements.
- Standard sets: ℕ = {0, 1, 2, …} (Rosen includes 0), ℤ integers, ℤ⁺ positive integers, ℚ rationals, ℝ reals.

**Two facts to quote:** ∅ ⊆ A for every set A (vacuously true: ∅ has no element that could fail). A ⊆ A.

## 1.3 ∈ vs ⊆ (the most common trap)
- ∈ asks "is this thing **one of the elements**?"
- ⊆ asks "are **all elements of this set** inside the other?"

| Statement | True? | Reason |
|---|---|---|
| 0 ∈ ∅ | F | ∅ has no elements |
| ∅ ∈ {0} | F | the only element is 0 |
| ∅ ⊆ {0} | T | ∅ is a subset of every set |
| {0} ∈ {0} | F | the element is 0, not {0} |
| {0} ⊆ {0} | T | every set is a subset of itself |
| ∅ ∈ {∅} | T | ∅ is the element listed |
| {x} ∈ {{x}} | T | {x} is the element listed |

(Rosen §2.1 Ex 9–11.)

## 1.4 Practice — Part 1
1. (Rosen §2.1 Ex 1) List: (a) {x | x is real and x² = 1} (b) {x | x is a positive integer less than 12} (c) {x | x is an integer and x² = 2}.
2. (Rosen §2.1 Ex 2(a)) Set-builder form for {0, 3, 6, 9, 12}.
3. (Rosen §2.1 Ex 19–20) Cardinality: {a, {a}}, {∅}, {∅, {∅}}.
4. (Rosen §2.1 Ex 9) T/F with reason: (c) {0} ⊂ ∅ (d) ∅ ⊂ {0} (g) {∅} ⊆ {∅}.
5. **Definition.** Define A ⊆ B. How do you prove two sets are equal?

### Solutions — Part 1
1. (a) {−1, 1} (b) {1, 2, …, 11} (c) ∅ (no integer squares to 2).
2. {3k | k is an integer and 0 ≤ k ≤ 4}.
3. 2 ; 1 ; 2.
4. (c) **F**: ∅ has no elements, so 0 ∉ ∅. (d) **T**: ∅ ⊆ every set and ∅ ≠ {0}. (g) **T**: every set is a subset of itself.
5. Every element of A is an element of B. Show A ⊆ B and B ⊆ A.

---

# PART 2 — Power set and Cartesian product

## 2.1 Definitions (Rosen §2.1)
> **Power set P(A):** the set of **all subsets** of A. **If |A| = n then |P(A)| = 2ⁿ.**
**Why 2ⁿ:** for each of the n elements you decide "in" or "out" (product rule, Counting guide).

> **Cartesian product A × B = {(a, b) | a ∈ A, b ∈ B}** — ordered pairs. **|A × B| = |A|·|B|.** A × B ≠ B × A in general (order matters).
A relation from A to B is a subset of A × B (Relations guide).

## 2.2 Worked examples
**Example 2.1.** P({a, b}) = {∅, {a}, {b}, {a, b}} (4 = 2² subsets).
**Example 2.2.** P(∅) = {∅} (1 element); P({∅}) = {∅, {∅}}.
**Example 2.3.** A = {1, 2}, B = {x, y}: A × B = {(1, x), (1, y), (2, x), (2, y)}; B × A = {(x, 1), …} ≠ A × B.

## 2.3 Practice — Part 2
1. (Rosen §2.1 Ex 21) Power set of {a, b, c}. How many elements?
2. (Rosen §2.1 Ex 33(a)) A² = A × A for A = {0, 1, 3}.
3. **Justify (T/F).** "|P(P(∅))| = 2."

### Solutions — Part 2
1. ∅, {a}, {b}, {c}, {a, b}, {a, c}, {b, c}, {a, b, c} — **8**.
2. {(0,0), (0,1), (0,3), (1,0), (1,1), (1,3), (3,0), (3,1), (3,3)} — 9 pairs.
3. **True:** P(∅) = {∅} has 1 element, so its power set has 2¹ = 2 elements: {∅, {∅}}.

---

# PART 3 — Set operations and Venn diagrams

## 3.1 Definitions (Rosen §2.2)

| Operation | Definition | In logic |
|---|---|---|
| A ∪ B | {x \| x ∈ A **or** x ∈ B} | ∨ |
| A ∩ B | {x \| x ∈ A **and** x ∈ B} | ∧ |
| A − B | {x \| x ∈ A and x ∉ B} = A ∩ Bᶜ | ∧ ¬ |
| Aᶜ | {x ∈ U \| x ∉ A} = U − A | ¬ |
| A ⊕ B | in A or B **but not both** = (A − B) ∪ (B − A) | ⊕ |

**Disjoint:** A ∩ B = ∅.

## 3.2 Venn diagrams — how to shade
Draw the circles, number the regions, and shade region by region. For three sets there are 8 regions:
```
            U
   ┌───────────────────────────┐
   │     ┌─────┐   ┌─────┐     │
   │     │ A   │ 1 │   B │     │      1: A∩B only     4: A∩B∩C
   │     │ only│   │ only│     │      2: A∩C only     5: A only
   │     │  5 ┌┼───┼┐ 6  │     │      3: B∩C only     6: B only
   │     └────┼┘ 4 └┼────┘     │      7: C only       8: none
   │       2  │  C  │  3       │
   │          │  7  │          │
   │          └─────┘     8    │
   └───────────────────────────┘
```
Method: for each region decide whether it satisfies the expression; shade the ones that do.

## 3.3 Worked examples

**Example 3.1 (Rosen §2.2 Ex 3).** A = {1, 2, 3, 4, 5}, B = {0, 3, 6}: A ∪ B = {0, 1, 2, 3, 4, 5, 6}; A ∩ B = {3}; A − B = {1, 2, 4, 5}; B − A = {0, 6}.

**Example 3.2 (Rosen §2.2 Ex 25).** A = {0, 2, 4, 6, 8, 10}, B = {0, …, 6}, C = {4, …, 10}: A ∩ B ∩ C = {4, 6}; (A ∪ B) ∩ C = {4, 5, 6, 8, 10}; (A ∩ B) ∪ C = {0, 2, 4, 5, 6, 7, 8, 9, 10}.

**Example 3.3 — past paper (F23 Final Q2(a), 2 marks; Rosen §2.2 Ex 27 type).** Venn diagram of (A ∩ Bᶜ) ∪ (A ∩ Cᶜ).
- Simplify first: A ∩ (Bᶜ ∪ Cᶜ) (distributive) = A ∩ (B ∩ C)ᶜ (De Morgan) = **A − (B ∩ C)**.
- Shade **all of circle A except the lens where B and C overlap** (regions 1, 2, 5 shaded; region 4 not shaded).

**Example 3.4 — past paper (S23 Final Q1(h), 2 marks).** Of 21 typists, 5 use all of M, E, W; 9 use E and W; 7 use M and W; 6 use M and E; no one uses M only. Represent in a Venn diagram.
- Fill from the centre out:
  - M ∩ E ∩ W = 5.
  - E ∩ W only = 9 − 5 = **4**; M ∩ W only = 7 − 5 = **2**; M ∩ E only = 6 − 5 = **1**.
  - M only = **0**.
  - Remaining for "E only" and "W only" together (assuming every typist uses at least one): 21 − (5 + 4 + 2 + 1 + 0) = **9**.
- [Certain] The data does not split the 9 between "E only" and "W only"; label them x and 9 − x and state that assumption. (The method of filling from the centre is what is marked.)

## 3.4 Practice — Part 3
1. (Rosen §2.2 Ex 14) Find A and B if A − B = {1, 5, 7, 8}, B − A = {2, 10}, A ∩ B = {3, 6, 9}.
2. (Rosen §2.2 Ex 26(a)) Shade A ∩ (B ∪ C). Which regions?
3. Compute A ⊕ B for A = {1, 2, 3, 4}, B = {3, 4, 5}.
4. **Justify (T/F).** "A − B = B − A for all sets A, B."

### Solutions — Part 3
1. A = {1, 3, 5, 6, 7, 8, 9}, B = {2, 3, 6, 9, 10}.
2. Regions 1, 2, 4 (the parts of A that are also in B or C).
3. {1, 2, 5}.
4. **False:** in Example 3.1, A − B = {1, 2, 4, 5} but B − A = {0, 6}.

---

# PART 4 — Set identities and how to prove them

## 4.1 The identities (Rosen §2.2 Table 1) — same shape as the logic laws

| Law | Sets | Logic twin |
|---|---|---|
| Identity | A ∪ ∅ = A, A ∩ U = A | p ∨ F ≡ p |
| Domination | A ∪ U = U, A ∩ ∅ = ∅ | p ∨ T ≡ T |
| Idempotent | A ∪ A = A, A ∩ A = A | |
| Complementation | (Aᶜ)ᶜ = A | ¬¬p ≡ p |
| Commutative / Associative | as in logic | |
| **Distributive** | A ∩ (B ∪ C) = (A ∩ B) ∪ (A ∩ C); A ∪ (B ∩ C) = (A ∪ B) ∩ (A ∪ C) | |
| **De Morgan** | (A ∪ B)ᶜ = Aᶜ ∩ Bᶜ ; (A ∩ B)ᶜ = Aᶜ ∪ Bᶜ | |
| Absorption | A ∪ (A ∩ B) = A ; A ∩ (A ∪ B) = A | |
| Complement | A ∪ Aᶜ = U ; A ∩ Aᶜ = ∅ | p ∨ ¬p ≡ T |
| Difference | A − B = A ∩ Bᶜ | |

**Why they match logic:** x ∈ A ∪ B means (x ∈ A) ∨ (x ∈ B), etc. Every set identity is a logic law applied to membership.

## 4.2 Three ways to prove a set identity
1. **Identity chain:** rewrite one side into the other using laws, law name on each line.
2. **Logical equivalence / set-builder:** {x | x ∈ … } and translate ∪, ∩, ᶜ into ∨, ∧, ¬, then use logic laws.
3. **Membership table:** rows for all 2ⁿ membership patterns (1 = in, 0 = out); columns equal → identity holds.
**To disprove:** give **specific small sets** where the two sides differ.

## 4.3 Worked examples

**Example 4.1 — past paper (F23 Final Q1(g), 2 marks).** Using set identities, prove or disprove: if A ⊆ U then A ⊕ U = Aᶜ.
```
A ⊕ U = (A − U) ∪ (U − A)             (definition of ⊕)
      = (A ∩ Uᶜ) ∪ (U ∩ Aᶜ)           (difference law)
      = (A ∩ ∅) ∪ (U ∩ Aᶜ)            (Uᶜ = ∅)
      = ∅ ∪ Aᶜ                        (domination; identity: U ∩ Aᶜ = Aᶜ)
      = Aᶜ                            (identity)
```
**True.**

**Example 4.2 — past paper (S23 Final Q1(g), 2 marks).** Using logical equivalences, prove or disprove A ∩ (B ∪ C) = (A ∩ B) ∪ (B ∩ C).
- Logic form: x ∈ A ∩ (B ∪ C) ≡ x ∈ A ∧ (x ∈ B ∨ x ∈ C) ≡ (x ∈ A ∧ x ∈ B) ∨ (x ∈ A ∧ x ∈ C) (distributive) — this is (A ∩ B) ∪ (**A** ∩ C), not (A ∩ B) ∪ (**B** ∩ C).
- **Counterexample:** A = ∅, B = C = {1}. LHS = ∅ ∩ {1} = ∅. RHS = ∅ ∪ {1} = {1}. LHS ≠ RHS → **disproved**.
- Pattern: when a "law" looks slightly wrong, test with A = ∅ or tiny sets.

**Example 4.3 (Rosen §2.2 Example 10; De Morgan by set-builder).** (A ∩ B)ᶜ = Aᶜ ∪ Bᶜ.
```
(A ∩ B)ᶜ = {x | x ∉ A ∩ B}               (def. complement)
         = {x | ¬(x ∈ A ∧ x ∈ B)}        (def. intersection)
         = {x | x ∉ A ∨ x ∉ B}           (De Morgan, logic)
         = {x | x ∈ Aᶜ ∨ x ∈ Bᶜ}         (def. complement)
         = Aᶜ ∪ Bᶜ                       (def. union)
```

**Example 4.4 (membership table) — A ∪ (B ∩ C) = (A ∪ B) ∩ (A ∪ C).**

| A | B | C | B∩C | A∪(B∩C) | A∪B | A∪C | (A∪B)∩(A∪C) |
|---|---|---|---|---|---|---|---|
| 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| 1 | 1 | 0 | 0 | 1 | 1 | 1 | 1 |
| 1 | 0 | 1 | 0 | 1 | 1 | 1 | 1 |
| 1 | 0 | 0 | 0 | 1 | 1 | 1 | 1 |
| 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| 0 | 1 | 0 | 0 | 0 | 1 | 0 | 0 |
| 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
Columns 5 and 8 are identical → identity holds.

## 4.4 Practice — Part 4
1. (Rosen §2.2 Ex 16(e)) Show A ∪ (B − A) = A ∪ B.
2. (Rosen §2.2 Ex 18(e)) Show (B − A) ∪ (C − A) = (B ∪ C) − A.
3. (Rosen §2.2 Ex 19(b)) Show (A ∩ B) ∪ (A ∩ Bᶜ) = A.
4. Prove or disprove: A − (B − C) = (A − B) − C.
5. **Justify (T/F).** "If A ∪ C = B ∪ C then A = B." (Rosen §2.2 Ex 30(a))

### Solutions — Part 4
1. A ∪ (B ∩ Aᶜ) = (A ∪ B) ∩ (A ∪ Aᶜ) (distributive) = (A ∪ B) ∩ U = A ∪ B.
2. (B ∩ Aᶜ) ∪ (C ∩ Aᶜ) = (B ∪ C) ∩ Aᶜ (distributive) = (B ∪ C) − A.
3. A ∩ (B ∪ Bᶜ) (distributive) = A ∩ U = A.
4. **False:** A = {1}, B = {1}, C = {1}: LHS = {1} − ∅ = {1}; RHS = ∅ − {1} = ∅.
5. **False:** A = {1}, B = ∅, C = {1}: A ∪ C = B ∪ C = {1} but A ≠ B.

---

# PART 5 — Inclusion–exclusion

## 5.1 The idea
Counting people in two clubs by adding the club sizes counts the members of both clubs **twice**. Subtract them once. With three clubs, subtracting all pairwise overlaps removes the triple overlap **three times** after adding it three times, so add it back once.

## 5.2 Rules (Rosen §2.2, §6.1 subtraction rule, §8.5; Combinatorics slides)
> **|A ∪ B| = |A| + |B| − |A ∩ B|**
> **|A ∪ B ∪ C| = |A| + |B| + |C| − |A ∩ B| − |A ∩ C| − |B ∩ C| + |A ∩ B ∩ C|**
> **Neither / none = |U| − |A ∪ B (∪ C)|**

**Why the 3-set formula is right:** an element in exactly two sets is counted 2 − 1 = 1 time; in all three: 3 − 3 + 1 = 1 time; in one: 1 time.

## 5.3 Recipe
1. Name the sets; write what each number means (|A|, |A ∩ B|, …, total, "none").
2. If "every element is in at least one", then |A ∪ B ∪ C| = total.
3. Plug into the formula; solve for the unknown.
4. For Venn questions, fill **from the centre outward** (triple → pairs only → singles only).

## 5.4 Worked examples

**Example 5.1 — past paper (S24 Final Q2(f), 3 marks).** Of 600 freshmen, 80 attended the first showing, 125 the second, and 450 attended neither. How many attended both?
- |A ∪ B| = 600 − 450 = 150 (attended at least one).
- 150 = 80 + 125 − |A ∩ B| → **|A ∩ B| = 55** (inclusion–exclusion).

**Example 5.2 — past paper (F23 Final Q1(h), 2 marks).** 250 candidates failed; 128 failed Math, 87 Physics, 134 Chemistry; 31 failed M & P, 54 failed C & M, 30 failed C & P. How many failed all three?
- All 250 failed at least one subject → |M ∪ P ∪ C| = 250.
- 250 = 128 + 87 + 134 − 31 − 54 − 30 + x = 234 + x → **x = 16**.

**Example 5.3 (A3 Q20(b)).** Positive integers ≤ 1000 divisible by 7 or 11.
- ⌊1000/7⌋ = 142, ⌊1000/11⌋ = 90, ⌊1000/77⌋ = 12 → 142 + 90 − 12 = **220**.

**Example 5.4 (A3 Q22(a)).** Bit strings of length 8 that begin with 11 or end with 000.
- Begin 11: 2⁶ = 64. End 000: 2⁵ = 32. Both: 2³ = 8. → 64 + 32 − 8 = **88**.

**Example 5.5 [New].** In a class of 100: 45 like tea, 40 coffee, 30 juice; 15 tea & coffee, 12 tea & juice, 10 coffee & juice, 5 all three. How many like none? How many like tea only?
- |T ∪ C ∪ J| = 115 − 37 + 5 = 83 → none = **17**.
- Tea only = 45 − 15 − 12 + 5 = **23** (subtract the two pair overlaps, add back the centre that was subtracted twice).

## 5.5 Practice — Part 5
1. (A3 Q22(b)) Bit strings of length 6 that begin with 1 or end with 00.
2. How many integers from 1 to 100 are divisible by 2, 3 or 5? [New]
3. How many integers from 1 to 1000 are divisible by neither 3 nor 5? [New]
4. In Example 5.5, how many like coffee only? juice only?
5. **Justify.** Why do we add back |A ∩ B ∩ C| in the 3-set formula?

### Solutions — Part 5
1. 32 + 16 − 8 = **40**.
2. 50 + 33 + 20 − 16 − 10 − 6 + 3 = **74**.
3. Divisible by 3 or 5: 333 + 200 − 66 = 467 → neither: 1000 − 467 = **533**.
4. Coffee only = 40 − 15 − 10 + 5 = **20**; juice only = 30 − 12 − 10 + 5 = **13**.
5. It was added 3 times (in |A|, |B|, |C|) and subtracted 3 times (in the three pairs), so it would be counted 0 times without adding it back.

---

# PART 6 — Putting it together

## 6.1 Traps
1. ∈ vs ⊆ (Part 1.3).
2. ∅ vs {∅}: |∅| = 0, |{∅}| = 1.
3. Repeats don't count: |{1, 1, 2}| = 2.
4. A × B is ordered; |A × B| = |A||B|.
5. |P(A)| = 2ⁿ, including ∅ and A itself.
6. A − B ≠ B − A.
7. A "law" with a letter swapped (S23 Q1(g)): test with ∅ or tiny sets.
8. Inclusion–exclusion: "failed" counts are of people who failed at least one → total = union.
9. Venn: fill from the centre outward; "only" regions subtract pairs and add the centre back.

## 6.2 Mixed test (20 minutes)
1. T/F with reason: (a) ∅ ∈ {∅, {∅}} (b) {∅} ⊂ {∅, {∅}} (c) {{∅}} ⊂ {∅, {∅}}. (Rosen §2.1 Ex 10)
2. Shade (A − B) ∪ (A − C) ∪ (B − C) (Rosen §2.2 Ex 26(c)): which regions?
3. Prove (A ∪ B)ᶜ = Aᶜ ∩ Bᶜ by set-builder notation.
4. Of 50 students, 30 take DS, 25 take OOP, 10 take both. How many take neither?
5. Prove or disprove: A ∪ (B ∩ C) = (A ∪ B) ∩ C.

### Solutions — mixed test
1. (a) **T**: ∅ is listed. (b) **T**: its only element ∅ is in the bigger set, and the sets differ. (c) **T**: its only element {∅} is in the bigger set, and the sets differ.
2. Regions 1, 2, 5 (A − B and A − C) and region 6 + region 1 (B − C) → **1, 2, 5, 6** shaded (everything in A or B except the centre 4 and except region 3).
3. {x | ¬(x ∈ A ∨ x ∈ B)} = {x | x ∉ A ∧ x ∉ B} (De Morgan) = Aᶜ ∩ Bᶜ. ∎
4. |DS ∪ OOP| = 30 + 25 − 10 = 45 → neither **5**.
5. **False:** A = {1}, B = C = ∅: LHS = {1}, RHS = {1} ∩ ∅ = ∅.

## 6.3 Cheat sheet
```
x ∈ A (element) vs A ⊆ B (all of A inside B).  ∅ ⊆ every set.  ∅ ≠ {∅}.
A = B ⇔ A ⊆ B and B ⊆ A.     |P(A)| = 2ⁿ.     |A × B| = |A||B| (ordered pairs)
∪ = or, ∩ = and, Aᶜ = not, A − B = A ∩ Bᶜ, A ⊕ B = (A−B) ∪ (B−A)
LAWS: identity, domination, idempotent, (Aᶜ)ᶜ = A, distributive, DE MORGAN (A∪B)ᶜ = Aᶜ∩Bᶜ,
      absorption, A∪Aᶜ = U, A∩Aᶜ = ∅
PROVE: identity chain (law names) | set-builder + logic | membership table
DISPROVE: tiny counterexample (A = ∅, B = C = {1})
IE: |A∪B| = |A|+|B|−|A∩B|
    |A∪B∪C| = Σ singles − Σ pairs + triple ;  none = total − union
VENN: centre → pairs only → singles only
REPEATS: A ⊕ U = Aᶜ | A∩(B∪C) ≠ (A∩B)∪(B∩C) | failed all three = 16 | both showings = 55
```
