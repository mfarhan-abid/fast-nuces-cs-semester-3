# 01 — Sequences & Series (rebuilt: balanced explanation + practice)

**Weight in finals:** ≈ 2.5% (one or two 2-mark parts per paper), but it feeds Induction and Recurrence.
**Sources:** Week 09 slides "Sequence and Series", Rosen 7e §2.4, 30-Minute Quiz Guide p.1, past papers F23, S23, M2F24. Every number in this guide was checked by a Python script.

---

## Roadmap — read the parts in this order

| Part | Concept | What the exam asks |
|---|---|---|
| 1 | What a sequence is | List terms from a formula; definition / true-false |
| 2 | Finding the rule and the next term | "Find the next term", "find a formula" |
| 3 | Arithmetic progression (AP) | n-th term, which term, term from two given terms |
| 4 | Geometric progression (GP) | n-th term, ratio and first term from two given terms |
| 5 | Sigma (Σ) notation | Write a sum in Σ form, expand a Σ, count terms |
| 6 | Finding sums (series) | AP sum, GP sum, standard formulas, "divisible by 3 or 7" |
| 7 | Exam layout, traps, mixed test, cheat sheet | Everything together |

Each part has the same layout: **Idea → Definition / rule → Why it is true → Worked examples (the way the exam asks) → Past-paper question → Your practice → Solutions.** Finish one part before opening the next.

---

# PART 1 — What a sequence is

## 1.1 The idea
A sequence is a **numbered list**. Think of a class attendance register: roll number 1, roll number 2, roll number 3, … Each position has exactly one student. In a sequence, each position n has exactly one value, called aₙ.

```
position n :   1    2    3    4    5   …
               ↓    ↓    ↓    ↓    ↓
value aₙ   :   1    4    9   16   25   …     (aₙ = n²)
```

## 1.2 Definition (Week 09 slide 4, Rosen §2.4 Def 1)
> **A sequence is a function from a subset of the integers (usually {0, 1, 2, …} or {1, 2, 3, …}) to a set S.** We write aₙ for the image of n and call aₙ a **term** of the sequence. The whole sequence is written {aₙ}.

Two consequences you can use as justification in T/F questions:
- Because it is a **function**, each position has exactly **one** value.
- A function may repeat outputs, so **values can repeat**. Example: cₙ = 1 + (−1)ⁿ gives 2, 0, 2, 0, … (Week 09 slide 8). An infinite sequence can have only finitely many different values.

**Starting index.** Some sequences start at n = 0, others at n = 1. Always write which one ("for n ≥ 0").

## 1.3 Worked examples — "list the terms"

**Example 1.1 (Week 09 slide 7).** List the first four terms of bⱼ = 1 + 2ʲ, j ≥ 0.
- *What is asked?* Substitute j = 0, 1, 2, 3.
- b₀ = 1 + 2⁰ = 1 + 1 = **2**
- b₁ = 1 + 2¹ = **3**
- b₂ = 1 + 2² = **5**
- b₃ = 1 + 2³ = **9**

**Example 1.2 (Rosen §2.4 Ex 1).** aₙ = 2·(−3)ⁿ + 5ⁿ. Find a₀, a₁, a₄, a₅.
- a₀ = 2·1 + 1 = **3** (any number to the power 0 is 1)
- a₁ = 2·(−3) + 5 = **−1**
- a₄ = 2·81 + 625 = **787** ((−3)⁴ is positive: even power)
- a₅ = 2·(−243) + 3125 = **2639** ((−3)⁵ is negative: odd power)

**Pattern to remember:** put negative bases in brackets. Even power → positive, odd power → negative.

## 1.4 Your practice — Part 1
1. (Rosen §2.4 Ex 2) Find a₈ if aₙ equals: (a) 2ⁿ⁻¹ (b) 7 (c) 1 + (−1)ⁿ (d) −(−2)ⁿ.
2. (Rosen §2.4 Ex 4) Find a₀, a₁, a₂, a₃ if aₙ equals: (a) (−2)ⁿ (b) 3 (c) 7 + 4ⁿ (d) 2ⁿ + (−2)ⁿ.
3. **Definition question.** State the definition of a sequence.
4. **Justify (T/F).** "An infinite sequence must take infinitely many different values." True or false? Give a reason.
5. **Justify (T/F).** "In a sequence, position 3 can have two different values." True or false? Give a reason.

### Solutions — Part 1
1. (a) 2⁷ = **128** (b) **7** (constant sequence) (c) 1 + 1 = **2** (d) −(−2)⁸ = **−256**.
2. (a) 1, −2, 4, −8 (b) 3, 3, 3, 3 (c) 8, 11, 23, 71 (d) 2, 0, 8, 0.
3. A sequence is a function from a subset of the integers (usually {0,1,2,…} or {1,2,3,…}) to a set S; aₙ denotes the image of n and is called a term.
4. **False.** A sequence is a function, and a function may repeat values. Counterexample: cₙ = 1 + (−1)ⁿ takes only the values 0 and 2.
5. **False.** A sequence is a function, so each input n has exactly one image aₙ.

---

# PART 2 — Finding the rule and the next term

## 2.1 The idea
The examiner shows a few terms and asks for the next one or for a formula. You are a detective: test the common patterns in a fixed order until one fits.

## 2.2 The method (memorise this order)
1. **Differences** (subtract neighbours). All equal → **AP** (Part 3).
2. **Ratios** (divide neighbours). All equal → **GP** (Part 4).
3. **Second differences** (differences of the differences). All equal → a **quadratic** an² + bn + c.
4. Compare with **known sequences** ± a constant: n², n³, 2ⁿ, 3ⁿ, n!, Fibonacci.
5. Signs alternate → a factor **(−1)ⁿ**.
6. Write the formula **with its starting index**, then test it on the first two terms.

**Sequences to recognise on sight**

| Name | Terms | Formula |
|---|---|---|
| Odd numbers | 1, 3, 5, 7, … | 2n − 1 (n ≥ 1) |
| Squares | 1, 4, 9, 16, … | n² |
| Cubes | 1, 8, 27, 64, … | n³ |
| Powers of 2 | 1, 2, 4, 8, … | 2ⁿ (n ≥ 0) |
| Triangular | 1, 3, 6, 10, … | n(n+1)/2 |
| Factorials | 1, 2, 6, 24, 120, … | n! |
| Fibonacci | 0, 1, 1, 2, 3, 5, 8, … | f₀ = 0, f₁ = 1, fₙ = fₙ₋₁ + fₙ₋₂ (slide 41) |
| Alternating | −1, 1, −1, 1, … | (−1)ⁿ (n ≥ 1) |

## 2.3 Worked examples — "find a formula / next term"

**Example 2.1 (Week 09 slide 6, "Formula game").** Find formulas (n ≥ 1).

| Terms | Test that works | Formula |
|---|---|---|
| 1, 3, 5, 7, 9 | differences all 2 | 2n − 1 |
| −1, 1, −1, 1 | signs alternate | (−1)ⁿ |
| 2, 5, 10, 17, 26 | squares 1, 4, 9, 16, 25 plus 1 | n² + 1 |
| 0.25, 0.5, 0.75, 1 | differences all 0.25 | n/4 |
| 3, 9, 27, 81 | ratios all 3 | 3ⁿ |

**Example 2.2 (Rosen §2.4 Ex 26(a)).** 3, 6, 11, 18, 27, 38, … Find a rule and the next three terms.
- Differences: 3, 5, 7, 9, 11 → not constant.
- Second differences: 2, 2, 2, 2 → quadratic.
- Compare with n²: 1, 4, 9, 16, 25, 36 → every term is 2 more.
- **aₙ = n² + 2 (n ≥ 1).** The listed terms go up to n = 10 (102), so the next three are n = 11, 12, 13: **123, 146, 171**.

**Example 2.3 — past paper (F23 Final Q2(g), 2 marks).** Find the next term: 4, 9, 18, 31, 50, …
- Differences: 5, 9, 13, 19.
- Second differences: 4, 4, 6 → **not constant**.
- [Certain] No polynomial of degree 3 or less fits all five printed terms (checked by computer).
- [Likely] The paper has a misprint. The first second differences are 4, 4, so the intended term was probably **48**, with rule aₙ = 2n² + 3n + 4 (n ≥ 0), and next term **69**.
- **How to write it in the exam:** show the difference table, then one line: "Second differences 4, 4 suggest 50 should be 48; assuming aₙ = 2n² + 3n + 4, the next term is 69." The instructions on that paper allow assumptions, and the method carries the marks.

**Pattern to remember:** always show the difference table. It is your working, and it earns marks.

## 2.4 Your practice — Part 2
1. (Rosen §2.4 Ex 25(e)) 15, 8, 1, −6, −13, −20, −27, … rule + next three terms.
2. (Rosen §2.4 Ex 25(f)) 3, 5, 8, 12, 17, 23, 30, 38, 47, … rule + next three terms.
3. (Rosen §2.4 Ex 26(e), shortened) 0, 2, 8, 26, 80, 242, 728, … rule + next three terms.
4. (Rosen §2.4 Ex 25(g)) 2, 16, 54, 128, 250, 432, 686, … rule + next three terms.
5. **Justify.** Is 1, 1, 2, 3, 5, 8 an arithmetic sequence? Give a reason.

### Solutions — Part 2
1. Differences all −7 → AP, aₙ = 22 − 7n (n ≥ 1). Next: **−34, −41, −48**.
2. Differences 2, 3, 4, 5, … increase by 1 → next differences 10, 11, 12 → **57, 68, 80**.
3. Compare with 3ⁿ: 1, 3, 9, 27, 81 → every term is 1 less → aₙ = 3ⁿ − 1 (n ≥ 0). Next: **2186, 6560, 19682**.
4. Divide by 2: 1, 8, 27, 64, 125 = cubes → aₙ = 2n³ (n ≥ 1). Next: **1024, 1458, 2000**.
5. **No.** An AP needs a constant difference; the differences are 0, 1, 1, 2, 3, which are not constant. (It is the Fibonacci sequence.)

---

# PART 3 — Arithmetic progression (AP)

## 3.1 The idea
Climbing stairs where every step has the same height. You start at height a, and each step adds the same amount d. d can be negative (walking down).

## 3.2 Definition and rule (Week 09 slides 12–13)
> **An arithmetic sequence (AP) is a sequence in which each term after the first is obtained by adding a constant d (the common difference) to the previous term.**

Slide notation (first term is a₁ = a):
> **aₙ = a + (n − 1)d, n ≥ 1**

Two rearrangements you will use:
- **d from two terms:** d = (aⱼ − aᵢ)/(j − i)
- **number of terms:** n = (last − first)/d + 1

Rosen often starts at a₀ and writes aₙ = a + nd. **Same sequence, different labels.** Use the slides' version unless the question gives a₀.

## 3.3 Why the rule is true
a₁ = a, a₂ = a + d, a₃ = a + 2d, a₄ = a + 3d. To reach position n from position 1 you take n − 1 steps, each of size d. So aₙ = a + (n − 1)d.

## 3.4 Worked examples — the four ways the exam asks about an AP

**Type A: find the n-th term (Week 09 slide 15).** 20th term of 3, 9, 15, 21, …
- a = 3, d = 9 − 3 = 6, n = 20.
- a₂₀ = 3 + (20 − 1)·6 = 3 + 114 = **117** (aₙ = a + (n−1)d).

**Type B: find the term from two given terms (Week 09 slide 16).** The 3rd term is 7 and the 8th term is 17. Find the 36th term.
- *Plan:* two unknowns (a, d), two equations → subtract to remove a.
- a + 2d = 7 … (1)
- a + 7d = 17 … (2)
- (2) − (1): 5d = 10 → **d = 2**. Then a = 7 − 4 = **3**.
- a₃₆ = 3 + 35·2 = **73**.

**Type C: how many terms / is a number a term? [New]**
- How many terms are in 7, 11, 15, …, 203? d = 4 → n = (203 − 7)/4 + 1 = 49 + 1 = **50**.
- Is 100 a term of 3, 9, 15, …? Solve 3 + 6(n − 1) = 100 → n − 1 = 97/6, not a whole number → **No, 100 is not a term** (n must be a positive integer).

**Type D: word problem (Week 09 slide 18).** A falling object travels 16 ft in the 1st second, 48 ft in the 2nd, 80 ft in the 3rd, … How far does it fall in the 7th second?
- AP: a = 16, d = 32.
- a₇ = 16 + 6·32 = **208 ft**.
- Careful: "in the 7th second" is **one term**. "In 7 seconds" (total) would be a sum (Part 6).

## 3.5 Your practice — Part 3
1. Find the 15th term of 40, 37, 34, …
2. The 5th term of an AP is 20 and the 12th term is 55. Find a and d. [New]
3. How many terms does 5, 8, 11, …, 32 have?
4. **Justify.** Is 2, 6, 18, 54 an AP? Give a reason using the definition.
5. **Justify (T/F).** "In an AP the common difference cannot be negative." Give a reason.

### Solutions — Part 3
1. a = 40, d = −3 → a₁₅ = 40 + 14(−3) = **−2**.
2. a + 4d = 20, a + 11d = 55 → 7d = 35 → **d = 5, a = 0**.
3. n = (32 − 5)/3 + 1 = **10**.
4. **No.** The differences are 4, 12, 36, not constant, so there is no common difference. (Ratios are constant, so it is a GP.)
5. **False.** The definition only needs d to be constant. Example: 0, −5, −10, −15 has d = −5 (Week 09 slide 12).

---

# PART 4 — Geometric progression (GP)

## 4.1 The idea
Bacteria doubling, money growing with compound interest. Each step **multiplies** by the same factor r.

## 4.2 Definition and rule (Week 09 slides 19–20)
> **A geometric sequence (GP) is a sequence in which each term after the first is obtained by multiplying the previous term by a constant r (the common ratio).**

> **aₙ = a·rⁿ⁻¹, n ≥ 1**

Rosen (start a₀): aₙ = a·rⁿ.

**r from two terms:** r^(j − i) = aⱼ / aᵢ.

## 4.3 Why the rule is true
a₁ = a, a₂ = ar, a₃ = ar², … To reach position n you multiply by r exactly n − 1 times.

## 4.4 Worked examples — the ways the exam asks about a GP

**Type A: n-th term [New].** 5th term of 2, −6, 18, …
- r = −6/2 = −3. a₅ = 2·(−3)⁴ = 2·81 = **162**.

**Type B: which term? [New].** Which term of 3, 6, 12, … is 384?
- 3·2ⁿ⁻¹ = 384 → 2ⁿ⁻¹ = 128 = 2⁷ → n − 1 = 7 → **n = 8** (8th term).

**Type C: two given terms — past paper (M2F24 Q1b(i), 2 marks).** The third term of a geometric sequence is 324 and the sixth term is 96. Find the common ratio and the first term.
- *Plan:* two unknowns (a, r), two equations → **divide** to remove a (for an AP we subtract; for a GP we divide).
- a·r² = 324 … (1)   a·r⁵ = 96 … (2)   (aₙ = a·rⁿ⁻¹)
- (2) ÷ (1): r³ = 96/324 = 8/27 → **r = 2/3**.
- From (1): a = 324 ÷ (2/3)² = 324 · 9/4 = **729**.
- Check by listing: 729, 486, **324**, 216, 144, **96** ✓.

**Type D: word problem (Week 09 slide 25).** Bacteria grow in a GP from 1250 to 10000 in 4 days (a₁ = 1250, a₄ = 10000). Find the daily rate.
- 10000 = 1250·r³ → r³ = 8 → **r = 2**: the count doubles every day.
- Careful with words: doubling is an **increase of 100%** per day (the new count is 200% of the old). The slide writes "200%". In the exam write: "r = 2, so the population doubles daily (increase of 100%, i.e. 200% of the previous day)" so either reading gets the marks.

## 4.5 Your practice — Part 4
1. Find the 7th term of 5, 15, 45, …
2. The 2nd term of a GP is 6 and the 5th term is 162. Find a and r. [New]
3. Which term of 1/2, 1, 2, 4, … is 256?
4. **Justify.** Is 4, 8, 12, 16 a GP? Give a reason.
5. **Justify (T/F).** "Every constant sequence 5, 5, 5, … is both an AP and a GP." Give a reason.

### Solutions — Part 4
1. r = 3 → a₇ = 5·3⁶ = 5·729 = **3645**.
2. ar = 6, ar⁴ = 162 → r³ = 27 → **r = 3**, a = 6/3 = **2**.
3. (1/2)·2ⁿ⁻¹ = 256 → 2ⁿ⁻² = 2⁸ → n − 2 = 8 → **n = 10**.
4. **No.** Ratios are 2, 1.5, 1.33…, not constant. (Differences are all 4, so it is an AP.)
5. **True.** Difference 5 − 5 = 0 is constant (AP with d = 0) and ratio 5/5 = 1 is constant (GP with r = 1).

---

# PART 5 — Sigma (Σ) notation

## 5.1 The idea
A sequence is the list; a **series** is the **total** of the list. Σ is shorthand for "add these up". It works exactly like a for-loop:

```
Σ_{k=L}^{U} f(k)      means      total = 0
                                 for k = L to U:
                                     total = total + f(k)
```
k is the **index**, L the **lower limit**, U the **upper limit**.

## 5.2 Rules
> **Number of terms in Σ_{k=L}^{U} is U − L + 1** (not U − L).

Linearity (you may split and pull out constants):
- Σ (f(k) + g(k)) = Σ f(k) + Σ g(k)
- Σ c·f(k) = c · Σ f(k)
- Σ_{k=L}^{U} c = c·(U − L + 1)  (adding a constant c, U − L + 1 times)

## 5.3 Why "+1"
From 3 to 5 the values are 3, 4, 5: that is 3 numbers, and 5 − 3 = 2. Counting both endpoints adds 1.

## 5.4 Worked examples — the two directions the exam asks

**Type A: expand and evaluate a Σ.**
- Σ_{k=3}^{5} (2k + 1) = 7 + 9 + 11 = **27** (Quiz guide p.1).
- Σ_{j=2}^{5} j² = 4 + 9 + 16 + 25 = **54** [New].
- Σ_{i=1}^{10} 3 = 3·10 = **30** (Rosen §2.4 Ex 29(c)), not 3.

**Type B: write a sum in Σ notation — past paper (S23 Final Q2(e), 2 marks).** Express in sigma notation the sum of the first n terms of 1 + 8 + 27 + 64 + 125 + …
- *What is asked?* Find the general term, then wrap it in Σ.
- 1, 8, 27, 64, 125 = 1³, 2³, 3³, 4³, 5³ → k-th term is k³.
- **Answer: Σ_{k=1}^{n} k³.**
- (The next part, S23 Q2(f), asks you to prove its formula by induction; that is the Induction guide.)

**Type B again [New].** Write 5 + 8 + 11 + … + 32 in Σ form.
- AP with a = 5, d = 3 → general term 5 + 3(k − 1) = 3k + 2.
- Last term 32: 3k + 2 = 32 → k = 10.
- **Σ_{k=1}^{10} (3k + 2).**

## 5.5 Your practice — Part 5
1. How many terms in Σ_{k=7}^{25}?
2. Expand and evaluate Σ_{k=1}^{5} (k + 1) (Rosen §2.4 Ex 29(a)).
3. Write 2 + 4 + 6 + … + 100 in Σ notation.
4. Write 1 − 1/2 + 1/3 − 1/4 + … (first n terms) in Σ notation.
5. **Justify (T/F).** Σ_{k=1}^{n} 2k = 2·Σ_{k=1}^{n} k. Give the rule.

### Solutions — Part 5
1. 25 − 7 + 1 = **19**.
2. 2 + 3 + 4 + 5 + 6 = **20**.
3. **Σ_{k=1}^{50} 2k** (2k = 100 at k = 50).
4. **Σ_{k=1}^{n} (−1)^(k+1) / k** (sign + at k = 1).
5. **True**, by linearity: a constant factor can be taken outside the sum.

---

# PART 6 — Finding sums (series)

## 6.1 Sum of an AP

**Rule.**
> **Sₙ = n(a₁ + aₙ)/2 = n/2 · [2a + (n − 1)d]**

**Why (Gauss's trick).** Write the sum forwards and backwards and add column by column:
```
 S  =  a₁       +  a₂       + … +  aₙ
 S  =  aₙ       +  aₙ₋₁     + … +  a₁
2S  = (a₁+aₙ)   + (a₁+aₙ)   + … + (a₁+aₙ)     ← n equal columns
 S  = n(a₁ + aₙ)/2
```
Every column has the same total because one term goes up by d while the other goes down by d.

**Example 6.1 (Week 09 slide 33).** Cans: 20 on the bottom row, 18 on the next, …, 4 on the top. Total?
- a = 20, d = −2, last = 4 → n: 4 = 20 + (n − 1)(−2) → **n = 9**.
- S₉ = 9(20 + 4)/2 = **108 cans**.

**Example 6.2 [New].** 1 + 2 + … + 100 = 100·101/2 = **5050**.

## 6.2 Sum of a GP

**Rule.**
> **Sₙ = a(rⁿ − 1)/(r − 1) for r ≠ 1; Sₙ = n·a when r = 1.**
> Rosen form (start j = 0): Σ_{j=0}^{n} a·rʲ = a(rⁿ⁺¹ − 1)/(r − 1).

**Why (shift and subtract).**
```
  S = a + ar + ar² + … + arⁿ⁻¹
 rS =     ar + ar² + … + arⁿ⁻¹ + arⁿ
rS − S = arⁿ − a          (all middle terms cancel)
  S = a(rⁿ − 1)/(r − 1)    (allowed because r ≠ 1)
```

**Example 6.3 (Quiz guide p.1).** 3 + 6 + 12 + 24 + 48: a = 3, r = 2, n = 5 → 3(2⁵ − 1)/1 = **93**.

**Example 6.4 (Quiz guide self-test Q2).** Σ_{k=0}^{4} 2·3ᵏ: terms = 4 − 0 + 1 = 5, a = 2, r = 3 → 2(3⁵ − 1)/(3 − 1) = **242**.

**Example 6.5 (Rosen §2.4 Ex 31(a)).** Σ_{j=0}^{8} 3·2ʲ: 9 terms → 3(2⁹ − 1) = **1533**.

## 6.3 Standard sums (Rosen §2.4 Table 2, Quiz guide p.1)

For k = 1 to n:
> **Σ 1 = n  Σ k = n(n+1)/2  Σ k² = n(n+1)(2n+1)/6  Σ k³ = [n(n+1)/2]²**

Use them with linearity to sum any polynomial in k.

**Example 6.6 [New].** Σ_{k=1}^{20} (3k − 1) = 3·Σk − Σ1 = 3·(20·21/2) − 20 = 630 − 20 = **610**.

**Example 6.7 [New].** Σ_{k=1}^{10} k(k + 1) = Σk² + Σk = 385 + 55 = **440**.

## 6.4 Sums that do not start at 1

> **Σ_{k=L}^{U} f(k) = Σ_{k=1}^{U} f(k) − Σ_{k=1}^{L−1} f(k)**  (subtract the part you do not want)

**Example 6.8 (Rosen §2.4 Ex 39).** Σ_{k=100}^{200} k = 200·201/2 − 99·100/2 = 20100 − 4950 = **15150**.
Check as an AP: 101 terms × (100 + 200)/2 = 15150 ✓.

**Example 6.9 (Rosen §2.4 Ex 40).** Σ_{k=99}^{200} k³ = [200·201/2]² − [98·99/2]² = 20100² − 4851² = 404,010,000 − 23,532,201 = **380,477,799**.

## 6.5 "Sum of numbers divisible by p or q" — past paper type

**Method.**
1. Multiples of p in the range form an AP → sum it.
2. Same for q.
3. Multiples of lcm(p, q) were counted twice → sum them.
4. **Answer = S(p) + S(q) − S(lcm)** (inclusion–exclusion).

**Example 6.10 — past paper (S23 Final Q2(d), 2 marks).** Find the sum of numbers between 10 and 50 which are divisible by 3 or 7.
- Range: 11 to 49 ("between" excludes the ends; 10 and 50 are divisible by neither 3 nor 7, so it makes no difference here).
- Multiples of 3: 12, 15, …, 48 → n = (48 − 12)/3 + 1 = 13 → S = 13(12 + 48)/2 = **390**.
- Multiples of 7: 14, 21, …, 49 → n = 6 → S = 6(14 + 49)/2 = **189**.
- Multiples of 21: 21, 42 → S = **63**.
- **Total = 390 + 189 − 63 = 516** (inclusion–exclusion).

## 6.6 Your practice — Part 6
1. Sum of the first 18 terms of 40, 37, 34, …
2. 1 + 1/2 + 1/4 + … + 1/32.
3. (Rosen §2.4 Ex 31(b)) Σ_{j=1}^{8} 2ʲ.
4. (Rosen §2.4 Ex 32(b)) Σ_{j=0}^{8} (3ʲ − 2ʲ).
5. Σ_{k=5}^{15} k² using the standard formula. [New]
6. Sum of all three-digit numbers divisible by 7. [New]
7. Sum of the integers from 1 to 100 divisible by 4 or 6. [New]
8. 2 + 6 + 18 + … : least number of terms whose sum exceeds 6000. [New]
9. **Justify.** Why can't a(rⁿ − 1)/(r − 1) be used when r = 1? What is the sum then?

### Solutions — Part 6
1. a = 40, d = −3, n = 18 → S = 18/2·[80 + 17(−3)] = 9·29 = **261**.
2. a = 1, r = 1/2, n = 6 → (1 − (1/2)⁶)/(1 − 1/2) = 2(63/64) = **63/32** (= 1.96875).
3. 8 terms, a = 2, r = 2 → 2(2⁸ − 1) = **510**.
4. Σ3ʲ − Σ2ʲ = (3⁹ − 1)/2 − (2⁹ − 1) = 9841 − 511 = **9330**.
5. Σ₁¹⁵ − Σ₁⁴ = 15·16·31/6 − 4·5·9/6 = 1240 − 30 = **1210**.
6. First 105, last 994, n = (994 − 105)/7 + 1 = 128 → S = 128(105 + 994)/2 = **70,336**.
7. Mult. of 4: 25 terms, sum 1300. Mult. of 6: 16 terms, sum 816. Mult. of 12: 8 terms, sum 432. **1300 + 816 − 432 = 1684**.
8. Sₙ = 2(3ⁿ − 1)/2 = 3ⁿ − 1. S₇ = 2186, S₈ = 6560 → **8 terms**.
9. The denominator r − 1 would be 0. When r = 1 every term equals a, so **Sₙ = n·a**.

---

# PART 7 — Putting it together

## 7.1 How a full-mark answer looks (2-mark part)
1. **Name the type** in one line ("This is a GP since each term is multiplied by r").
2. **Write the formula** you use (aₙ = a·rⁿ⁻¹ or Sₙ = …).
3. **Substitute** with numbers visible.
4. **Box the answer.**
5. If there is time, a one-line **check** (list a term, or test n = 1).
Marks are usually lost for: no formula shown, wrong number of terms, no reason in a T/F part.

## 7.2 Traps examiners use
1. **Off-by-one:** Σ_{k=3}^{10} has 8 terms; 12, 15, …, 48 has 13 terms.
2. **Start index:** slides use a₁ (aₙ = a + (n − 1)d); Rosen often uses a₀ (aₙ = a + nd). State which.
3. **"Between"** means the end points are excluded unless the question says "inclusive".
4. **Term vs sum:** "in the 7th second" (term) ≠ "in 7 seconds" (sum).
5. **r = 1** in a GP sum → n·a.
6. **Negative ratio:** (−3)ⁿ alternates sign.
7. **Doubling** = 100% increase.
8. **Σ of a constant** is constant × number of terms.
9. **Misprinted data** (F23 Q2(g)): show your table and state your assumption.

## 7.3 Mixed test (15 minutes, closed notes)
1. (M2F24 style) The 2nd term of a GP is 12 and the 4th term is 48 (r > 0). Find a and r.
2. (S23 style) Sum of numbers between 1 and 60 divisible by 4 or 5.
3. (S23 style) Write 3 + 7 + 11 + … (n terms) in Σ notation and find its closed form.
4. (F23 style) Next term of 2, 5, 10, 17, 26, …
5. Justify: "Σ_{k=0}^{5} k has 5 terms." True or false?

### Solutions — mixed test
1. ar = 12, ar³ = 48 → r² = 4 → **r = 2**, **a = 6**.
2. Range 2..59. Mult. of 4: 4..56, 14 terms, sum 14·60/2 = 420. Mult. of 5: 5..55, 11 terms, sum 11·60/2 = 330. Mult. of 20: 20, 40, sum 60. **420 + 330 − 60 = 690**.
3. General term 4k − 1 → **Σ_{k=1}^{n} (4k − 1) = 4·n(n+1)/2 − n = 2n² + n**.
4. n² + 1 → next term **37**.
5. **False:** 5 − 0 + 1 = 6 terms (k = 0, 1, 2, 3, 4, 5).

## 7.4 Cheat sheet (night before)
```
SEQUENCE = function from {0,1,2,…} or {1,2,…} to S. State the start index. Values may repeat.

NEXT TERM: differences → ratios → 2nd differences → known seq ± const → (−1)ⁿ. Show the table.

AP:  aₙ = a + (n−1)d     d = (aⱼ − aᵢ)/(j − i)     n = (last − first)/d + 1
     Sₙ = n(first + last)/2 = n/2 [2a + (n−1)d]
GP:  aₙ = a·rⁿ⁻¹          r^(j−i) = aⱼ/aᵢ   (AP: subtract equations, GP: divide)
     Sₙ = a(rⁿ − 1)/(r − 1), r ≠ 1 ;  Sₙ = n·a if r = 1
Rosen (start a₀): aₙ = a + nd, aₙ = arⁿ, Σ_{j=0}^{n} arʲ = a(rⁿ⁺¹ − 1)/(r − 1)

Σ_{k=L}^{U}: U − L + 1 terms.   Σ_{L}^{U} = Σ_{1}^{U} − Σ_{1}^{L−1}.   Split +, pull out constants.
Σk = n(n+1)/2   Σk² = n(n+1)(2n+1)/6   Σk³ = [n(n+1)/2]²

"divisible by p or q": S(p) + S(q) − S(lcm(p,q))

TRAPS: off-by-one | a₀ vs a₁ | "between" | term vs sum | r = 1 | (−3)ⁿ | ×2 = +100% | Σ constant
```
