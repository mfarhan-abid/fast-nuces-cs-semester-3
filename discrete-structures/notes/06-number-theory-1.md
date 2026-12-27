# 03 — Number Theory I: divisibility, mod, congruence, primes, gcd, Euclid, Bézout, inverses, linear congruences (rebuilt)

**Weight in finals:** Number Theory I + II ≈ 18% — the **largest topic**. Every paper has Euclid/Bézout/inverse work, alone or inside a CRT or RSA question.
**Sources:** "Chapter 4 – Number Theory" slides (cited "NT slide #"), Rosen 7e §4.1, 4.3, 4.4, Quiz guide pp. 2–3, Assignment 3 Q1–7, 10, 37 (`A3-solutions-improved.md`), past papers. Every number was checked with Python (`divmod`, extended Euclid, `pow(a, -1, m)`).

---

## Roadmap

| Part | Concept | Past-paper questions |
|---|---|---|
| 1 | Divisibility | A3 Q37 |
| 2 | Division algorithm, div and mod | A3 Q1–2 |
| 3 | Congruence and modular arithmetic | S23 Q5(d), F23 Q4(b) |
| 4 | Primes and prime factorization | A3 Q3 |
| 5 | gcd and lcm | S24 Q3(a), A3 Q4 |
| 6 | Euclidean algorithm and Bézout | S23 Q5(e), M2S24 Q2(d), A3 Q5 |
| 7 | Modular inverse and linear congruences | S24 Q3(f), A3 Q6–7 |
| 8 | Traps, mixed test, cheat sheet | all |

---

# PART 1 — Divisibility

## 1.1 The idea
a | b means "b chocolates can be shared equally among a kids with none left over".

## 1.2 Definition (NT slide 6)
> **For integers a ≠ 0 and b: a | b ("a divides b") iff there is an integer c with b = a·c.** a is a factor (divisor) of b; b is a multiple of a. If not, a ∤ b.

⚠️ **a | b is a statement (true/false); b/a is a number.** Write "3 | 12", never "3 | 12 = 4".

## 1.3 Properties (NT slide 7, Rosen §4.1 Thm 1) and why
- If a | b and a | c then a | (b + c). **Why:** b = as, c = at → b + c = a(s + t).
- If a | b then a | bc for every integer c. **Why:** b = as → bc = a(sc).
- If a | b and b | c then a | c. **Why:** b = as, c = bt → c = a(st).

## 1.4 Worked examples
**Example 1.1 (NT slide 6).** 3 | 7? 7 = 3·c has no integer c → **3 ∤ 7**. 3 | 12? 12 = 3·4 → **3 | 12**.

**Example 1.2 (A3 Q37(ii)).** Prove: if a | b and c | d then ac | bd.
- b = ak, d = cl (definition of |) → bd = (ac)(kl), kl ∈ ℤ → ac | bd. ∎

## 1.5 Practice — Part 1
1. **Definition.** Define a | b.
2. (A3 Q37(i)) Prove: if a | b and a | c then a | (b − c).
3. **Justify (T/F).** "If a | bc then a | b or a | c."

### Solutions — Part 1
1. For a ≠ 0: a | b iff b = ac for some integer c.
2. b = ak, c = al → b − c = a(k − l), k − l ∈ ℤ → a | (b − c). ∎
3. **False:** 4 | 2·2 but 4 ∤ 2.

---

# PART 2 — Division algorithm, div and mod

## 2.1 The idea
Pack a eggs into boxes of d. q = full boxes, r = loose eggs. Loose eggs can never fill another box, so 0 ≤ r < d.

## 2.2 Rule (NT slide 8)
> **For an integer a and a positive integer d, there are unique integers q and r with a = d·q + r and 0 ≤ r < d.** q = a div d (quotient), r = a mod d (remainder).

**Negative a:** the remainder is **never negative**. Take q = floor(a/d) (round **down**). −17 = 5·(−4) + 3 → −17 mod 5 = 3 (Quiz guide p.2).
```
−20      −17      −15
 |───3───>|
 q = −4,  r = 3
```

## 2.3 Worked examples (A3 Q1, Q2(a))
| a, d | q | r | line |
|---|---|---|---|
| 23, 9 | 2 | 5 | 23 = 9·2 + 5 |
| −123, 13 | −10 | 7 | −123 = 13(−10) + 7 |
| 857, 29 | 29 | 16 | 29·29 = 841 |
| 1309, 17 | 77 | 0 | 17·77 = 1309 |
| 12, 23 | 0 | 12 | a < d |
| −2, 5 | −1 | 3 | −2 = 5(−1) + 3 |
| −133, 97 | −2 | 61 | −133 = 97(−2) + 61 |
| 234567, 1001 | 234 | 333 | |

## 2.4 Practice — Part 2
1. (A3 Q2(a)) a div m, a mod m for (−8989, 101) and (11399, 999).
2. −45 div 7 and −45 mod 7.
3. **Justify (T/F).** "−11 mod 3 = −2."

### Solutions — Part 2
1. −8989 = 101(−89) + 0 → −89, 0. 11399 = 999·11 + 410 → 11, 410.
2. −45 = 7(−7) + 4 → div **−7**, mod **4**.
3. **False:** −11 = 3(−4) + 1, and the remainder must satisfy 0 ≤ r < 3, so −11 mod 3 = **1**.

---

# PART 3 — Congruence and modular arithmetic

## 3.1 The idea
A clock: 13:00 and 1:00 look the same on a 12-hour clock, so 13 ≡ 1 (mod 12).

## 3.2 Definitions (NT slides 9–11)
> **a ≡ b (mod m) iff m | (a − b).**
Equivalent forms: same remainder mod m; **a = b + km for some integer k** (NT slide 10, Theorem 4).

"a ≡ b (mod m)" is a **relation** (true/false). "a mod m = r" is a **function** (gives a number in 0…m − 1) (NT slide 11).

## 3.3 Arithmetic rules (NT slides 12–14)
If a ≡ b and c ≡ d (mod m), then **a + c ≡ b + d** and **ac ≡ bd** (mod m). So **reduce first, then compute**:
(a + b) mod m = ((a mod m) + (b mod m)) mod m; ab mod m = ((a mod m)(b mod m)) mod m.

**Division is not always allowed** (NT slides 13, 40): 14 ≡ 8 (mod 6), but 7 ≢ 4 (mod 6). Cancel c only if **gcd(c, m) = 1**.

## 3.4 Worked examples

**Example 3.1 (NT slide 12).** 7 ≡ 2, 11 ≡ 1 (mod 5) → 18 = 7 + 11 ≡ 3 and 77 = 7·11 ≡ 2 (mod 5).

**Example 3.2 — past paper (S23 Final Q5(d), 2 marks).** List all integers between −100 and 100 congruent to −1 modulo 25.
- x ≡ −1 (mod 25) ⇔ x = −1 + 25k (Theorem 4).
- k = −3, …, 4 → **−76, −51, −26, −1, 24, 49, 74, 99** (k = −4 gives −101, k = 5 gives 124: outside).

**Example 3.3 (A3 Q10(c)).** It is 9 o'clock; what time 250 hours later (12-hour clock)? (9 + 250) mod 12 = 259 mod 12 = **7** → 7 o'clock.

**Example 3.4 — past paper (F23 Final Q4(b), 2 marks).** Let d be a positive integer. Prove: m ≡ n (mod d) iff there is an integer t with m = n + dt.
- **(⇒)** Assume m ≡ n (mod d). By definition d | (m − n), so m − n = dt for some integer t. Hence **m = n + dt**.
- **(⇐)** Assume m = n + dt for an integer t. Then m − n = dt, so d | (m − n), i.e. **m ≡ n (mod d)** by definition.
- Both directions hold. ∎
- **Marks:** do "⇒" and "⇐" separately and quote the definition of congruence in each. One direction only = half marks.

## 3.5 Practice — Part 3
1. (A3 Q2(b)) Which are congruent to 7 mod 19: 90, 121, −31, −125?
2. (A3 Q10(a)) Integers between −80 and 80 congruent to −2 mod 21.
3. Prove: if a ≡ b (mod m) then a² ≡ b² (mod m).
4. **Justify (T/F).** "If 2x ≡ 2y (mod 6) then x ≡ y (mod 6)."

### Solutions — Part 3
1. 90 − 7 = 83 ✗; 121 − 7 = 114 = 6·19 ✓; −31 − 7 = −38 ✓; −125 − 7 = −132 ✗ → **121 and −31**.
2. −2 + 21k → **−65, −44, −23, −2, 19, 40, 61**.
3. a = b + km → a² = b² + m(2bk + k²m) → a² ≡ b² (mod m). ∎
4. **False:** 2·1 ≡ 2·4 (mod 6) but 1 ≢ 4; cancelling 2 needs gcd(2, 6) = 1, which fails.

---

# PART 4 — Primes and prime factorization

## 4.1 Definitions (NT slides 27–29)
> **A prime is an integer p > 1 whose only positive factors are 1 and p.** An integer > 1 that is not prime is **composite**. **1 is neither.**

> **Fundamental Theorem of Arithmetic:** every integer > 1 is a prime or a product of primes in exactly one way (up to order). 100 = 2²·5², 999 = 3³·37.

> **Primality test:** if n is composite, it has a prime divisor ≤ √n. **Why:** if n = ab with a > √n and b > √n then ab > n (this is the contraposition proof in Proofs guide Example 3.3). So test primes up to √n only.

## 4.2 Worked examples
**Example 4.1 (A3 Q3(b)).** 96 = 2⁵·3 ; 198 = 2·3²·11 ; 1024 = 2¹⁰ ; 1309 = 7·11·17 ; 2222 = 2·11·101 ; 1717 = 17·101.

**Example 4.2.** Is 221 prime? √221 ≈ 14.9 → test 2, 3, 5, 7, 11, 13 → 13·17 = 221 → **composite**.

## 4.3 Practice — Part 4
1. Is 101 prime? Which primes must you test?
2. Factorize 500 and 999.
3. **Justify (T/F).** "1 is prime because its only divisor is 1 and itself."

### Solutions — Part 4
1. √101 ≈ 10.05 → test 2, 3, 5, 7 → none divide → **prime**.
2. 500 = 2²·5³ ; 999 = 3³·37.
3. **False:** a prime must be greater than 1 (definition).

---

# PART 5 — gcd and lcm

## 5.1 Definitions (NT slides 32–35)
> **gcd(a, b):** the largest integer dividing both. **lcm(a, b):** the smallest positive integer divisible by both.
> **Relatively prime:** gcd = 1. **Pairwise relatively prime:** every pair has gcd 1.

**From factorizations:** **gcd uses the minimum exponent of each prime, lcm the maximum.** Also **gcd(a, b)·lcm(a, b) = ab**.

## 5.2 Worked examples

**Example 5.1 (Quiz guide p.2).** 84 = 2²·3·7, 60 = 2²·3·5 → gcd = 2²·3 = **12**, lcm = 2²·3·5·7 = **420**. Check 12·420 = 5040 = 84·60 ✓.

**Example 5.2 — past paper (S24 Final Q3(a), 2 marks).** gcd and lcm of 3⁷·5³·7³ and 2¹¹·3⁵·5⁹.
- Write every prime in both: 2⁰·3⁷·5³·7³ and 2¹¹·3⁵·5⁹·7⁰.
- **gcd = 2⁰·3⁵·5³·7⁰ = 3⁵·5³** (= 30375) (min exponents).
- **lcm = 2¹¹·3⁷·5⁹·7³** (max exponents).

**Example 5.3 (A3 Q3(a)).** Pairwise relatively prime? 13, 21, 25 → **yes**. 15, 22, 33 → **no** (gcd(15, 33) = 3). 21, 34, 55, 143 → **no** (gcd(55, 143) = 11). 8, 9, 25, 49 → **yes**.

## 5.4 Practice — Part 5
1. (A3 Q4) gcd and lcm of (12, 18, 90), (22, 35, 55), (16, 24, 54, 81), (13, 26, 169, 1001).
2. gcd and lcm of 2³·3²·5 and 2·3⁴·7; verify gcd·lcm = ab.
3. **Justify (T/F).** "gcd(15, 22, 33) = 1, so 15, 22, 33 are pairwise relatively prime."

### Solutions — Part 5
1. 6, 180 ; 1, 770 ; 1, 1296 ; 13, 26026.
2. gcd = 2·3² = **18**, lcm = 2³·3⁴·5·7 = **22680**; 18·22680 = 408240 = 360·1134 ✓.
3. **False:** overall gcd is 1, but gcd(15, 33) = 3 and gcd(22, 33) = 11.

---

# PART 6 — Euclidean algorithm and Bézout

## 6.1 The idea
A common divisor of a and b also divides a − qb, which is the remainder. So swapping (a, b) for (b, remainder) keeps the gcd, and the numbers shrink fast.

## 6.2 Rules (NT slides 36–39)
> **Euclid:** gcd(a, b) = gcd(b, a mod b). The **last nonzero remainder** is the gcd.
> **Bézout's theorem:** for positive a, b there are integers s, t with **gcd(a, b) = s·a + t·b**. s, t are Bézout coefficients; the equation is Bézout's identity.

**Why Euclid's step is true:** if d | a and d | b then d | a − bq = r; if d | b and d | r then d | bq + r = a. Same common divisors → same gcd.

## 6.3 Recipe — extended Euclid (the core skill)
1. Divide big by small: a = q·b + r. Repeat with (b, r) until r = 0.
2. gcd = last nonzero remainder.
3. Rewrite each line as r = a − q·b.
4. Start from the line that gives the gcd and substitute the previous remainder each step. **Never multiply out the big numbers; collect coefficients.**
5. Check s·a + t·b.

## 6.4 Worked examples

**Example 6.1 (NT slide 36).** gcd(91, 287): 287 = 91·3 + 14 ; 91 = 14·6 + 7 ; 14 = 7·2 + 0 → **7**.

**Example 6.2 (NT slide 39).** gcd(252, 198) = 18 as a combination.
```
252 = 1·198 + 54       54 = 252 − 198
198 = 3·54  + 36       36 = 198 − 3·54
 54 = 1·36  + 18       18 = 54 − 36
 36 = 2·18
18 = 54 − (198 − 3·54) = 4·54 − 198 = 4(252 − 198) − 198 = 4·252 − 5·198
Check: 1008 − 990 = 18 ✓
```

**Example 6.3 — past paper (S23 Final Q5(e), 2 marks).** gcd(250, 29) and x, y with d = 250x + 29y.
```
250 = 8·29 + 18
 29 = 1·18 + 11
 18 = 1·11 + 7
 11 = 1·7  + 4
  7 = 1·4  + 3
  4 = 1·3  + 1     → gcd = 1
1 = 4 − 3
  = 4 − (7 − 4)            = 2·4 − 7
  = 2(11 − 7) − 7          = 2·11 − 3·7
  = 2·11 − 3(18 − 11)      = 5·11 − 3·18
  = 5(29 − 18) − 3·18      = 5·29 − 8·18
  = 5·29 − 8(250 − 8·29)   = 69·29 − 8·250
```
**d = 1, x = −8, y = 69.** Check: −2000 + 2001 = 1 ✓.

**Example 6.4 — past paper (M2S24 Q2(d), 2 marks).** gcd(13, 210) as a linear combination; Bézout coefficients.
- 210 = 16·13 + 2 ; 13 = 6·2 + 1 → gcd 1.
- 1 = 13 − 6·2 = 13 − 6(210 − 16·13) = **97·13 − 6·210**. Coefficients 97, −6. Check 1261 − 1260 = 1 ✓.

## 6.5 Practice — Part 6
1. (A3 Q5) gcd(233, 144) as a linear combination.
2. (A3 Q5) gcd(1147, 851) as a linear combination.
3. gcd(662, 414) and Bézout coefficients. [New]
4. **Justify.** State Bézout's theorem.

### Solutions — Part 6
1. Eleven Fibonacci-style steps → 1 = **−55·233 + 89·144** (−12815 + 12816 = 1 ✓).
2. 1147 = 851 + 296 ; 851 = 2·296 + 259 ; 296 = 259 + 37 ; 259 = 7·37 → 37 = 296 − 259 = 3·296 − 851 = **3·1147 − 4·851** ✓.
3. 662 = 414 + 248 ; 414 = 248 + 166 ; 248 = 166 + 82 ; 166 = 2·82 + 2 ; 82 = 41·2 → gcd **2** = **−5·662 + 8·414** (−3310 + 3312 ✓).
4. If a and b are positive integers, there exist integers s and t such that gcd(a, b) = sa + tb.

---

# PART 7 — Modular inverse and linear congruences

## 7.1 The idea
In ordinary numbers 3·(1/3) = 1. Mod 7 there are no fractions, but 3·5 = 15 ≡ 1, so 5 plays the role of "1/3" mod 7.

## 7.2 Definitions and theorem (NT slides 43–47)
> **ā is an inverse of a modulo m if ā·a ≡ 1 (mod m).**
> **An inverse exists iff gcd(a, m) = 1 (m > 1), and it is unique mod m.**
**Why:** Bézout gives sa + tm = 1 → sa ≡ 1 (mod m). If gcd(a, m) = g > 1, every sa + tm is a multiple of g, never 1.

> **Linear congruence ax ≡ b (mod m):** if gcd(a, m) = 1, **x ≡ ā·b (mod m)**.
> General (Quiz guide p.3): d = gcd(a, m). **d ∤ b → no solution.** d | b → divide a, b, m by d, solve, and there are **d solutions mod m**.

## 7.3 Recipe
1. Euclid on (m, a). gcd ≠ 1 → no inverse (go to the general rule).
2. Back-substitute: 1 = s·a + t·m → ā = s mod m (add m if negative).
3. x ≡ ā·b (mod m), reduce.
4. **Check by substituting.**

## 7.4 Worked examples

**Example 7.1 (NT slides 45, 47).** Inverse of 3 mod 7; solve 3x ≡ 4 (mod 7).
- 7 = 2·3 + 1 → 1 = 7 − 2·3 → ā = −2 ≡ **5**.
- x ≡ −2·4 = −8 ≡ **6 (mod 7)**. Check: 18 = 14 + 4 ✓.

**Example 7.2 — past paper (S24 Final Q3(f), 4 marks).** Solve 17x ≡ 4 (mod 36) using a modular inverse.
```
36 = 2·17 + 2
17 = 8·2  + 1     → gcd(17, 36) = 1, inverse exists
1 = 17 − 8·2 = 17 − 8(36 − 2·17) = 17·17 − 8·36
⇒ 17·17 ≡ 1 (mod 36), so 17⁻¹ ≡ 17
x ≡ 17·4 = 68 ≡ 32 (mod 36)
Check: 17·32 = 544 = 15·36 + 4 ✓
```
**x ≡ 32 (mod 36)**, i.e. x = 32 + 36k. (4 marks = Euclid, back-substitution, multiply, check/general solution.)

**Example 7.3 (Quiz guide p.3).** 6x ≡ 8 (mod 14): d = 2 | 8 → 3x ≡ 4 (mod 7) → x ≡ 6 (mod 7) → mod 14: **6 and 13**.

**Example 7.4 (A3 Q7).** 34x ≡ 77 (mod 89): 34⁻¹ ≡ 55 → x ≡ 55·77 = 4235 ≡ **52**. 144x ≡ 4 (mod 233): 144⁻¹ ≡ 89 → x ≡ 356 ≡ **123**.

## 7.5 Practice — Part 7
1. (A3 Q6) Inverses: 3 mod 19; 21 mod 55; 89 mod 233; 100 mod 1001.
2. (A3 Q10(b)) Show 23 is an inverse of 17 mod 30.
3. (NT slide 46) Inverse of 101 mod 4620.
4. Inverse of 7 mod 26 (used in ciphers).
5. Solve 15x ≡ 6 (mod 21). [New]
6. Solve 11x ≡ 5 (mod 26). [New]
7. **Justify.** Does 6 have an inverse mod 15? Why?

### Solutions — Part 7
1. **13** ; **21** (21² = 441 = 8·55 + 1) ; **144** ; **991** (1001 = 10·100 + 1 → −10 ≡ 991).
2. 17·23 = 391 = 13·30 + 1 ≡ 1 ✓.
3. **1601** (101·1601 = 161701 = 35·4620 + 1).
4. 26 = 3·7 + 5, 7 = 5 + 2, 5 = 2·2 + 1 → 1 = 3·26 − 11·7 → **−11 ≡ 15**.
5. gcd 3 | 6 → 5x ≡ 2 (mod 7) → 5⁻¹ ≡ 3 → x ≡ 6 (mod 7) → mod 21: **6, 13, 20**.
6. 11⁻¹ ≡ 19 (mod 26) (1 = 3·26 − 7·11 → −7 ≡ 19) → x ≡ 95 ≡ **17**. Check 187 = 7·26 + 5 ✓.
7. **No:** gcd(6, 15) = 3 ≠ 1.

---

# PART 8 — Putting it together

## 8.1 Traps
1. Negative remainders: −2 mod 5 = 3.
2. "3 | 12" is a statement, not 4.
3. Cancelling without gcd(c, m) = 1.
4. Negative inverse → add m.
5. "Between" is exclusive.
6. Missing primes in gcd/lcm → exponent 0.
7. Back-substitution: collect coefficients, don't multiply out.
8. 1 is not prime.
9. Pairwise ≠ overall relatively prime.
10. ax ≡ b with d > 1 has d solutions mod m, or none.

## 8.2 Mixed test (20 minutes)
1. Integers between −20 and 20 congruent to 3 mod 7.
2. gcd and lcm of 2⁴·3·5² and 2²·3³·7.
3. Inverse of 35 mod 97 by Euclid.
4. Solve 6x ≡ 9 (mod 15).
5. Prove: if a ≡ b (mod m) and c ≡ d (mod m) then a + c ≡ b + d (mod m).

### Solutions — mixed test
1. **−18, −11, −4, 3, 10, 17**.
2. gcd = 2²·3 = **12**; lcm = 2⁴·3³·5²·7 = **75600**.
3. 97 = 2·35 + 27 ; 35 = 27 + 8 ; 27 = 3·8 + 3 ; 8 = 2·3 + 2 ; 3 = 2 + 1 → 1 = 13·97 − 36·35 → **35⁻¹ ≡ −36 ≡ 61** (35·61 = 2135 = 22·97 + 1 ✓).
4. gcd 3 | 9 → 2x ≡ 3 (mod 5) → 2⁻¹ ≡ 3 → x ≡ 9 ≡ 4 (mod 5) → **4, 9, 14 (mod 15)**.
5. a = b + sm, c = d + tm → a + c = (b + d) + (s + t)m → a + c ≡ b + d (mod m). ∎

## 8.3 Cheat sheet
```
a | b ⇔ b = ac (a≠0)          a = dq + r, 0 ≤ r < d (r never negative; q = floor(a/d))
a ≡ b (mod m) ⇔ m | a−b ⇔ same remainder ⇔ a = b + km
Reduce first. Cancel c only if gcd(c,m)=1.
Prime test: primes ≤ √n. 1 is not prime.
gcd = min exponents, lcm = max exponents, gcd·lcm = ab
EUCLID: gcd(a,b) = gcd(b, a mod b); last nonzero remainder
BÉZOUT: back-substitute, collect coefficients, CHECK s·a + t·b
INVERSE: exists ⇔ gcd(a,m)=1; ā = s mod m from 1 = sa + tm
ax ≡ b (mod m): d = gcd(a,m); d∤b → none; else ÷d, x ≡ ā·b, d solutions mod m; CHECK
⇔ proofs: (⇒) and (⇐) separately, quote the definition each time
REPEATS: gcd(250,29): x=−8, y=69 | 13·97 − 6·210 = 1 | 17x≡4 (36) → 32 | −1 mod 25 list
```
