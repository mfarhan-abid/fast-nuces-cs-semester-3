# 07 — Mathematical Induction

**Weight in finals:** ≈ 2.5% — **one 2-mark induction proof in every final** (F23 Q4(c), S23 Q2(f), S24 Q1(f)). It is a near-certain 2 marks if the layout is right.
**Sources:** Week 16 "Mathematical Induction" slides (cited "Ind slide"), Rosen 7e §5.1, Assignment 3 Q46–49 (`A3-solutions-improved.md`), past papers.
**Prerequisites:** Guide 01 Part 6 (Σ formulas), Guide 06 Part 2 (direct-proof writing).

---

## Roadmap

| Part | Concept | Past-paper questions |
|---|---|---|
| 1 | What induction is and why it works | (definition / T-F) |
| 2 | Induction for sum formulas | F23 Q4(c), S23 Q2(e)(f), A3 Q46–49 |
| 3 | Induction for divisibility | S24 Q1(f), Ind slide example |
| 4 | Induction for inequalities [Added, Rosen §5.1] | (likely, not yet asked) |
| 5 | Traps, mixed test, cheat sheet | all |

---

# PART 1 — What induction is

## 1.1 The idea: the ladder and the dominoes (Ind slides)
You want to climb **every** rung of an infinite ladder. You only need two facts:
1. You can reach the **first** rung.
2. **If** you are on any rung, you can reach the **next** one.
Then you can reach every rung. Same with dominoes: the first one falls, and each falling domino knocks the next.

```
P(1) ✓ ──► P(2) ──► P(3) ──► P(4) ──► …
 basis      each arrow is the inductive step P(k) → P(k+1)
```

## 1.2 Principle (Rosen §5.1)
> **To prove P(n) for all integers n ≥ b:**
> **Basis step:** show P(b) is true.
> **Inductive step:** show that for every k ≥ b, **if P(k) is true then P(k + 1) is true.**
> **Conclusion:** by the principle of mathematical induction, P(n) is true for all n ≥ b.

The assumption "P(k) is true" is the **inductive hypothesis (IH)**. You are not assuming what you want to prove; you are proving the **implication** P(k) → P(k + 1).

## 1.3 Why both steps are needed
- Without the basis: "n = n + 1" has a valid inductive step (k = k + 1 ⇒ k + 1 = k + 2) but is never true.
- Without the step: P(1), P(2), P(3) true proves nothing about P(100) (see n! ≤ n², false at n = 4).

## 1.4 The template (memorise; it earns most of the marks)
```
Let P(n): ________________________ .

Basis step (n = __): LHS = ____ , RHS = ____ . Equal / true, so P(__) holds.

Inductive hypothesis: Assume P(k) is true for some integer k ≥ __, i.e.
      ________________________ .                          (write it out)

Inductive step: We must show P(k+1):
      ________________________ .                          (write the target out)
   LHS of P(k+1) = … (split off the part that matches P(k))
                 = … (by the inductive hypothesis)
                 = … (algebra)
                 = RHS of P(k+1).

Conclusion: P(__) is true and P(k) → P(k+1) for all k ≥ __, so by the principle
of mathematical induction P(n) is true for all integers n ≥ __.  ∎
```

## 1.5 Practice — Part 1
1. **Definition.** State the principle of mathematical induction.
2. **Justify (T/F).** "In the inductive step we assume P(k + 1) and prove P(k)."
3. **Justify.** A student checks n = 1, 2, 3, 4, 5 and writes "true for all n". Marks?

### Solutions — Part 1
1. If P(b) is true and P(k) → P(k + 1) for every k ≥ b, then P(n) is true for every integer n ≥ b.
2. **False.** We assume P(k) (the IH) and prove P(k + 1).
3. **Zero** for a proof: checking cases is not induction; there is no inductive step.

---

# PART 2 — Sum formulas

## 2.1 The key move
For a sum, **P(k + 1)'s left side = (P(k)'s left side) + (the (k + 1)-th term)**. Replace the bracket with the IH, then do algebra until you reach P(k + 1)'s right side.

**Find the (k + 1)-th term correctly:** replace n by k + 1 in the general term. For 1 + 4 + 7 + … + (3n − 2), the (k + 1)-th term is 3(k + 1) − 2 = **3k + 1**.

## 2.2 Worked examples

**Example 2.1 (Ind slide conjecture; Rosen §5.1 Example 2).** 1 + 3 + 5 + … + (2n − 1) = n² for n ≥ 1.
- Basis n = 1: LHS = 1, RHS = 1² = 1 ✓.
- IH: 1 + 3 + … + (2k − 1) = k².
- Show: 1 + 3 + … + (2k − 1) + (2k + 1) = (k + 1)².
- LHS = k² + (2k + 1) (IH) = (k + 1)² ✓.
- By induction, true for all n ≥ 1. ∎

**Example 2.2 — past paper (F23 Final Q4(c), 2 marks).** Prove 1 + 4 + 7 + … + (3n − 2) = n(3n − 1)/2 for all n ≥ 1.
- **P(n):** 1 + 4 + … + (3n − 2) = n(3n − 1)/2.
- **Basis (n = 1):** LHS = 1; RHS = 1·(3 − 1)/2 = 1 ✓.
- **IH:** assume 1 + 4 + … + (3k − 2) = k(3k − 1)/2 for some k ≥ 1.
- **Show P(k + 1):** 1 + 4 + … + (3k − 2) + (3k + 1) = (k + 1)(3k + 2)/2.
- LHS = k(3k − 1)/2 + (3k + 1)  (IH)
  = [3k² − k + 6k + 2]/2  (common denominator)
  = (3k² + 5k + 2)/2
  = (k + 1)(3k + 2)/2  (factor) = RHS ✓.
- **Conclusion:** by mathematical induction, true for all n ≥ 1. ∎

**Example 2.3 — past paper (S23 Final Q2(e)(f)).** Prove Σ_{k=1}^{n} k³ = [n(n + 1)/2]².
- **P(n):** 1³ + 2³ + … + n³ = n²(n + 1)²/4.
- **Basis (n = 1):** LHS = 1; RHS = 1·4/4 = 1 ✓.
- **IH:** 1³ + … + k³ = k²(k + 1)²/4.
- **Show:** 1³ + … + k³ + (k + 1)³ = (k + 1)²(k + 2)²/4.
- LHS = k²(k + 1)²/4 + (k + 1)³  (IH)
  = (k + 1)²[k² + 4(k + 1)]/4  (factor (k + 1)²/4)
  = (k + 1)²(k² + 4k + 4)/4 = (k + 1)²(k + 2)²/4 = RHS ✓.
- By induction, true for all n ≥ 1. ∎
- Pattern to remember: **factor out the common part early**; don't expand everything.

**Example 2.4 (A3 Q48, starts at n = 0).** 1 + 3 + 3² + … + 3ⁿ = (3ⁿ⁺¹ − 1)/2, n ≥ 0.
- Basis n = 0: LHS = 1, RHS = (3 − 1)/2 = 1 ✓.
- IH: 1 + … + 3ᵏ = (3ᵏ⁺¹ − 1)/2.
- LHS(k + 1) = (3ᵏ⁺¹ − 1)/2 + 3ᵏ⁺¹ = (3·3ᵏ⁺¹ − 1)/2 = (3ᵏ⁺² − 1)/2 ✓. ∎
- Note: **the basis is the smallest n in the statement** (here 0, not 1).

## 2.3 Practice — Part 2
1. (A3 Q46) 2 + 4 + 6 + … + 2n = n(n + 1), n ≥ 1.
2. (A3 Q47) 1·2 + 2·3 + … + n(n + 1) = n(n + 1)(n + 2)/3.
3. (A3 Q49) 1/(1·3) + 1/(3·5) + … + 1/((2n − 1)(2n + 1)) = n/(2n + 1).
4. Σ_{k=1}^{n} k² = n(n + 1)(2n + 1)/6.
5. 1·1! + 2·2! + … + n·n! = (n + 1)! − 1. [New]
6. **Justify.** In Example 2.2, why is the new term 3k + 1 and not 3k − 2?

### Solutions — Part 2
1. Basis 2 = 2. LHS(k+1) = k(k + 1) + 2(k + 1) = (k + 1)(k + 2) ✓.
2. Basis 2 = 2. LHS(k+1) = k(k + 1)(k + 2)/3 + (k + 1)(k + 2) = (k + 1)(k + 2)(k + 3)/3 ✓.
3. Basis 1/3 = 1/3. LHS(k+1) = k/(2k + 1) + 1/((2k + 1)(2k + 3)) = (2k² + 3k + 1)/((2k + 1)(2k + 3)) = (k + 1)/(2k + 3) ✓.
4. Basis 1 = 1. LHS(k+1) = k(k + 1)(2k + 1)/6 + (k + 1)² = (k + 1)[k(2k + 1) + 6(k + 1)]/6 = (k + 1)(2k² + 7k + 6)/6 = (k + 1)(k + 2)(2k + 3)/6 ✓.
5. Basis 1 = 2! − 1. LHS(k+1) = (k + 1)! − 1 + (k + 1)(k + 1)! = (k + 1)!(1 + k + 1) − 1 = (k + 2)! − 1 ✓.
6. The (k + 1)-th term is the general term 3n − 2 at n = k + 1: 3(k + 1) − 2 = 3k + 1. 3k − 2 is the k-th term, already inside the IH.

---

# PART 3 — Divisibility

## 3.1 The key move
IH: f(k) = 3m (or d·m) for some integer m. Expand f(k + 1) and **rearrange it as f(k) + (something with a factor d)**. Then substitute d·m.

## 3.2 Worked examples

**Example 3.1 (Ind slide).** n³ + 2n is divisible by 3 for all positive integers n.
- Basis n = 1: 1 + 2 = 3 ✓.
- IH: k³ + 2k = 3m for some integer m.
- (k + 1)³ + 2(k + 1) = k³ + 3k² + 3k + 1 + 2k + 2 = (k³ + 2k) + 3(k² + k + 1) = 3m + 3(k² + k + 1) = 3(m + k² + k + 1) ✓. ∎

**Example 3.2 — past paper (S24 Final Q1(f), 2 marks).** Show n³ − 7n + 3 is divisible by 3 for all positive integers n.
- **P(n):** 3 | (n³ − 7n + 3).
- **Basis (n = 1):** 1 − 7 + 3 = −3 = 3·(−1) ✓ (divisible by 3; negatives are fine).
- **IH:** k³ − 7k + 3 = 3m for some integer m.
- **Show** 3 | ((k + 1)³ − 7(k + 1) + 3):
  (k + 1)³ − 7(k + 1) + 3 = k³ + 3k² + 3k + 1 − 7k − 7 + 3
  = (k³ − 7k + 3) + (3k² + 3k − 6)  (regroup)
  = 3m + 3(k² + k − 2)  (IH)
  = 3(m + k² + k − 2) ✓.
- m + k² + k − 2 is an integer, so P(k + 1) holds. By induction, true for all n ≥ 1. ∎

**Example 3.3 (Rosen §5.1 style) [New].** 5ⁿ − 1 is divisible by 4 for n ≥ 0.
- Basis n = 0: 1 − 1 = 0 = 4·0 ✓.
- IH: 5ᵏ − 1 = 4m.
- 5ᵏ⁺¹ − 1 = 5·5ᵏ − 1 = 5(4m + 1) − 1 = 20m + 4 = 4(5m + 1) ✓. ∎
- Trick for powers: from IH write 5ᵏ = 4m + 1 and substitute.

## 3.3 Practice — Part 3
1. n³ − n is divisible by 6 for n ≥ 1. [New] (Hint: after the IH you need 3k(k + 1), and k(k + 1) is even.)
2. 7ⁿ − 2ⁿ is divisible by 5 for n ≥ 1.
3. 11ⁿ − 6 is divisible by 5 for n ≥ 1.

### Solutions — Part 3
1. Basis 0 = 6·0. (k + 1)³ − (k + 1) = (k³ − k) + 3k² + 3k = 6m + 3k(k + 1); k(k + 1) = 2t → 6m + 6t ✓.
2. Basis 5. 7ᵏ⁺¹ − 2ᵏ⁺¹ = 7·7ᵏ − 2·2ᵏ = 7(7ᵏ − 2ᵏ) + 5·2ᵏ = 7·5m + 5·2ᵏ = 5(7m + 2ᵏ) ✓.
3. Basis 5. 11ᵏ = 5m + 6 → 11ᵏ⁺¹ − 6 = 11(5m + 6) − 6 = 55m + 60 = 5(11m + 12) ✓.

---

# PART 4 — Inequalities [Added, Rosen §5.1]

## 4.1 The key move
Use the IH, then show the extra factor is **big enough** using the range k ≥ b.

**Example 4.1 (Rosen §5.1 Example 5).** n < 2ⁿ for all n ≥ 1.
- Basis: 1 < 2 ✓.
- IH: k < 2ᵏ.
- k + 1 < 2ᵏ + 1 ≤ 2ᵏ + 2ᵏ = 2ᵏ⁺¹ (since 1 ≤ 2ᵏ) ✓. ∎

**Example 4.2 (Rosen §5.1 Example 6).** 2ⁿ < n! for n ≥ 4.
- Basis n = **4**: 16 < 24 ✓ (n = 3 fails: 8 > 6, so the basis must be 4).
- IH: 2ᵏ < k!, k ≥ 4.
- 2ᵏ⁺¹ = 2·2ᵏ < 2·k! < (k + 1)·k! = (k + 1)! (because 2 < k + 1) ✓. ∎

## 4.2 Practice — Part 4
1. Prove 2ⁿ ≥ n + 1 for n ≥ 0.
2. **Justify.** In Example 4.2, why can't the basis be n = 1?

### Solutions — Part 4
1. Basis 1 ≥ 1. 2ᵏ⁺¹ = 2·2ᵏ ≥ 2(k + 1) = 2k + 2 ≥ k + 2 ✓.
2. 2¹ = 2 > 1! = 1, so P(1) is false; the statement only holds from n = 4.

---

# PART 5 — Putting it together

## 5.1 Where marks are lost
1. No "Let P(n): …" line.
2. Basis checks only one side, or uses the wrong starting n.
3. IH not written out in full.
4. Target P(k + 1) not written before the algebra.
5. IH never visibly used (write "(by IH)").
6. Missing conclusion sentence.

## 5.2 Mixed test (15 minutes)
1. Prove 1 + 2 + 2² + … + 2ⁿ = 2ⁿ⁺¹ − 1, n ≥ 0.
2. Prove 3 | (4ⁿ − 1), n ≥ 1.
3. Prove 1 + 5 + 9 + … + (4n − 3) = n(2n − 1).

### Solutions — mixed test
1. Basis 1 = 2 − 1. LHS(k+1) = 2ᵏ⁺¹ − 1 + 2ᵏ⁺¹ = 2ᵏ⁺² − 1 ✓.
2. Basis 3. 4ᵏ = 3m + 1 → 4ᵏ⁺¹ − 1 = 12m + 3 = 3(4m + 1) ✓.
3. Basis 1 = 1. (k+1)-th term 4k + 1. LHS = k(2k − 1) + 4k + 1 = 2k² + 3k + 1 = (k + 1)(2k + 1) = (k + 1)(2(k + 1) − 1) ✓.

## 5.3 Cheat sheet
```
P(n): …     Basis: smallest n, check LHS = RHS (or statement true)
IH: assume P(k) for some k ≥ b (write it out)     Target: write P(k+1) out
SUM: LHS(k+1) = [LHS(k)] + (k+1)-th term → IH → factor → RHS(k+1)
     (k+1)-th term = general term with n → k+1
DIVISIBILITY: f(k+1) = f(k) + d·(…) → IH f(k) = d·m → d(m + …)
     powers: from IH aᵏ = dm + c, substitute into a·aᵏ
INEQUALITY: use IH, then bound the extra factor using k ≥ b
Conclusion: "by the principle of mathematical induction, P(n) true ∀ n ≥ b."
REPEATS: 1+4+…+(3n−2) = n(3n−1)/2 | Σk³ = [n(n+1)/2]² | 3 | n³−7n+3 | 3 | n³+2n
```
