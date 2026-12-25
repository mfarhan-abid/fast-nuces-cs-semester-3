# 06 — Proofs: direct, contraposition, contradiction, counterexample, existence, cases

**Weight in finals:** ≈ 8% (F23: 8 marks, S23: 8 marks, S24: 2 marks) + Mid 2. Proofs are also inside number theory and induction questions.
**Sources:** Week 15 Proofs slides (cited "Proofs slide #"), Rosen 7e §1.7–1.8, Assignment 3 Q37–45 (checked solutions in `A3-solutions-improved.md`), past papers F23 Q4, S23 Q2(g) and Q4, S24 Q1(e), M2F24 Q1b(iii)(iv).
**Prerequisite:** Logic guide Part 3 (conditional, contrapositive) and Part 5 (¬(p → q) ≡ p ∧ ¬q).

---

## Roadmap

| Part | Concept | Past-paper questions |
|---|---|---|
| 1 | Definitions you must quote | every proof |
| 2 | Direct proof | S23 Q4(c), S24 Q1(e), A3 Q37–38, Q45 |
| 3 | Proof by contraposition | S23 Q4(e), F23 Q4(e), M2F24 Q1b(iv), A3 Q41 |
| 4 | Proof by contradiction | F23 Q4(a) = S23 Q4(d), A3 Q40, Q44 |
| 5 | Disproof by counterexample; existence proofs | F23 Q4(d), S23 Q2(g), A3 Q39, Q42, Q43 |
| 6 | Proof by cases [Added] | S24 Q1(e), M2F24 Q1b(iii) |
| 7 | Choosing a method, traps, mixed test, cheat sheet | all |

---

# PART 1 — Definitions you must quote

## 1.1 The idea
A proof is a **valid argument that shows a statement is always true, not just for examples** (Proofs slide 2). You can't "show" that a number is even by checking cases; you must turn "even" into algebra using its definition, do algebra, and turn it back. **Every proof starts and ends with a definition.**

## 1.2 The definitions (Proofs slide 4, Rosen §1.7)

| Word | Definition (write it like this) |
|---|---|
| **even** | n is even ⇔ n = 2k for some integer k |
| **odd** | n is odd ⇔ n = 2k + 1 for some integer k |
| **divides** | d \| n (d ≠ 0) ⇔ n = d·k for some integer k |
| **rational** | r is rational ⇔ r = a/b for some integers a, b with b ≠ 0 |
| **irrational** | real and not rational |
| **prime** | n > 1 and its only positive divisors are 1 and n |
| **composite** | n > 1 and n = r·s with 1 < r, s < n |
| **perfect square** | n = k² for some integer k |

Facts you may use: sums, differences and products of integers are integers ("closure"). Every integer is even or odd, not both.

## 1.3 Practice — Part 1
1. **Definition.** Define "rational number" and "a divides b".
2. **Justify (T/F).** "0 is even." Use the definition.
3. **Justify (T/F).** "If n = 2k + 1 where k = 1/2, then n is odd."

### Solutions — Part 1
1. r = a/b with a, b integers, b ≠ 0. a | b ⇔ b = ak for some integer k (a ≠ 0).
2. **True:** 0 = 2·0 and 0 is an integer.
3. **False reasoning:** k must be an integer. Here n = 2, which is even.

---

# PART 2 — Direct proof

## 2.1 The idea
To prove p → q: **assume p, walk forward with algebra and definitions, arrive at q** (Proofs slide 6). It works because p → q can only fail when p is true and q is false; you show that this never happens.

## 2.2 Template (fill in the blanks in the exam)
```
Proof (direct). Assume ______ (the hypothesis p).
By the definition of ______, ______ = ______ for some integer k.
Then ______ = ______ = ______          (algebra, one step per line)
        = 2(______) [+ 1]               (factor into the target form)
Since ______ is an integer (closure), ______ is ______ by the definition of ______.
Hence p → q.  ∎
```
**Marks-earning lines:** naming the definition you use (twice), and stating that the bracket is an **integer**.

## 2.3 Worked examples

**Example 2.1 (Proofs slide 7).** The sum of two odd integers is even.
- Let a, b be odd. Then a = 2k + 1, b = 2l + 1 for integers k, l (definition of odd).
- a + b = 2k + 2l + 2 = 2(k + l + 1).
- k + l + 1 is an integer (closure), so a + b is even (definition of even). ∎

**Example 2.2 (Proofs slide 12, Rosen §1.7 Ex 1).** If n is odd, then n² is odd.
- n = 2k + 1 (def. odd). n² = 4k² + 4k + 1 = 2(2k² + 2k) + 1.
- 2k² + 2k is an integer, so n² is odd (def. odd). ∎

**Example 2.3 (Proofs slide 20, Rosen §1.7 Example 2).** If m and n are perfect squares, then mn is a perfect square.
- m = s², n = t² for integers s, t (def. perfect square).
- mn = s²t² = (st)² (commutativity, associativity). st is an integer, so mn is a perfect square. ∎

**Example 2.4 — past paper (S23 Final Q4(c), 2 marks).** Using a direct proof, prove that if n is an integer such that n − 2 is divisible by 3, then n² − 1 is divisible by 3.
- Assume 3 | (n − 2). Then n − 2 = 3k for some integer k (def. divides), so n = 3k + 2.
- n² − 1 = (3k + 2)² − 1 = 9k² + 12k + 4 − 1 = 9k² + 12k + 3 = 3(3k² + 4k + 1).
- 3k² + 4k + 1 is an integer, so 3 | (n² − 1) (def. divides). ∎

**Example 2.5 (A3 Q45).** For all integers z, 5(z² + 2z + 2) − 4z² − 4z − 1 is a perfect square.
- = 5z² + 10z + 10 − 4z² − 4z − 1 = z² + 6z + 9 = (z + 3)². z + 3 is an integer → perfect square. ∎

## 2.4 Practice — Part 2
1. (A3 Q38(b)) Prove the sum of any three consecutive integers is divisible by 3.
2. (A3 Q37(i)) Prove: if a | b and a | c, then a | (b − c).
3. Prove: the product of two odd integers is odd.
4. (A3 Q39(c)) Prove the cube of any rational number is rational.
5. **Justify.** A student proves "the sum of two even numbers is even" by writing 2 + 4 = 6 and 10 + 12 = 22. How many marks, and why?

### Solutions — Part 2
1. n + (n + 1) + (n + 2) = 3n + 3 = 3(n + 1); n + 1 ∈ ℤ → divisible by 3. ∎
2. b = ak, c = al → b − c = a(k − l), k − l ∈ ℤ → a | (b − c). ∎
3. m = 2k + 1, n = 2l + 1 → mn = 4kl + 2k + 2l + 1 = 2(2kl + k + l) + 1 → odd. ∎
4. r = p/q, q ≠ 0 → r³ = p³/q³; p³, q³ ∈ ℤ and q³ ≠ 0 → rational. ∎
5. **Zero.** Examples never prove a "for all" statement; the general case 2k + 2l = 2(k + l) is required.

---

# PART 3 — Proof by contraposition

## 3.1 The idea
Sometimes the hypothesis is awkward to start from ("3n + 2 is odd" → what is n?). The contrapositive ¬q → ¬p is **logically equivalent** to p → q (Logic Part 3.3), so prove that instead. Starting from "n is even" is easy.

## 3.2 Template
```
Proof (by contraposition). The contrapositive of "if p then q" is "if ¬q then ¬p".
We prove the contrapositive directly.
Assume ¬q: ______.
By definition, ______ = ______ for some integer k.
Then ______ = ______ = ______, so ¬p holds: ______.
Since the contrapositive is true and is logically equivalent to the original statement,
the original statement is true.  ∎
```
**Marks-earning lines:** writing the contrapositive explicitly; the final sentence about equivalence. Watch **De Morgan** when q contains "or" / "and".

## 3.3 Worked examples

**Example 3.1 (Proofs slide 23, Rosen §1.7 Ex 3).** If n is an integer and 3n + 2 is odd, then n is odd.
- Contrapositive: if n is even, then 3n + 2 is even.
- n = 2k → 3n + 2 = 6k + 2 = 2(3k + 1), 3k + 1 ∈ ℤ → even. ∎

**Example 3.2 — past paper (S23 Final Q4(e), 2 marks).** Prove by contraposition: for all integers a and b, if a + b is odd, then a is odd or b is odd.
- Contrapositive: ¬(a odd ∨ b odd) → ¬(a + b odd), i.e. **if a is even and b is even, then a + b is even** (De Morgan).
- a = 2k, b = 2l → a + b = 2(k + l), k + l ∈ ℤ → even. ∎

**Example 3.3 — past paper (F23 Final Q4(e), 2 marks; Rosen §1.7 Example 4).** If n = ab (a, b positive integers), then a ≤ √n or b ≤ √n.
- Contrapositive: if a > √n **and** b > √n, then n ≠ ab (De Morgan).
- a > √n and b > √n → ab > √n·√n = n (multiply inequalities of positive numbers) → ab ≠ n. ∎
- (This is why a composite n always has a factor ≤ √n, NT slide 29.)

**Example 3.4 — past paper (M2F24 Q1b(iv), 2 marks).** If x² − 6x + 5 is even, then x is odd. (Hint: contraposition.)
- Contrapositive: if x is even, then x² − 6x + 5 is odd.
- x = 2k → x² − 6x + 5 = 4k² − 12k + 5 = 2(2k² − 6k + 2) + 1 → odd. ∎

## 3.4 Practice — Part 3
1. (A3 Q41(b)) For all integers n, if 5n + 3 is even then n is odd.
2. (A3 Q41(c)) For all integers m, n, if mn is even then m is even or n is even.
3. If n² is even, then n is even.
4. **Justify (T/F).** "To prove p → q by contraposition, assume q and prove p." Give a reason.

### Solutions — Part 3
1. Contrapositive: n even → 5n + 3 odd. n = 2k → 10k + 3 = 2(5k + 1) + 1 → odd. ∎
2. Contrapositive: m odd and n odd → mn odd. m = 2k + 1, n = 2l + 1 → mn = 2(2kl + k + l) + 1 → odd. ∎
3. Contrapositive: n odd → n² odd (Example 2.2). ∎
4. **False.** That proves the converse q → p. Contraposition assumes ¬q and proves ¬p.

---

# PART 4 — Proof by contradiction

## 4.1 The idea
Assume the statement is **false** and show this leads to nonsense (like 1 = 0, or "even = odd"). Since a statement is either true or false, it must be true (Proofs slides 27–28).

For "p → q": assume **p ∧ ¬q** (because ¬(p → q) ≡ p ∧ ¬q).
For "there are no x with …": assume **there is** such an x.
For "x is irrational": assume x **is** rational, x = a/b.

## 4.2 Template
```
Proof (by contradiction). Suppose, for contradiction, that ______ (negation of the statement).
Then ______ = ______ for some integers ______.            (definitions)
… algebra …
This gives ______, which contradicts ______ (a known fact / the assumption).
Therefore our supposition is false, and ______ (the statement) is true.  ∎
```
**Marks-earning lines:** "Suppose, for contradiction, …"; naming **what** is contradicted.

## 4.3 Worked examples

**Example 4.1 — past paper (F23 Final Q4(a) and S23 Final Q4(d) — asked twice).** There are no integers x and y such that x² = 4y + 2.
- Suppose, for contradiction, that integers x, y exist with x² = 4y + 2.
- 4y + 2 = 2(2y + 1) is even, so x² is even, so **x is even** (if x were odd, x² would be odd, Example 2.2).
- Write x = 2k: 4k² = 4y + 2 → 2k² = 2y + 1.
- Left side is even, right side is odd. **An integer cannot be both even and odd** → contradiction.
- Hence no such integers exist. ∎

**Example 4.2 (Rosen §1.7 Example 10).** √2 is irrational.
- Suppose √2 = a/b with integers a, b, b ≠ 0, **in lowest terms** (no common factor).
- 2 = a²/b² → a² = 2b² → a² even → a even, a = 2c.
- 4c² = 2b² → b² = 2c² → b even.
- a and b are both even, contradicting "lowest terms". Hence √2 is irrational. ∎

**Example 4.3 (A3 Q40(a)).** If n is odd and m is even, then n + m is odd.
- Suppose n odd, m even, and n + m even: n = 2k + 1, m = 2l, n + m = 2p.
- 2k + 1 + 2l = 2p → 1 = 2(p − k − l) → 1 is even. Contradiction. ∎

**Example 4.4 (A3 Q44(a)).** 5 − 3√2 is irrational (given √2 irrational).
- Suppose 5 − 3√2 = p/q (q ≠ 0). Then √2 = (5q − p)/(3q), a ratio of integers with 3q ≠ 0 → √2 rational. Contradiction. ∎

## 4.4 Practice — Part 4
1. (A3 Q40(b)) For any integer a and any integer d > 1, if d | a then d ∤ (a + 1).
2. (A3 Q44(b)) √3 + √5 is irrational (you may use: √15 is irrational).
3. Prove there is no largest integer.
4. **Justify.** In Example 4.1, why is "x² even ⇒ x even" allowed?

### Solutions — Part 4
1. Suppose d | a and d | (a + 1): a = dk, a + 1 = dl → 1 = d(l − k) → d | 1 → d ≤ 1, contradicting d > 1. ∎
2. Suppose √3 + √5 = r rational → 8 + 2√15 = r² → √15 = (r² − 8)/2 rational. Contradiction. ∎
3. Suppose N is the largest integer. N + 1 is an integer and N + 1 > N. Contradiction. ∎
4. It is the contrapositive of "x odd ⇒ x² odd" (Example 2.2), which was proved directly.

---

# PART 5 — Disproof by counterexample; existence proofs

## 5.1 The idea
- To show "**for all** x, P(x)" is **false**, one counterexample is enough (Proofs slide 34).
- To prove "**there exists** x with P(x)", one example is enough (constructive existence proof).
Papers say **"prove or disprove"**: test small values **first**. Many such statements in your papers are false.

## 5.2 Template
```
Disproof. The statement claims ______ for all ______.
Take ______ = ______. Then ______ = ______, which is not ______.
So the statement is false.  ∎
```
Always **compute** the counterexample fully, so the marker sees it fail.

## 5.3 Worked examples

**Example 5.1 — past paper (F23 Final Q4(d), 2 marks).** Prove or disprove: for every prime p, 2p + 1 is prime.
- Test: p = 2 → 5 ✓, p = 3 → 7 ✓, p = 5 → 11 ✓, **p = 7 → 15 = 3·5** ✗.
- **Disproof:** p = 7 is prime but 2p + 1 = 15 is composite. ∎

**Example 5.2 — past paper (S23 Final Q2(g), 2 marks).** Prove or disprove by counterexample: for every positive integer n, n! ≤ n².
- n = 1: 1 ≤ 1 ✓; n = 2: 2 ≤ 4 ✓; n = 3: 6 ≤ 9 ✓; **n = 4: 24 > 16** ✗.
- **Disproof:** n = 4 is a counterexample. ∎

**Example 5.3 (A3 Q42).** Counterexamples: (i) n + 4 prime for every prime n → n = 5 gives 9. (ii) every odd number is prime → 9. (iii) x³ > x for all reals → x = 1/2: 1/8 < 1/2. (iv) n² + n + 41 always prime → n = 40 gives 1681 = 41².

**Example 5.4 (A3 Q39(a)), existence.** There are reals a, b with (a + b)² = a² + b².
- Take a = 0, b = 1: (0 + 1)² = 1 = 0² + 1². ∎

**Example 5.5 (A3 Q43(a)).** Prove or disprove: the sum of two irrational numbers is irrational.
- √2 and −√2 are irrational, but √2 + (−√2) = 0 = 0/1 is rational → **false**. ∎

## 5.4 Practice — Part 5
1. Prove or disprove: for all integers n, n² + n + 1 is prime.
2. (A3 Q43(b)) Prove or disprove: the product of a rational and an irrational number is always irrational.
3. Prove there exists an integer n > 7 such that 2ⁿ − 1 is prime (A3 Q39(b)) — which n would you try, and why is it enough to give one?
4. **Justify (T/F).** "Three examples where a statement works prove it for all n."

### Solutions — Part 5
1. **False:** n = 4 → 21 = 3·7.
2. **False as stated:** 0 · √2 = 0 is rational. (True for every nonzero rational.)
3. n = 13: 2¹³ − 1 = 8191 is prime (no prime ≤ 90 divides it; see A3 solutions). An existence statement needs just one example.
4. **False.** A universal statement needs a general proof; examples can only disprove (by a counterexample).

---

# PART 6 — Proof by cases [Added]

## 6.1 The idea
When the argument depends on **which kind** of number you have, split into cases that **cover everything** (even / odd; positive / negative; remainder 0, 1, 2 mod 3) and prove each one.

## 6.2 Template
```
Proof (by cases). Every integer n is either even or odd.
Case 1: n even, n = 2k. … ⇒ conclusion.
Case 2: n odd, n = 2k + 1. … ⇒ conclusion.
The cases cover all integers, so the statement holds.  ∎
```

## 6.3 Worked examples

**Example 6.1 — past paper (S24 Final Q1(e), 2 marks).** Prove or disprove: x² − x is an even integer for all x ∈ ℤ.
- **True.** x² − x = x(x − 1).
- Case 1: x even, x = 2k → x(x − 1) = 2k(2k − 1) = 2[k(2k − 1)] → even.
- Case 2: x odd, x = 2k + 1 → x(x − 1) = (2k + 1)(2k) = 2[k(2k + 1)] → even.
- Both cases give an even number. ∎ (One-line version: x and x − 1 are consecutive, so one of them is even.)

**Example 6.2 — past paper (M2F24 Q1b(iii), 2 marks).** Let m, n ∈ ℤ. Prove or disprove: if mn is odd, then m + n is even.
- **True.** First: mn odd ⇒ m and n are both odd (contrapositive of A3 Q41(c): if m or n is even, mn is even).
- So m = 2k + 1, n = 2l + 1 → m + n = 2(k + l + 1) → even. ∎

## 6.4 Practice — Part 6
1. Prove n² + n is even for every integer n.
2. Prove |xy| = |x||y| for real x, y (cases on signs) — outline the four cases.
3. **Justify.** Why must the cases "cover everything"?

### Solutions — Part 6
1. n² + n = n(n + 1); one of two consecutive integers is even (cases as in Example 6.1). ∎
2. x ≥ 0, y ≥ 0: |xy| = xy = |x||y|. x ≥ 0, y < 0: |xy| = −xy = x(−y) = |x||y|. x < 0, y ≥ 0: symmetric. x < 0, y < 0: |xy| = xy = (−x)(−y) = |x||y|. ∎
3. If a case is missing, the statement might fail there, so the proof would not cover all values.

---

# PART 7 — Putting it together

## 7.1 Which method? (decision guide)
```
Statement "∀ … , P"?  Try small cases first.
 ├─ a case fails ──────────────────────────► COUNTEREXAMPLE (disprove)
 └─ looks true:
     "∃ x …"? ──────────────────────────────► give one example (existence)
     "no x / irrational / infinitely many"? ► CONTRADICTION
     p → q with an easy hypothesis? ────────► DIRECT
     hypothesis awkward (3n+2 odd, n² even, sum odd)? ─► CONTRAPOSITION
     depends on even/odd, sign, remainder? ──► CASES
     "for all n ≥ 1" with a sum / divisibility? ─► INDUCTION (next guide)
```
If the question **names** the method ("using contradiction"), you must use it.

## 7.2 Traps
1. Proving with examples (zero marks).
2. Contraposition: forgetting De Morgan ("a odd **or** b odd" → "a even **and** b even").
3. Contradiction: assuming the wrong negation (for p → q assume p ∧ ¬q, not ¬p).
4. Using the same letter k for two different numbers: write a = 2k, b = 2l.
5. Not saying "k + l is an integer".
6. Counterexample not checked numerically.
7. Proving the converse by mistake.

## 7.3 Mixed test (25 minutes)
1. Direct: if n is odd then n² − 1 is divisible by 8? (Hint: (2k + 1)² − 1 = 4k(k + 1), and k(k + 1) is even.)
2. Contraposition: if n² + 5 is odd then n is even.
3. Contradiction: there is no rational r with r² = 3 … (outline only, same as √2).
4. Prove or disprove: for every integer n, n³ − n is divisible by 3. (Cases on n mod 3.)
5. Prove or disprove: if a | bc then a | b or a | c.

### Solutions — mixed test
1. n = 2k + 1 → n² − 1 = 4k² + 4k = 4k(k + 1); k(k + 1) = 2m (consecutive) → n² − 1 = 8m. ∎
2. Contrapositive: n odd → n² + 5 even. n = 2k + 1 → 4k² + 4k + 6 = 2(2k² + 2k + 3). ∎
3. Suppose r = a/b in lowest terms, a² = 3b² → 3 | a² → 3 | a (cases on a mod 3) → a = 3c → b² = 3c² → 3 | b. Both divisible by 3, contradiction. ∎
4. **True.** n³ − n = (n − 1)n(n + 1), three consecutive integers, one is divisible by 3. Or cases n = 3k, 3k + 1, 3k + 2: each makes one factor a multiple of 3. ∎
5. **False:** a = 4, b = 2, c = 2: 4 | 4 but 4 ∤ 2.

## 7.4 Cheat sheet
```
DEFINITIONS: even 2k | odd 2k+1 | d|n ⇔ n = dk | rational a/b, b≠0 | perfect square k²
DIRECT: assume p → definitions → algebra → factor into 2(…)/2(…)+1/d(…) → "integer" → q
CONTRAPOSITION: write ¬q → ¬p (De Morgan!) → prove directly → "equivalent, so original true"
CONTRADICTION: "Suppose, for contradiction, p ∧ ¬q" → reach even=odd / 1=0 / lowest terms broken
COUNTEREXAMPLE: test n = 1,2,3,4,5,… ; show the failing value fully computed
EXISTENCE: one explicit example
CASES: even/odd (or mod 3) — cover everything
REPEATS: x² = 4y+2 (contradiction) | 2p+1 prime (p=7) | n! ≤ n² (n=4) | a+b odd ⇒ a or b odd
```
