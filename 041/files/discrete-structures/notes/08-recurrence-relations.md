# 02 — Recurrence Relations (rebuilt: balanced explanation + practice)

**Weight in finals:** ≈ 1.7% — one 2-mark part in F23 and S24, plus Mid 2 (M2F24).
**Sources:** Week 09 slides 36–44 (cited "slide #"), Rosen 7e §2.4 (iteration, Ex 9, 10, 16, 17) and §8.2 (characteristic equation) [Added — not in your slides but asked in S24], past papers F23 Q2(h), S24 Q2(c), M2F24 Q1b(ii). Every answer here was checked by generating the sequence in Python and comparing it with the formula.
**Prerequisites:** Guide 01 (AP, GP, GP sum), Guide 07 (induction, to prove a guessed formula).

---

## Roadmap

| Part | Concept | Past-paper questions |
|---|---|---|
| 1 | What a recurrence relation is | definitions / T-F |
| 2 | Computing terms | F23 Q2(h), M2F24 Q1b(ii) |
| 3 | Solving by iteration (slides' method) | slides 42–44 |
| 4 | Solving by the characteristic equation [Added] | S24 Q2(c) |
| 5 | Choosing a method, traps, mixed test, cheat sheet | all |

---

# PART 1 — What a recurrence relation is

## 1.1 The idea
A recipe that says "today's value comes from yesterday's value". Your bank balance: this month = last month × 1.01. To know month 10 you would need month 9, unless you find a shortcut formula.

## 1.2 Definitions (slides 36–37, 40; Rosen §2.4 Def 3)
> **A recurrence relation for {aₙ} expresses aₙ in terms of one or more earlier terms a₀, a₁, …, aₙ₋₁, for all n ≥ n₀.**
> **Initial conditions** give the terms before the recurrence takes effect.
> **A solution** is a sequence whose terms satisfy the relation.
> **Solving** = finding a **closed (explicit) formula** for aₙ in terms of n only.

**Order** = how many previous terms it uses. aₙ = aₙ₋₁ + aₙ₋₂ is **second order**, so it needs **two** initial conditions (slide 36).

## 1.3 Practice — Part 1
1. **Definition.** What is a closed formula?
2. **Justify.** How many initial conditions does aₙ = aₙ₋₁ + aₙ₋₃ need? Why?
3. **Justify (T/F).** "aₙ = 2ⁿ is a solution of aₙ = 2aₙ₋₁." Show why.

### Solutions — Part 1
1. A formula giving aₙ directly in terms of n, without earlier terms.
2. **Three** (a₀, a₁, a₂), because each term looks back three places.
3. **True:** 2aₙ₋₁ = 2·2ⁿ⁻¹ = 2ⁿ = aₙ for every n.

---

# PART 2 — Computing terms

## 2.1 Recipe
Substitute in order, one line per term, writing the rule each time. Use the initial conditions first.

## 2.2 Worked examples

**Example 2.1 (slide 38).** aₙ = aₙ₋₁ + 3, a₀ = 2 → a₁ = 5, a₂ = 8, a₃ = 11.

**Example 2.2 (slide 39).** aₙ = aₙ₋₁ − aₙ₋₂, a₀ = 3, a₁ = 5 → a₂ = 5 − 3 = **2**, a₃ = 2 − 5 = **−3**.

**Example 2.3 (slide 41, Fibonacci).** f₀ = 0, f₁ = 1, fₙ = fₙ₋₁ + fₙ₋₂ → f₂ = 1, f₃ = 2, f₄ = 3, f₅ = 5, f₆ = 8.

**Example 2.4 — past paper (F23 Final Q2(h), 2 marks).** aₙ = 2aₙ₋₁ − aₙ₋₂, a₀ = 3, a₁ = 4. Find a₆.
- a₂ = 2(4) − 3 = 5
- a₃ = 2(5) − 4 = 6
- a₄ = 2(6) − 5 = 7
- a₅ = 2(7) − 6 = 8
- **a₆ = 2(8) − 7 = 9**

**Example 2.5 — past paper (M2F24 Q1b(ii), 2 marks).** aₙ = 2aₙ₋₁ + 5, a₀ = 3. Find a₁ … a₄.
- a₁ = 2(3) + 5 = 11 ; a₂ = 2(11) + 5 = 27 ; a₃ = 2(27) + 5 = 59 ; **a₄ = 2(59) + 5 = 123**.

## 2.3 Practice — Part 2
1. (Rosen §2.4 Ex 9(c)) aₙ = aₙ₋₁ + 3aₙ₋₂, a₀ = 1, a₁ = 2. First five terms.
2. (Rosen §2.4 Ex 10(b)) aₙ = aₙ₋₁ − aₙ₋₂, a₀ = 2, a₁ = −1. First six terms.
3. aₙ = 3aₙ₋₁ − 2, a₀ = 4. Find a₁ … a₄. [New]

### Solutions — Part 2
1. 1, 2, 5, 11, 26 (a₂ = 2 + 3 = 5, a₃ = 5 + 6 = 11, a₄ = 11 + 15 = 26).
2. 2, −1, −3, −2, 1, 3.
3. 10, 28, 82, 244.

---

# PART 3 — Solving by iteration (slides' method)

## 3.1 The idea
Keep replacing the "previous term" by its own recipe until you hit the initial condition, like unpacking nested boxes. Then count how many times you unpacked.

Two directions (slides 42–43):
- **Forward:** write a₁, a₂, a₃, … and spot the pattern.
- **Backward:** start from aₙ and substitute aₙ₋₁, aₙ₋₂, … down to the initial term.

## 3.2 Recipe (backward)
1. Write aₙ in terms of aₙ₋₁.
2. Substitute 3 times.
3. Write the "after k steps" line.
4. Choose k so the index reaches the initial index (n − k = 0 or 1).
5. Simplify with Σ or GP-sum formulas. Check n = 1, 2.

**Iteration guesses the formula; induction proves it** (slide 40). In a 2-mark question the iteration is enough unless the paper says "prove".

## 3.3 Worked examples

**Example 3.1 (slides 42–43).** aₙ = aₙ₋₁ + 3, a₁ = 2.
- Forward: a₂ = 2 + 3, a₃ = 2 + 3·2, a₄ = 2 + 3·3 → aₙ = 2 + 3(n − 1).
- Backward: aₙ = aₙ₋₂ + 3·2 = aₙ₋₃ + 3·3 = … = a₁ + 3(n − 1) = **2 + 3(n − 1)**.

**Example 3.2 (slide 44).** T(n) = T(n − 1) + 2, T(1) = 1.
```
T(n) = T(n−1) + 2 = T(n−2) + 2·2 = T(n−3) + 3·2 = T(n−k) + 2k
n − k = 1 → k = n − 1 → T(n) = T(1) + 2(n − 1) = 2n − 1
```

**Example 3.3 (Rosen §2.4 Ex 17(c)).** aₙ = aₙ₋₁ + n, a₀ = 1.
- aₙ = aₙ₋₂ + (n − 1) + n = … = a₀ + (1 + 2 + … + n) = **1 + n(n + 1)/2** (Σk).
- Check a₂: recurrence 1 + 1 + 2 = 4; formula 1 + 3 = 4 ✓.

**Example 3.4 (M2F24 recurrence, formula version).** aₙ = 2aₙ₋₁ + 5, a₀ = 3.
```
aₙ = 2aₙ₋₁ + 5
   = 2(2aₙ₋₂ + 5) + 5          = 2²aₙ₋₂ + 5(2 + 1)
   = 2²(2aₙ₋₃ + 5) + 5(2 + 1)  = 2³aₙ₋₃ + 5(2² + 2 + 1)
   = 2ᵏaₙ₋ₖ + 5(2ᵏ⁻¹ + … + 1)
k = n:  aₙ = 3·2ⁿ + 5(2ⁿ − 1) = 8·2ⁿ − 5        (GP sum)
```
Check: a₁ = 11 ✓, a₂ = 27 ✓.

## 3.4 Practice — Part 3
1. (Rosen §2.4 Ex 16(b)) aₙ = aₙ₋₁ + 3, a₀ = 1.
2. (Rosen §2.4 Ex 16(c)) aₙ = aₙ₋₁ − n, a₀ = 4.
3. (Rosen §2.4 Ex 16(d)) aₙ = 2aₙ₋₁ − 3, a₀ = −1.
4. (Rosen §2.4 Ex 17(f)) aₙ = 3aₙ₋₁ + 1, a₀ = 1.
5. aₙ = aₙ₋₁ + 2n, a₀ = 1. [New]
6. Prove the formula of Example 3.4 by induction.

### Solutions — Part 3
1. aₙ = **3n + 1**.
2. aₙ = 4 − (1 + 2 + … + n) = **4 − n(n + 1)/2**.
3. aₙ = 2ⁿ(−1) − 3(2ⁿ − 1) = **3 − 2ⁿ⁺²**. Check a₁ = −5 ✓.
4. aₙ = 3ⁿ + (3ⁿ − 1)/2 = **(3ⁿ⁺¹ − 1)/2**. Check a₁ = 4 ✓.
5. aₙ = 1 + 2(1 + … + n) = **n² + n + 1**. Check a₂ = 7 ✓.
6. Basis: 8 − 5 = 3 = a₀ ✓. IH aₖ = 8·2ᵏ − 5. aₖ₊₁ = 2aₖ + 5 = 16·2ᵏ − 10 + 5 = 8·2ᵏ⁺¹ − 5 ✓. ∎

---

# PART 4 — Solving by the characteristic equation [Added, Rosen §8.2]

## 4.1 The idea
For recurrences like aₙ = c₁aₙ₋₁ + c₂aₙ₋₂ (numbers in front, **no extra +5 or +n**), geometric sequences rⁿ fit naturally: shifting rⁿ just multiplies by r. So try aₙ = rⁿ.

## 4.2 Where the equation comes from (the WHY)
Put aₙ = rⁿ into aₙ = c₁aₙ₋₁ + c₂aₙ₋₂: rⁿ = c₁rⁿ⁻¹ + c₂rⁿ⁻². Divide by rⁿ⁻²:
> **r² − c₁r − c₂ = 0** (characteristic equation)
Every root r gives a solution rⁿ. Because the relation is linear, any combination αr₁ⁿ + βr₂ⁿ is also a solution, and the two constants match the two initial conditions.

## 4.3 Rule (Rosen §8.2 Theorems 1 and 2)
> **Distinct roots r₁ ≠ r₂: aₙ = α·r₁ⁿ + β·r₂ⁿ**
> **Repeated root r₀: aₙ = (α + βn)·r₀ⁿ**
Then use n = 0 and n = 1 to find α, β.

**When it applies:** linear (no aₙ₋₁², no aₙ₋₁aₙ₋₂), homogeneous (no extra term), constant coefficients (no n in front).

## 4.4 Recipe
1. Write aₙ = c₁aₙ₋₁ + c₂aₙ₋₂. **If aₙ has a coefficient, it goes in front of r².**
2. Characteristic equation; solve for roots.
3. General form (distinct or repeated).
4. n = 0, n = 1 → solve α, β.
5. **Check a₂** from the recurrence against the formula.

## 4.5 Worked examples

**Example 4.1 (Rosen §8.2 Example 3).** aₙ = aₙ₋₁ + 2aₙ₋₂, a₀ = 2, a₁ = 7.
- r² − r − 2 = 0 → (r − 2)(r + 1) = 0 → r = 2, −1.
- aₙ = α2ⁿ + β(−1)ⁿ. n = 0: α + β = 2. n = 1: 2α − β = 7 → α = 3, β = −1.
- **aₙ = 3·2ⁿ − (−1)ⁿ.** Check a₂: 7 + 4 = 11; 12 − 1 = 11 ✓.

**Example 4.2 (Rosen §8.2 Example 5, repeated root).** aₙ = 6aₙ₋₁ − 9aₙ₋₂, a₀ = 1, a₁ = 6.
- r² − 6r + 9 = (r − 3)² → r = 3 (double).
- aₙ = (α + βn)3ⁿ. n = 0: α = 1. n = 1: 3(1 + β) = 6 → β = 1.
- **aₙ = (n + 1)3ⁿ.** Check a₂: 36 − 9 = 27 = 3·9 ✓.

**Example 4.3 — past paper (S24 Final Q2(c), 2 marks).** 3aₙ = 7aₙ₋₁ − 2aₙ₋₂ for n > 1, a₀ = −2, a₁ = 1. Find an explicit formula.
- *Trap:* the 3 in front of aₙ.
- Characteristic equation: **3r² − 7r + 2 = 0** → (3r − 1)(r − 2) = 0 → r = 2, r = 1/3.
- aₙ = α·2ⁿ + β·(1/3)ⁿ (distinct roots).
- n = 0: α + β = −2. n = 1: 2α + β/3 = 1 → 6α + β = 3.
- Subtract: 5α = 5 → **α = 1, β = −3**.
- **aₙ = 2ⁿ − 3·(1/3)ⁿ = 2ⁿ − 3¹⁻ⁿ.**
- Check a₂: 3a₂ = 7(1) − 2(−2) = 11 → a₂ = 11/3; formula 4 − 3/9 = 11/3 ✓.

**Example 4.4 — F23 Q2(h) again by formula.** aₙ = 2aₙ₋₁ − aₙ₋₂: r² − 2r + 1 = (r − 1)² → aₙ = α + βn → α = 3, β = 1 → aₙ = n + 3 → a₆ = 9 ✓ (matches Example 2.4).

## 4.6 Practice — Part 4
1. (Rosen §8.2 Ex 3(c)) aₙ = 5aₙ₋₁ − 6aₙ₋₂, a₀ = 1, a₁ = 0.
2. (Rosen §8.2 Ex 3(d)) aₙ = 4aₙ₋₁ − 4aₙ₋₂, a₀ = 6, a₁ = 8.
3. (Rosen §8.2 Ex 4(b)) aₙ = 7aₙ₋₁ − 10aₙ₋₂, a₀ = 2, a₁ = 1.
4. (Rosen §8.2 Ex 4(c)) aₙ = 6aₙ₋₁ − 8aₙ₋₂, a₀ = 4, a₁ = 10.
5. 2aₙ = 3aₙ₋₁ − aₙ₋₂, a₀ = 3, a₁ = 2 (S24 style). [New]
6. aₙ = 9aₙ₋₁ − 20aₙ₋₂, a₀ = 1, a₁ = 6. [New]
7. **Justify (T/F).** "aₙ = aₙ₋₁ + n² can be solved with the characteristic equation." Give a reason.
8. **Justify.** Why does a repeated root need (α + βn)?

### Solutions — Part 4
1. r = 2, 3 → **aₙ = 3·2ⁿ − 2·3ⁿ**.
2. r = 2 double → **aₙ = (6 − 2n)2ⁿ**.
3. r = 5, 2 → **aₙ = 3·2ⁿ − 5ⁿ**.
4. r = 4, 2 → **aₙ = 4ⁿ + 3·2ⁿ**.
5. 2r² − 3r + 1 = 0 → r = 1, 1/2 → **aₙ = 1 + 2(1/2)ⁿ** (check a₂ = 3/2 ✓).
6. r = 4, 5 → α + β = 1, 4α + 5β = 6 → **aₙ = 2·5ⁿ − 4ⁿ** (check a₂ = 34 ✓).
7. **False.** The +n² makes it non-homogeneous; use iteration: aₙ = a₀ + Σk².
8. With αr₀ⁿ + βr₀ⁿ = (α + β)r₀ⁿ there is really one constant, which cannot fit two initial conditions; n·r₀ⁿ is a second, independent solution.

---

# PART 5 — Putting it together

## 5.1 Decision guide
```
"find a₁ … a₆"                     → substitute (Part 2)
aₙ = aₙ₋₁ + d                      → AP: a₀ + nd
aₙ = r·aₙ₋₁                        → GP: a₀rⁿ
aₙ = aₙ₋₁ + f(n)                   → iteration: a₀ + Σ f(k)
aₙ = c·aₙ₋₁ + d (d ≠ 0)            → iteration + GP sum
aₙ = c₁aₙ₋₁ + c₂aₙ₋₂, no extra term → characteristic equation
```

## 5.2 Traps
1. Coefficient on aₙ (S24): 3aₙ = … → 3r² − 7r + 2.
2. Signs when moving terms: aₙ = 5aₙ₋₁ − 6aₙ₋₂ → r² − 5r **+** 6.
3. Repeated root needs (α + βn)r₀ⁿ.
4. If initial conditions are a₁, a₂ (not a₀, a₁), plug n = 1, 2.
5. Extra term → not homogeneous → not this method.
6. Always check a₂.

## 5.3 Mixed test (12 minutes)
1. aₙ = −aₙ₋₁, a₀ = 5 (Rosen §2.4 Ex 16(a)). Closed form?
2. aₙ = aₙ₋₁ + 6aₙ₋₂, a₀ = 3, a₁ = 6 (Rosen §8.2 Ex 4(a)).
3. aₙ = 2aₙ₋₁ + 1, a₀ = 0. Terms a₁…a₄ and closed form.

### Solutions — mixed test
1. **aₙ = 5(−1)ⁿ**.
2. r = 3, −2 → α + β = 3, 3α − 2β = 6 → α = 12/5, β = 3/5 → **aₙ = (12/5)3ⁿ + (3/5)(−2)ⁿ** (check a₂ = 24 ✓).
3. 1, 3, 7, 15 → **aₙ = 2ⁿ − 1**.

## 5.4 Cheat sheet
```
Order = how far back; # initial conditions = order.
COMPUTE: one line per term.
ITERATION: 3 substitutions → "after k steps" → index = initial → simplify
   aₙ = aₙ₋₁ + d → a₀ + nd | aₙ = raₙ₋₁ → a₀rⁿ | aₙ = aₙ₋₁ + f(n) → a₀ + Σf(k)
   aₙ = caₙ₋₁ + d → cⁿa₀ + d(cⁿ − 1)/(c − 1)
CHARACTERISTIC: aₙ = c₁aₙ₋₁ + c₂aₙ₋₂ → r² − c₁r − c₂ = 0
   distinct: αr₁ⁿ + βr₂ⁿ | repeated: (α + βn)r₀ⁿ | n=0,1 → α,β | CHECK a₂
REPEATS: F23 a₆ = 9 | S24 aₙ = 2ⁿ − 3(1/3)ⁿ | M2F24 11, 27, 59, 123
```
