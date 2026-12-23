# 09 — Counting, Permutations & Combinations, Binomial Theorem, Pigeonhole

**Weight in finals:** Counting/P&C/binomial ≈ 8% (19 of 238 marks) + Pigeonhole ≈ 1.7%. Every final has **3–4 two-mark counting parts**, and they repeat almost word for word (C(13,10) softball appears in F23 *and* S23).
**Sources:** Week 15 Combinatorics slides (sum/product/subtraction/division rules, P & C, binomial theorem, Pascal, pigeonhole); Rosen 7e §6.1–6.5; Assignment 3 Q14–36 (solutions in `A3-solutions-improved.md`); past papers F23 Q5(e)–(h), S23 Q2(h) & Q4(f)–(h), S24 Q2(a)(d)(e), M2S24 Q1(d)–(f). Every number below was checked in Python, mostly by brute-force listing as well as the formula.

**Notation (slides):** P(n, r) = n!/(n − r)!, C(n, r) = n!/(r!(n − r)!) (also written ⁿCᵣ or (n r) as a column). ⌈x⌉ = ceiling (round up). 0! = 1.

---

## Roadmap

| Part | Concept | Past-paper questions |
|---|---|---|
| 1 | Sum rule, product rule, subtraction & complement, division rule | M2S24 Q1(e), A3 Q14–23 |
| 2 | Permutations P(n, r), blocks (glue), circular seating | F23 Q5(e), S23 Q4(f), A3 Q27, 30, 31, 35 |
| 3 | Combinations C(n, r), committees with conditions | F23 Q5(f), S23 Q4(g), A3 Q26, 28, 29, 33, 34, 36 |
| 4 | Decision guide + repetition / identical objects [Added from Rosen §6.5] | S24 Q2(d) |
| 5 | Binomial theorem, Pascal's triangle, combinatorial proof | F23 Q5(g), S23 Q4(h), S24 Q2(a), M2S24 Q1(f) |
| 6 | Pigeonhole and generalized pigeonhole | F23 Q5(h), S23 Q2(h), S24 Q2(e), M2S24 Q1(d), A3 Q24–25 |
| 7 | Traps, full-mark layout, timed mixed test, cheat sheet | all |

**What the instructor likes [Certain, from the papers]:** short 2-mark "how many ways" parts lifted from Rosen exercises (F23 Q5(e) = Rosen §6.3 Ex 22(c); S23 Q4(f) = Rosen §6.3 Ex 10; F23/S23 softball = Rosen §6.3 Ex 26(a); S24 Q2(e) = Rosen §6.2 Example 8), one binomial coefficient or k-th term per paper, and one pigeonhole "show that / minimum number" part.

---

# PART 1 — The basic counting rules

## 1.1 The idea
Every counting question is about **breaking one big choice into small choices**.
- If the small choices happen **one after another** (first this AND then that) → **multiply**.
- If you do **one OR the other** (separate cases that can't overlap) → **add**.

Picture a canteen: 3 burgers and 2 drinks. A "meal" = burger AND drink → 3 × 2 = 6 meals. "One item" = burger OR drink → 3 + 2 = 5 choices.

## 1.2 The rules (Week 15 slides, Rosen §6.1)
- **Product rule:** "A procedure can be broken down into a sequence of two tasks. There are n₁ ways to do the first task and n₂ ways to do the second task. Then there are n₁·n₂ ways to do the procedure." In sets: |A₁ × A₂ × ⋯ × Aₘ| = |A₁|·|A₂|⋯|Aₘ|.
- **Sum rule:** "If a task can be done either in one of n₁ ways or in one of n₂ ways, where none of the set of n₁ ways is the same as any of the n₂ ways, then there are n₁ + n₂ ways." In sets: |A ∪ B| = |A| + |B| when A ∩ B = ∅.
- **Subtraction rule (inclusion–exclusion):** if the two ways can overlap, total = n₁ + n₂ − (ways common to both). |A ∪ B| = |A| + |B| − |A ∩ B|.
- **Complement trick** [a use of the subtraction rule]: **"at least one" = all − none.**
- **Division rule:** "There are n/d ways to do a task if it can be done in n ways, and for every way w exactly d of the n ways correspond to way w." (Used when you have counted each answer d times.)

## 1.3 Why they are true
- Product: for each of the n₁ first choices there are n₂ second choices, so the total is n₂ + n₂ + ⋯ (n₁ times) = n₁n₂. Draw a tree: n₁ branches, each splitting into n₂.
- Sum: two disjoint piles; counting both piles counts each object once.
- Subtraction: objects in both piles were counted twice, so remove them once.
- Division: if every arrangement appears exactly d times in your list of n, there are n/d different ones.

## 1.4 Worked examples (exam style)

**Example 1.1 (slides; Rosen §6.1 Ex 30 = A3 Q20(a))** Plates are either 3 letters followed by 3 digits **or** 4 letters followed by 2 digits. How many plates?
*Thinking:* two formats that cannot be the same plate (different numbers of letters) → sum rule; inside each format, position by position → product rule.
- 3L3D: 26³·10³ = 17,576,000 (product rule)
- 4L2D: 26⁴·10² = 45,697,600 (product rule)
- Total = 17,576,000 + 45,697,600 = **63,273,600** (sum rule, disjoint formats)

*Pattern to remember:* "either format X or format Y" → add; inside a format → multiply.

**Example 1.2 (Rosen §6.1 Ex 17 style = A3 Q17)** How many strings of five lowercase letters contain the letter *a* at least once?
*Thinking:* "at least once" has many cases (1 a, 2 a's, …). The complement "no a" is one case.
- All strings: 26⁵ = 11,881,376 (product rule)
- Strings with no a: 25⁵ = 9,765,625 (product rule, 25 letters allowed)
- At least one a: 26⁵ − 25⁵ = **2,115,751** (complement / subtraction rule)

**Wrong approach:** "choose the position of a (5 ways) × 26⁴ for the rest" = 5·26⁴. This counts "aabcd" twice (once with a in position 1, once in position 2). Overcounting.
*Pattern to remember:* "at least one" → total − none.

**Example 1.3 (slides; Rosen §6.1 Example 18)** How many bit strings of length 8 start with 1 **or** end with 00?
- Start with 1: 2⁷ = 128. End with 00: 2⁶ = 64. Both: 2⁵ = 32.
- Total = 128 + 64 − 32 = **160** (subtraction rule). Brute force check: 160.

**Example 1.4 (past paper, M2S24 Q1(e), 2 marks)** "You have a computer with eight empty slots for interface cards, two parallel ports for printers, and four serial ports for modems, scanners, or mice. Suppose you have three interface cards, one printer, one mouse, and one modem. In how many ways can you connect them to your computer?"
*Thinking:* three independent jobs done one after another → product rule. Inside each job, distinct devices go into distinct places (order matters) → permutations.
*Assumption line (write it):* the 3 cards are different, each slot/port takes one device.
- Cards into slots: P(8, 3) = 8·7·6 = 336 (1st card 8 choices, 2nd 7, 3rd 6)
- Printer into a parallel port: 2
- Mouse and modem into serial ports: P(4, 2) = 4·3 = 12
- Total = 336 × 2 × 12 = **8064** (product rule). Brute-force check: 8064.

**Example 1.5 (slides, nested loops)** `for i = 5 to 50, for j = 10 to 20` → inner loop runs (50 − 5 + 1)(20 − 10 + 1) = 46 × 11 = **506** times. If the inner loop is `for j = 1 to i` with i = 1..4, use the **sum** 1 + 2 + 3 + 4 = **10**, not a product.

**Example 1.6 (slides; Rosen §6.1 Example 20, division rule)** Seat 4 people around a circular table; seatings are the same if everyone has the same left and right neighbours.
- Seats numbered: 4! = 24 orders. Each circular seating appears 4 times (rotate by 0, 1, 2, 3 seats).
- 24/4 = **6** (division rule). General: **(n − 1)!** for n people in a circle.

## 1.5 Practice — Part 1
1. **Definition:** State the product rule and the sum rule (one line each, including the "disjoint" condition).
2. **Justify (T/F):** "The number of strings of 4 letters containing x is 4·26³." Give a reason.
3. (A3 Q14(c)) An identification kit has 12 hairlines, 40 eyes/eyebrows, 20 noses, 30 mouths, 25 chins, 25 cheeks. How many faces?
4. (Rosen §6.1 Ex 12) How many bit strings have length 6 or less, not counting the empty string?
5. (Rosen §6.1 Ex 28) License plates: 3 digits then 3 letters, **or** 3 letters then 3 digits?
6. (A3 Q22(a)) Bit strings of length 8 that begin with two 1s or end with three 0s.
7. (A3 Q18) (a) Functions from {1, …, n} to {0, 1, 2}? (b) One-to-one functions from a 4-set to a 6-set?
8. (Rosen §6.1 Ex 48) Bit strings of length 7 that begin with two 0s or end with three 1s.
9. (A3 Q21) Officers president, treasurer, secretary from P, Q, R, S; Q cannot be treasurer and P or R must be president. How many ways?
10. (Rosen §6.1 Ex 45) Seat 6 people around a circular table where only "who are my two neighbours" matters (left/right ignored).
11. [New] How many 4-digit PINs (0000–9999) have at least one repeated digit?

### Solutions — Part 1
1. Product rule: if a procedure is a sequence of two tasks with n₁ and n₂ ways, there are n₁n₂ ways. Sum rule: if a task can be done in one of n₁ ways or one of n₂ ways, **and no way is in both lists**, there are n₁ + n₂ ways.
2. **False.** 4·26³ overcounts strings with two or more x's (e.g. "xxab" is counted for position 1 and position 2). Correct count = 26⁴ − 25⁴ = **66,351** (Rosen §6.1 Ex 16).
3. 12·40·20·30·25·25 = **180,000,000** (product rule).
4. 2 + 2² + ⋯ + 2⁶ = **126** (sum rule over lengths, product rule inside each).
5. 26³·10³ + 10³·26³ = **35,152,000** (two disjoint formats, sum rule).
6. 2⁶ + 2⁵ − 2³ = 64 + 32 − 8 = **88** (subtraction rule; "both" fixes 5 bits, leaves 3).
7. (a) **3ⁿ** (each of n elements has 3 images). (b) P(6, 4) = 6·5·4·3 = **360**.
8. 2⁵ + 2⁴ − 2² = 32 + 16 − 4 = **44** (both fixes 5 of 7 bits).
9. Cases on president (sum rule). President P: treasurer ∈ {R, S} (2), secretary from the 2 left (2) → 4. President R: treasurer ∈ {P, S} (2), secretary 2 → 4. **8**.
10. In a row 6! = 720; each circle counted 6 times (rotations) and 2 times (mirror) → 720/12 = **60** (division rule).
11. All PINs 10⁴ = 10,000; all digits different P(10, 4) = 5040; at least one repeat = 10,000 − 5040 = **4960** (complement).

---

# PART 2 — Permutations (order matters, no repetition)

## 2.1 The idea
A permutation is a **line-up**. Picking a president, vice-president and secretary from 15 people is a line-up of 3 out of 15, because "Ali–Sara–Omar" (Ali is president) is a different result from "Sara–Ali–Omar".

## 2.2 Definition and formula (slides; Rosen §6.3 Theorem 1)
- "A **permutation** of a set of distinct objects is an **ordered arrangement** of these objects. An ordered arrangement of r elements of a set is called an **r-permutation**."
- **P(n, r) = n(n − 1)(n − 2)⋯(n − r + 1) = n!/(n − r)!**, for 1 ≤ r ≤ n. P(n, 0) = 1. P(n, n) = n!.

## 2.3 Why
Product rule: the 1st place has n choices, the 2nd n − 1 (one person used), …, the r-th place has n − (r − 1) choices. Multiply r factors.

Tiny check: 2-permutations of {1, 2, 3}: 12, 13, 21, 23, 31, 32 → 6 = P(3, 2) = 3·2. ✓

## 2.4 The "glue" (block) technique
If some letters must appear **together as a fixed string**, glue them into one block and arrange the blocks. If the block's inside order is free (e.g. "two books next to each other, either way"), multiply by the inside arrangements.

## 2.5 Worked examples

**Example 2.1 (slides; Rosen §6.3 Example 5)** 8 runners, gold/silver/bronze, no ties → P(8, 3) = 8·7·6 = **336**.

**Example 2.2 (past paper, S23 Q4(f), 2 marks = Rosen §6.3 Ex 10)** "There are six different candidates for governor of a state. In how many different orders can the names of the candidates be printed on a ballot?"
*Thinking:* all 6 names in a line, order matters → P(6, 6).
P(6, 6) = 6! = 6·5·4·3·2·1 = **720**.

**Example 2.3 (slides; Rosen §6.3 Example 7 = A3 Q35(a))** Permutations of ABCDEFGH containing the string ABC.
Glue ABC → units: [ABC], D, E, F, G, H = 6 units → 6! = **720**. (Inside order fixed: it must read ABC.)

**Example 2.4 (past paper, F23 Q5(e), 2 marks = Rosen §6.3 Ex 22(c))** "How many permutations of the letters ABCDEFGH contain the strings BA and FGH?"
*Thinking:* two fixed strings → two blocks. Do they share a letter? BA uses B, A; FGH uses F, G, H — no overlap, so both blocks can be glued separately.
- Units: [BA], [FGH], C, D, E → 8 − 2 − 3 + 2 = **5 units** (8 letters, 5 of them used inside blocks, 2 blocks added back)
- Arrangements = 5! = **120** (strings are fixed, so no inside factor). Brute-force check over all 40,320 permutations: 120.

*Pattern to remember:* glue each required string; if strings overlap (CAB and BED share B) merge them into one string first (CABED).

**Example 2.5 (A3 Q35(b))** 6 different books on a shelf, two particular books always next to each other.
Glue the two books → 5 units → 5! = 120; the two books can be in 2! orders inside → 2! × 5! = **240**.

**Example 2.6 (A3 Q31)** Batting order of 9 players; the pitcher must bat in one of the last three spots.
Do the restricted person first: pitcher 3 choices; the other 8 fill 8 spots: 8!. Total = 3 × 40,320 = **120,960**.
*Pattern to remember:* place the restricted object first, then the rest.

## 2.6 Practice — Part 2
1. **Definition:** Define an r-permutation and give the formula for P(n, r).
2. **Justify (T/F):** "P(n, r) ≥ C(n, r) for all 0 ≤ r ≤ n." Give a reason.
3. (Rosen §6.3 Ex 9) Win, place, show in a race of 12 horses?
4. (A3 Q27(a)) A society of 18 members chooses president, VP, secretary, treasurer.
5. (Rosen §6.3 Ex 21(c)) Permutations of ABCDEFG containing BA and GF.
6. (Rosen §6.3 Ex 22(e)) Permutations of ABCDEFGH containing CAB and BED.
7. (A3 Q30) 18 women and 14 men: (b) put 6 of the students in a row; (c) all in a row, women on the left and men on the right.
8. (Rosen §6.3 Ex 25(a)–(c)) 100 tickets, 4 different prizes: (a) no restriction (b) ticket 47 wins the grand prize (c) ticket 47 wins one of the prizes.
9. (Rosen §6.1 Ex 47(a)) 6 people including bride and groom in a row; bride next to groom.
10. (Rosen §6.3 Ex 23) 8 men and 5 women in a line so that no two women stand next to each other.

### Solutions — Part 2
1. An ordered arrangement of r elements of a set; P(n, r) = n!/(n − r)!.
2. **True.** P(n, r) = C(n, r)·r! (choose the r objects, then order them), and r! ≥ 1.
3. P(12, 3) = 12·11·10 = **1320**.
4. P(18, 4) = 18·17·16·15 = **73,440**.
5. Units [BA], [GF], C, D, E → 5! = **120**.
6. CAB and BED share B → must be one string CABED. Units [CABED], F, G, H → 4! = **24**.
7. (b) P(32, 6) = **652,458,240**. (c) 18! · 14! (women ordered among themselves, men among themselves; product rule).
8. (a) P(100, 4) = **94,109,400**. (b) 47 fixed as grand prize, other 3 prizes: P(99, 3) = **941,094**. (c) choose which prize 47 wins (4), then P(99, 3): **3,764,376**.
9. Glue bride+groom (2 inside orders), 5 units → 2·5! = **240**.
10. Place men: 8! ways; they create 9 gaps (_M_M_…_M_); choose ordered gaps for 5 distinct women: P(9, 5). 8!·P(9, 5) = 40,320 × 15,120 = **609,638,400**.

---

# PART 3 — Combinations (order does NOT matter)

## 3.1 The idea
A combination is a **team, a hand, a set**. A team {Ali, Sara, Omar} is the same team in any order. So we count line-ups and then **divide out** the r! orderings of each team.

## 3.2 Definition and formula (slides; Rosen §6.3 Theorem 2)
- "An **r-combination** of elements of a set is an **unordered selection** of r elements from the set. Thus, an r-combination is simply a **subset** of the set with r elements."
- **C(n, r) = n!/(r!(n − r)!) = P(n, r)/r!**, for 0 ≤ r ≤ n.
- **C(n, r) = C(n, n − r)** (slides Corollary 2). So C(13, 10) = C(13, 3).

## 3.3 Why we divide by r! (the reason examiners like you to state)
Product rule: P(n, r) = C(n, r) · P(r, r) — first choose which r objects (C(n, r) ways), then line them up (r! ways). So C(n, r) = P(n, r)/r!. Every team was counted r! times in the line-up count; the division rule removes the repeats.

Tiny check: 2-combinations of {a, b, c, d}: ab, ac, ad, bc, bd, cd = 6 = 4·3/2!. ✓

**Why C(n, r) = C(n, n − r):** choosing the r people who go is the same as choosing the n − r who stay (a bijection A ↦ complement of A).

## 3.4 Worked examples

**Example 3.1 (past paper, F23 Q5(f) and S23 Q4(g), 2 marks each = Rosen §6.3 Ex 26(a))** "Thirteen people on a softball team show up for a game. How many ways are there to choose 10 players to take the field?"
*Thinking:* "choose 10 players" — no positions mentioned → order doesn't matter → combination.
C(13, 10) = C(13, 3) = (13·12·11)/(3·2·1) = 1716/6 = **286**.
*Compare (Rosen §6.3 Ex 26(b)):* "assign the 10 **positions**" → order matters → P(13, 10) = 1,037,836,800. (c) at least one of the 3 women: C(13, 10) − C(10, 10) = 286 − 1 = **285** (complement: "no women" = all 10 from the 10 men).

**Example 3.2 (A3 Q36 = Rosen §6.3 Ex 33–34)** 10 men, 15 women, committee of 6.
(a) Same number of men and women → 3 men AND 3 women: C(10, 3)·C(15, 3) = 120 × 455 = **54,600** (product rule).
(b) More women than men → cases (W, M) = (4, 2), (5, 1), (6, 0) (sum rule):
C(15, 4)C(10, 2) + C(15, 5)C(10, 1) + C(15, 6)C(10, 0) = 61,425 + 30,030 + 5,005 = **96,460**.
*Pattern to remember:* "and" between groups → multiply; list the cases → add.

**Example 3.3 (A3 Q28)** Sandwich: 1 of 6 meats, 2 of 4 breads, 2 of 5 cheeses, 3 of 7 condiments.
C(6, 1)·C(4, 2)·C(5, 2)·C(7, 3) = 6·6·10·35 = **12,600**.

**Example 3.4 (A3 Q29(b))** Pizza with no more than 3 of 10 toppings → 0, 1, 2 or 3 toppings:
C(10, 0) + C(10, 1) + C(10, 2) + C(10, 3) = 1 + 10 + 45 + 120 = **176**.

**Example 3.5 (Rosen §6.3 Ex 11)** Bit strings of length 10 with (a) exactly four 1s: choose the positions of the 1s → C(10, 4) = **210**. (b) at most four 1s: C(10,0)+⋯+C(10,4) = **386**. (c) at least four 1s: 2¹⁰ − (C(10,0)+⋯+C(10,3)) = 1024 − 176 = **848**. (d) equal 0s and 1s: C(10, 5) = **252**.
*Pattern to remember:* "bit strings with exactly k ones" = choose the k positions = C(n, k).

**Common wrong approach (overcounting in combinations):** "Committee of 5 from 7 women and 9 men with at least one woman: choose 1 woman (7 ways) then any 4 of the remaining 15: 7·C(15, 4)." This counts a committee with 2 women twice (once for each woman as 'the chosen one'). Right: C(16, 5) − C(9, 5) = 4368 − 126 = **4242** (Rosen §6.3 Ex 30(a)).

## 3.5 Practice — Part 3
1. **Definition:** Define an r-combination. Why is C(n, r) = P(n, r)/r!?
2. **Justify (T/F):** "C(n, r) = C(n, n − r)." Give a one-line reason without algebra.
3. (A3 Q26(b)) 5 electives from 14 courses.
4. (Rosen §6.3 Ex 27) A club of 25: (a) 4-member executive committee (b) president, VP, secretary, treasurer.
5. (A3 Q33) 4 questions on each of 5 topics from pools of 12, 10, 8, 6, 9.
6. (A3 Q34) Squad: 2 keepers, 6 bowlers, 3 all-rounders, 5 batsmen. (a) XI with 1 K, 4 Bo, 2 AR, 4 Ba (b) captain and vice-captain from the XI.
7. (Rosen §6.3 Ex 30(b)) 7 women, 9 men: committee of 5 with at least one woman **and** at least one man.
8. [New] Committee of 5 from 6 CS and 4 EE students with at least 2 EE students.
9. [New] Bit strings of length 10 that start with 1 and contain exactly three 1s.

### Solutions — Part 3
1. An unordered selection of r elements (an r-element subset). Each r-combination can be ordered in r! ways, so P(n, r) = C(n, r)·r!.
2. **True.** Choosing r objects to take is the same as choosing the n − r objects to leave, so the two counts match (complement bijection).
3. C(14, 5) = **2002**.
4. (a) C(25, 4) = **12,650**. (b) P(25, 4) = **303,600** (different offices → order matters).
5. 495 × 210 × 70 × 15 × 126 = **13,752,585,000**.
6. (a) C(2,1)C(6,4)C(3,2)C(5,4) = 2·15·3·5 = **450**. (b) P(11, 2) = **110** (roles differ).
7. All − no woman − no man = C(16, 5) − C(9, 5) − C(7, 5) = 4368 − 126 − 21 = **4221**.
8. All − (0 EE) − (1 EE) = C(10, 5) − C(6, 5) − C(4, 1)C(6, 4) = 252 − 6 − 60 = **186**. (Brute-force: 186.)
9. First bit is 1; place the other two 1s in the remaining 9 positions: C(9, 2) = **36**.

---

# PART 4 — Decision guide and repetition [Added]

The Week 15 slide summary lists "Generalized Permutations and Combinations" but the slides in your zip stop at Pascal's triangle. S24 Q2(d) needs it, so this part comes from **Rosen §6.5** [Added].

## 4.1 Decision flowchart (use it on every counting question)
```
Is it several independent steps?  ── yes → PRODUCT RULE (multiply the steps)
Is it separate cases?             ── yes → SUM RULE (add the cases)
"at least one / at least k"?      ── yes → think COMPLEMENT (total − bad)

For ONE selection of r things from n:
                    ┌──────────────── Does ORDER matter? ───────────────┐
                    │ YES                                            NO │
     Repetition allowed?                                   Repetition allowed?
       YES → nʳ                                              YES → C(n + r − 1, r)
       NO  → P(n, r) = n!/(n − r)!                           NO  → C(n, r)

Arranging n objects with identical copies n₁, n₂, …, nₖ  →  n!/(n₁! n₂! ⋯ nₖ!)
Distributing n distinct objects into boxes of sizes n₁, …, nₖ → n!/(n₁! n₂! ⋯ nₖ!)
People around a circle → (n − 1)!
```
Signal words: "arrange, order, line, ranking, president/secretary, password, code" → order matters. "Choose, select, committee, team, hand, subset, group" → order doesn't.

## 4.2 Rules (Rosen §6.5 Theorems 1–3)
- **r-permutations with repetition:** nʳ (each of r places has n choices). Rosen §6.5 Example 1: strings of length r from 26 letters = 26ʳ.
- **r-combinations with repetition (stars and bars):** C(n + r − 1, r) = C(n + r − 1, n − 1). Picture r stars (the items) and n − 1 bars (dividers between n types).
- **Permutations with indistinguishable objects:** n!/(n₁!n₂!⋯nₖ!). Rosen §6.5 Example 7: SUCCESS (3 S, 2 C, 1 U, 1 E) → 7!/(3!2!1!1!) = **420**.
- **Distinguishable objects into distinguishable boxes** with nᵢ objects in box i: n!/(n₁!n₂!⋯nₖ!) (Rosen §6.5 Theorem 4).

## 4.3 Why stars and bars works
Choosing 4 fruits from {apple, orange, pear}: write ★★|★|★ = 2 apples, 1 orange, 1 pear. Every selection is one string of 4 stars and 2 bars, and every such string is one selection. Strings = choose which 2 of the 6 places are bars = C(6, 2) = **15** (Rosen §6.5 Example 2).

## 4.4 Worked examples

**Example 4.1 (past paper, S24 Q2(d), 2 marks)** "In how many ways can 12 different books be distributed among four children of school, so that each child gets three books."
*Thinking:* books are different, children are different, fixed group sizes → choose child 1's books, then child 2's from what's left, etc. (product rule).
C(12, 3)·C(9, 3)·C(6, 3)·C(3, 3) = 220 · 84 · 20 · 1 = **369,600** = 12!/(3!·3!·3!·3!).
**Wrong approach:** C(12, 3) alone (only gives child 1), or 4¹² (lets a child get any number of books).

**Example 4.2 (Rosen §6.5 Ex 14)** Non-negative integer solutions of x₁ + x₂ + x₃ + x₄ = 17 → n = 4 types, r = 17 stars: C(17 + 4 − 1, 17) = C(20, 3) = **1140**.

**Example 4.3 (Rosen §6.5 Ex 8)** A dozen donuts from 21 varieties (repeats allowed, order irrelevant) → C(21 + 12 − 1, 12) = C(32, 12) = **225,792,840**.

**Example 4.4 [New]** Arrangements of the letters of KARACHI (A twice) → 7!/2! = **2520**.

## 4.5 Practice — Part 4
1. **Justify (T/F):** "The number of ways to choose 3 scoops from 5 flavours, repeats allowed, is C(5, 3)." Give a reason.
2. (Rosen §6.5 Ex 5) Assign 3 jobs to 5 employees if an employee can get more than one job.
3. (Rosen §6.5 Ex 23) 12 distinguishable objects into 6 distinguishable boxes, two per box.
4. (Rosen §6.5 Ex 7) Select 3 unordered elements from a 5-set with repetition.
5. [New] Arrangements of MISSISSIPPI.

### Solutions — Part 4
1. **False.** C(5, 3) = 10 forbids repeats. With repeats: C(5 + 3 − 1, 3) = C(7, 3) = **35**.
2. Each job goes to one of 5 people: 5³ = **125** (order matters: job 1, job 2, job 3; repetition allowed).
3. 12!/(2!)⁶ = **7,484,400**.
4. C(5 + 3 − 1, 3) = C(7, 3) = **35**.
5. 11 letters: M 1, I 4, S 4, P 2 → 11!/(1!4!4!2!) = **34,650**.

---

# PART 5 — Binomial theorem

## 5.1 The idea
(x + y)³ = (x + y)(x + y)(x + y). Every term of the expansion comes from **picking x or y from each bracket**. To get x²y you must pick y from exactly 1 of the 3 brackets: C(3, 1) = 3 ways. So the coefficient of x²y is 3. That is the whole theorem.

## 5.2 The theorem (slides; Rosen §6.4 Theorem 1)
**(x + y)ⁿ = Σ_{j=0}^{n} C(n, j) x^{n−j} y^{j}** = C(n,0)xⁿ + C(n,1)xⁿ⁻¹y + ⋯ + C(n,n)yⁿ.
- There are **n + 1 terms**.
- **The (k)-th term is T_k = C(n, k − 1) x^{n−(k−1)} y^{k−1}** (counting from the first term, j = k − 1). Off-by-one is the usual mark loss.
- With coefficients inside: (ax + by)ⁿ → term = C(n, j)(ax)^{n−j}(by)^{j} = C(n, j)a^{n−j}b^{j} x^{n−j}y^{j}. **Keep the sign:** (3x − 7y) means b = −7.

## 5.3 Why (combinatorial proof, as on the slides)
The terms are x^{n−j}y^{j}. To form x^{n−j}y^{j} we must choose y from exactly j of the n brackets (and x from the rest): C(n, j) ways. So the coefficient is C(n, j).

## 5.4 Pascal's identity and triangle (slides; Rosen §6.4 Theorem 2)
**C(n + 1, k) = C(n, k − 1) + C(n, k)**, n ≥ k ≥ 1.
*Combinatorial proof (slides):* Let T have n + 1 elements, a ∈ T, S = T − {a}. A k-subset of T either contains a (choose the other k − 1 from S: C(n, k − 1)) or does not (choose all k from S: C(n, k)). These cases are disjoint, so sum rule gives C(n + 1, k). ∎
```
n=0            1
n=1           1 1
n=2          1 2 1
n=3         1 3 3 1
n=4        1 4 6 4 1          ← (x+y)⁴ = x⁴ + 4x³y + 6x²y² + 4xy³ + y⁴
n=5      1 5 10 10 5 1
```
**Corollary (slides):** Σ_{k=0}^{n} C(n, k) = 2ⁿ. Proof: put x = y = 1 in the binomial theorem. Combinatorial: both sides count all subsets of an n-set.

## 5.5 Recipe — coefficient of xᵃyᵇ in (px + qy)ⁿ
1. Check a + b = n (otherwise the coefficient is 0).
2. Write the general term C(n, j)(px)^{n−j}(qy)^{j}.
3. Match powers: j = b (power of the *second* term).
4. Coefficient = C(n, b)·p^{a}·q^{b} — keep the sign of q.

## 5.6 Worked examples

**Example 5.1 (past paper, S23 Q4(h), 2 marks)** "What is the co-efficient of x⁷y² in the expansion of (x + 3y)⁹."
General term C(9, j)x^{9−j}(3y)^{j}. y² → j = 2 (and 9 − 2 = 7 ✓).
Coefficient = C(9, 2)·3² = 36 · 9 = **324**.

**Example 5.2 (past paper, S24 Q2(a), 2 marks)** "Find the coefficient of x³y² in the expansion of (3x − 7y)⁵."
View as (3x + (−7y))⁵. General term C(5, j)(3x)^{5−j}(−7y)^{j}. y² → j = 2.
Coefficient = C(5, 2)·3³·(−7)² = 10 · 27 · 49 = **13,230** (positive because (−7)² > 0).

**Example 5.3 (slides; Rosen §6.4 Example 4)** Coefficient of x¹²y¹³ in (2x − 3y)²⁵: j = 13 → C(25, 13)·2¹²·(−3)¹³ = −(25!/(13!12!))·2¹²·3¹³ = **−33,959,763,545,702,400**. Leave it in the factored form in the exam: **−C(25,13)·2¹²·3¹³**.

**Example 5.4 (past paper, M2S24 Q1(f), 2 marks)** "Find the 45th term in the expansion of (a/2 + b/2)¹⁰⁰."
45th term → j = 44.
T₄₅ = C(100, 44)(a/2)^{56}(b/2)^{44} = **C(100, 44)·a⁵⁶b⁴⁴ / 2¹⁰⁰**.
(Check: powers 56 + 44 = 100 ✓; (1/2)⁵⁶·(1/2)⁴⁴ = 1/2¹⁰⁰.)

**Example 5.5 (past paper, F23 Q5(g), 2 marks)** "Find the 51st term in the expansion of (·/2 + ·/2)¹⁰⁰." The PDF text of this part is garbled (it prints "b b" over "(2 + 2)"); it is the same type as M2S24 Q1(f), so read it as (a/2 + b/2)¹⁰⁰ [Likely].
51st term → j = 50: T₅₁ = C(100, 50)(a/2)^{50}(b/2)^{50} = **C(100, 50)·a⁵⁰b⁵⁰ / 2¹⁰⁰** (this is the middle term, since 100 + 1 = 101 terms).

## 5.7 Practice — Part 5
1. **Definition:** State the binomial theorem. How many terms does (x + y)ⁿ have?
2. **Justify (T/F):** "The 5th term of (x + y)¹⁰ contains y⁵." Give a reason.
3. (Rosen §6.4 Ex 1(b)) Expand (x + y)⁴ with the binomial theorem.
4. (Rosen §6.4 Ex 4) Coefficient of x⁵y⁸ in (x + y)¹³.
5. (Rosen §6.4 Ex 6) Coefficient of x⁷ in (1 + x)¹¹.
6. (Rosen §6.4 Ex 7) Coefficient of x⁹ in (2 − x)¹⁹.
7. (Rosen §6.4 Ex 12) Given row 10 of Pascal's triangle 1 10 45 120 210 252 210 120 45 10 1, write row 11.
8. [New] Find the 4th term of (2a + b)⁶.
9. [New] Coefficient of x⁴ in (x − 2)⁷.
10. **Proof:** Prove Σ_{k=0}^{n} C(n, k) = 2ⁿ (two lines).

### Solutions — Part 5
1. (x + y)ⁿ = Σ_{j=0}^{n} C(n, j)x^{n−j}y^{j}; **n + 1** terms.
2. **False.** The 5th term has j = 4, so it contains y⁴ (T₅ = C(10, 4)x⁶y⁴).
3. x⁴ + 4x³y + 6x²y² + 4xy³ + y⁴.
4. C(13, 8) = C(13, 5) = **1287**.
5. C(11, 7) = **330**.
6. (2 + (−x))¹⁹: x⁹ → j = 9: C(19, 9)·2¹⁰·(−1)⁹ = −92,378 × 1024 = **−94,595,072**.
7. 1 11 55 165 330 462 462 330 165 55 11 1 (add neighbours, Pascal's identity).
8. j = 3: C(6, 3)(2a)³b³ = 20 · 8 · a³b³ = **160a³b³**.
9. (x + (−2))⁷: x⁴ → j = 3: C(7, 3)(−2)³ = 35 · (−8) = **−280**.
10. By the binomial theorem with x = y = 1: 2ⁿ = (1 + 1)ⁿ = Σ C(n, k)1^{n−k}1^{k} = Σ C(n, k). ∎

---

# PART 6 — Pigeonhole principle

## 6.1 The idea
11 students, 10 chairs: somebody has to share. You don't know *who*, but you know it **must** happen. Pigeonhole questions ask you to **prove something must happen** or to find the **smallest number that forces it**.

## 6.2 Statements (slides; Rosen §6.2 Theorems 1–2)
- **Pigeonhole principle:** "If k is a positive integer and k + 1 objects are placed into k boxes, then at least one box contains two or more objects."
- **Generalized pigeonhole principle:** "If N objects are placed into k boxes, then there is at least one box containing **at least ⌈N/k⌉ objects**."
- **Minimum number formula:** the smallest N that forces some box to have at least r objects is **N = k(r − 1) + 1**.
- **Corollary (slides):** a function from a set with k + 1 elements to a set with k elements is not one-to-one.

## 6.3 Why (proof by contraposition, slides)
Suppose every box has at most ⌈N/k⌉ − 1 objects. Then the total is at most k(⌈N/k⌉ − 1) < k((N/k + 1) − 1) = N, using ⌈N/k⌉ < N/k + 1. That is fewer than N objects — contradiction. ∎
For the minimum formula: with k(r − 1) objects you can put exactly r − 1 in every box and avoid r; one more object forces a box up to r.

## 6.4 Recipe (write these lines in the exam)
1. **Name the objects** (pigeons) and **the boxes** (pigeonholes). This line carries marks.
2. "At least" question → compute ⌈N/k⌉. "Minimum number to guarantee r" → N = k(r − 1) + 1.
3. **Show the worst case** for minimum questions ("with k(r−1) objects, r − 1 per box avoids r").
4. Conclude in words.

## 6.5 Worked examples

**Example 6.1 (slides; Rosen §6.2 Example 6 = A3 Q25(b))** Minimum class size so that at least 6 students get the same grade (A, B, C, D, F).
Objects = students, boxes = 5 grades, r = 6. N = 5(6 − 1) + 1 = **26**. With 25 students, 5 per grade avoids six.

**Example 6.2 (past paper, S23 Q2(h), 2 marks)** "Find the minimum number of students needed to guarantee that 3 of them have last names which begin with the same first letter."
Objects = students, boxes = 26 letters, r = 3. N = 26(3 − 1) + 1 = **53**.
Justification: 52 students could have exactly 2 per letter (no 3 alike); the 53rd forces ⌈53/26⌉ = 3.

**Example 6.3 (past paper, M2S24 Q1(d), 2 marks)** "If there are 451 history students who gave exams in ten rooms, what is the minimum possible number of students in any of the rooms?"
*Reading the wording:* the intended question (generalized pigeonhole) is "**at least how many students must be in some room**" — the fullest room can't have fewer than this [Likely]; write that interpretation line.
Objects = 451 students, boxes = 10 rooms: ⌈451/10⌉ = ⌈45.1⌉ = **46**. Some room has at least 46 students (if all had ≤ 45, total ≤ 450 < 451).

**Example 6.4 (past paper, S24 Q2(e), 3 marks = Rosen §6.2 Example 8)** "What is the least number of area codes needed to guarantee that the 25 million phones in a state can be assigned distinct 10-digit telephone numbers? (Numbers are NXX-NXX-XXXX, the first three digits form the area code, N is a digit 2–9, X any digit.)"
*Thinking:* boxes = area codes; how many phones fit in one area code? The other 7 digits NXX-XXXX.
- Numbers per area code: 8·10·10·10·10·10·10 = 8 × 10⁶ = 8,000,000 (product rule).
- Generalized pigeonhole (Rosen's argument): put the 25,000,000 phones (objects) into the 8,000,000 possible 7-digit endings (boxes). Some ending is shared by at least ⌈25,000,000 / 8,000,000⌉ = ⌈3.125⌉ = 4 phones, and phones with the same ending need different area codes → at least **4 area codes**. (Check: 3 area codes give only 24,000,000 < 25,000,000 numbers; 4 give 32,000,000.)

**Example 6.5 (past paper, F23 Q5(h), 2 marks)** "Six young workers received Rs. 1500 wages altogether. Each of them wants to buy a cassette player costing Rs. 320. Prove that at least one of them must wait for the next paycheck to make his purchase."
*Proof (contradiction / pigeonhole-averaging):*
Assume for contradiction that every worker can buy the player now, i.e. each worker received at least Rs. 320.
Then the total wages ≥ 6 × 320 = Rs. 1920.
But the total is Rs. 1500 < 1920. Contradiction.
Hence at least one worker received less than Rs. 320 and must wait. ∎
(Equivalent averaging view: the average wage is 1500/6 = 250 < 320, so someone has at most 250.)

**Example 6.6 (Rosen §6.2 Example 7)** Cards: (a) to guarantee 3 of the same suit → 4 suits, r = 3: 4·2 + 1 = **9**. (b) to guarantee 3 hearts → worst case all 39 non-hearts first, then 3 hearts: **42**. (Note the difference: "same suit" uses pigeonhole; "specific suit" uses worst case.)

## 6.6 Practice — Part 6
1. **Definition:** State the generalized pigeonhole principle.
2. **Justify (T/F):** "Among any 13 people, two were born in the same month." Give the reason.
3. (A3 Q24(a)) Show that in a class of 55 students at least 3 have last names starting with the same letter.
4. (A3 Q25(a)) 124 students, 10 possible grades: at least how many get the same grade?
5. (Rosen §6.2 Ex 3) 12 brown, 12 black socks, drawn in the dark: (a) how many to be sure of two of the same colour? (b) two black socks?
6. (Rosen §6.2 Ex 9) Minimum students, each from one of 50 states, to guarantee at least 100 from the same state?
7. (Rosen §6.2 Ex 35 / A3 Q24(c) style) 38 time periods, 677 classes: how many rooms are needed?
8. (Rosen §6.2 Ex 15) How many numbers must be selected from {1, 2, 3, 4, 5, 6} to guarantee a pair adding up to 7?
9. (Rosen §6.2 Ex 5) Show that among any 5 integers, two have the same remainder when divided by 4.
10. [New] How many numbers must be picked from {1, 2, …, 20} to guarantee two of them add up to 21?

### Solutions — Part 6
1. If N objects are placed into k boxes, some box contains at least ⌈N/k⌉ objects.
2. **True.** 13 people (objects) into 12 months (boxes); 13 > 12, so some month has ⌈13/12⌉ = 2.
3. Objects 55, boxes 26: ⌈55/26⌉ = 3 (26·2 = 52 < 55). ∎
4. ⌈124/10⌉ = **13**.
5. (a) 2 colours, r = 2: 2·1 + 1 = **3**. (b) worst case 12 brown first: 12 + 2 = **14**.
6. 50(100 − 1) + 1 = **4951**.
7. Room-period slots: 38r ≥ 677 ⇒ r ≥ ⌈677/38⌉ = **18** (38·17 = 646 < 677). (State the assumption: one class per room per period.)
8. Boxes are the pairs {1,6}, {2,5}, {3,4} (3 boxes). Picking 3 can avoid it (one from each pair, e.g. 1, 2, 3), but 4 numbers put two in the same pair → **4**. (Brute force: 4.)
9. Objects 5 integers, boxes = the 4 remainders 0, 1, 2, 3. 5 > 4 → two share a remainder. ∎
10. Pairs {1,20}, {2,19}, …, {10,11} → 10 boxes. 10 numbers (one per pair) avoid it; **11** guarantee it. (Brute force: 11.)

---

# PART 7 — Traps, full-mark layout, mixed test, cheat sheet

## 7.1 Traps examiners use
1. **Order vs no order.** "Choose 10 players" = C; "assign 10 positions" = P (Rosen §6.3 Ex 26 a vs b). Look for roles (president, captain, 1st/2nd prize).
2. **"At least one"** → complement. Direct "pick one, then anything" overcounts.
3. **k-th term off-by-one:** k-th term uses j = k − 1.
4. **Signs in binomials:** (3x − 7y) → (−7)ʲ. Odd j gives a negative coefficient.
5. **Overlapping strings** (CAB, BED) must be merged before gluing.
6. **Inner loop depends on i** → sum, not product.
7. **Circular seating:** divide by n (and by 2 more if left/right doesn't matter).
8. **Pigeonhole "minimum to guarantee"** is k(r − 1) + 1, not k·r. "Specific box" (three hearts) uses the worst case instead.
9. **Identical objects** (letters of SUCCESS, identical books) → divide by the factorials of the repeats.
10. **Inclusive counts:** "for i = 5 to 50" runs 50 − 5 + 1 = 46 times.

## 7.2 How a full-mark 2-mark counting answer looks
```
Order matters? No (a team).  Repetition? No.  → combinations.      ← 1 line of reasoning (method mark)
C(13, 10) = 13!/(10!·3!) = (13·12·11)/(3·2·1) = 286.               ← formula + substitution + value
∴ 286 ways.                                                         ← answer in words
```
For pigeonhole: "Objects = …, boxes = …, by the generalized pigeonhole principle at least ⌈N/k⌉ = … ". For binomial: write the general term, the value of j, then the coefficient.

**Time guide:** a 2-mark counting part should take 3–4 minutes. Do these early — they are the fastest marks in the paper.

## 7.3 Mixed test (25 minutes, 8 × 2 marks) [New, instructor style]
1. In how many ways can a president, VP and secretary be chosen from 20 members?
2. How many 4-character passwords made of uppercase letters and digits contain at least one digit?
3. A committee of 4 is chosen from 7 men and 5 women. How many committees contain at least one woman?
4. How many ways can 5 boys and 3 girls stand in a line if the 3 girls must stand together?
5. Find the coefficient of x⁴ in (x − 2)⁷, and the 4th term of (2a + b)⁶.
6. How many positive integers not exceeding 200 are divisible by 3 or 5?
7. Find the minimum number of people needed to guarantee that 4 of them were born in the same month.
8. How many license plates have 2 letters followed by 3 digits with no letter or digit repeated?

### Solutions — mixed test
1. Roles differ → P(20, 3) = 20·19·18 = **6840**.
2. All 36⁴ − letters only 26⁴ = 1,679,616 − 456,976 = **1,222,640**.
3. C(12, 4) − C(7, 4) = 495 − 35 = **460**.
4. Glue the girls: 6 units → 6!, girls inside the block 3! → 720 × 6 = **4320**.
5. j = 3: C(7, 3)(−2)³ = **−280**; T₄: j = 3: C(6, 3)(2a)³b³ = **160a³b³**.
6. ⌊200/3⌋ + ⌊200/5⌋ − ⌊200/15⌋ = 66 + 40 − 13 = **93** (inclusion–exclusion).
7. Boxes 12 months, r = 4: 12·3 + 1 = **37**.
8. P(26, 2)·P(10, 3) = 650 × 720 = **468,000**.

## 7.4 Cheat sheet (night before)
```
PRODUCT rule = steps (AND) → ×        SUM rule = disjoint cases (OR) → +
SUBTRACTION: |A∪B| = |A|+|B|−|A∩B|     "AT LEAST ONE" = total − none
DIVISION: each answer counted d times → n/d ; circle of n people = (n−1)!  (÷2 more if no left/right)

            order matters      order doesn't
no rep      P(n,r)=n!/(n−r)!   C(n,r)=n!/(r!(n−r)!)
rep         nʳ                 C(n+r−1, r)            [Added, Rosen §6.5]
identical letters: n!/(n₁!n₂!…)   12 books → 4 kids × 3 = 12!/(3!)⁴ = 369,600
C(n,r) = C(n,n−r) ; C(n,r) = P(n,r)/r!
GLUE: required string = 1 block (× inside orders if free); merge overlapping strings
LOOPS: independent → product ; j = 1 to i → sum 1+2+…+n

BINOMIAL: (x+y)ⁿ = Σ C(n,j) x^{n−j} y^j , n+1 terms, k-th term j = k−1
  coef of xᵃyᵇ in (px+qy)ⁿ = C(n,b) pᵃ qᵇ  (keep sign of q)
  PASCAL: C(n+1,k) = C(n,k−1)+C(n,k) ;  Σ C(n,k) = 2ⁿ

PIGEONHOLE: N objects, k boxes → some box ≥ ⌈N/k⌉
  minimum to force r in a box: k(r−1)+1   | specific box → worst case
  ALWAYS name objects + boxes.

REPEATS: C(13,10)=286 | 6!=720 | BA & FGH → 5! = 120 | x⁷y² in (x+3y)⁹ = 324
         x³y² in (3x−7y)⁵ = 13,230 | 3 same initial → 53 | 451/10 → 46
         area codes → 4 | ports → 8064 | wages: 6×320 = 1920 > 1500
```
