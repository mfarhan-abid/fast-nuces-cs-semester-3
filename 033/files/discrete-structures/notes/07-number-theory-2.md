# 04 — Number Theory II: CRT, Fermat, big powers, hashing, pseudorandom numbers, check digits, shift cipher, RSA (rebuilt)

**Weight in finals:** 6–8 parts in **every** paper (F23 Q5, S23 Q5, S24 Q3, M2S24 Q2). Pure procedure, so the cheapest marks in the paper. The instructor reuses slide examples and earlier paper questions **word for word** (S24's RSA "HELLO" = NT slide 64; S24's ISBN 007288008 = NT slide 21; the same CRT system in F23 and M2S24).
**Sources:** "Chapter 4 – Number Theory" slides 16–21, 48–66 (cited "NT slide #"), Rosen 7e §4.4–4.6, Quiz guide pp. 3–4, Assignment 3 Q8–13 (`A3-solutions-improved.md`), past papers. Every number was checked in Python.
**Prerequisite:** Guide 03 Parts 6–7 (Euclid, Bézout, inverses). CRT and RSA both need inverses.

---

## Roadmap

| Part | Concept | Past-paper questions |
|---|---|---|
| 1 | Chinese Remainder Theorem | F23 Q5(a)(b), M2S24 Q2(e), A3 Q8–9 |
| 2 | Fermat's little theorem | F23 Q5(c), S23 Q5(g), M2S24 Q2(b) |
| 3 | Big powers by repeated squaring | S24 Q3(b) |
| 4 | Hashing | S23 Q5(c), A3 Q11 |
| 5 | Pseudorandom numbers | F23 Q3(c), S24 Q3(e), A3 Q12 |
| 6 | Check digits (UPC, ISBN-10) | S23 Q5(a)(b), S24 Q3(d), M2S24 Q2(a), F23 Q3(e), A3 Q13 |
| 7 | Shift / Caesar cipher | F23 Q5(d), S23 Q5(f), M2S24 Q2(c) |
| 8 | RSA | S23 Q5(h), S24 Q3(g) |
| 9 | Traps, mixed test, cheat sheet | all |

---

# PART 1 — Chinese Remainder Theorem (CRT)

## 1.1 The idea
You forget how many mangoes you had, but remember the leftovers when counting in 4s, 5s, 7s. Each clue cuts down the possibilities; with coprime group sizes the clues pin down exactly one answer in each block of size m₁m₂…mₙ.

**Tiny example (Quiz guide p.3).** x ≡ 2 (mod 3), x ≡ 3 (mod 5): numbers ≡ 3 mod 5 are 3, 8, 13, …; 8 mod 3 = 2 ✓ → **x ≡ 8 (mod 15)**.

## 1.2 Theorem and construction (NT slides 48–49)
> **If m₁, …, mₙ are pairwise relatively prime positive integers > 1, the system x ≡ aₖ (mod mₖ) has a unique solution modulo m = m₁m₂⋯mₙ.**
> **Construction:** Mₖ = m/mₖ, yₖ = inverse of Mₖ mod mₖ, **x = Σ aₖMₖyₖ (mod m)**.

**Why it works:** term k is ≡ aₖ·1 (mod mₖ) because Mₖyₖ ≡ 1; every other term contains mₖ inside its Mⱼ, so it is ≡ 0 (mod mₖ). Each congruence "sees" only its own term.

## 1.3 Recipe (exam layout)
1. State that the moduli are pairwise relatively prime.
2. m = product; Mₖ = m/mₖ.
3. Reduce Mₖ mod mₖ, find yₖ (trial or Euclid); show "Mₖyₖ ≡ 1".
4. x = Σ aₖMₖyₖ mod m.
5. **Check x in every congruence**; write "all solutions: x + mt".

Table: `k | aₖ | mₖ | Mₖ | Mₖ mod mₖ | yₖ | aₖMₖyₖ`

## 1.4 Worked examples

**Example 1.1 (NT slide 50, Sun-Tsu).** x ≡ 2 (3), 3 (5), 2 (7). m = 105; M = 35, 21, 15; y = 2, 1, 1 → x = 140 + 63 + 30 = 233 ≡ **23 (mod 105)**.

**Example 1.2 — past paper (F23 Final Q5(a)(b) = M2S24 Q2(e), 4 marks).** A farm: groups of 11 leave 6, of 16 leave 13, of 21 leave 9, of 25 leave 19. Minimum number of animals. (State and use linear congruences, Euclid, Bézout, CRT.)
- Linear congruences: x ≡ 6 (mod 11), x ≡ 13 (mod 16), x ≡ 9 (mod 21), x ≡ 19 (mod 25).
- Pairwise relatively prime: 11 prime, 16 = 2⁴, 21 = 3·7, 25 = 5² ✓. m = 92400.

| k | aₖ | mₖ | Mₖ | Mₖ mod mₖ | yₖ | aₖMₖyₖ |
|---|---|---|---|---|---|---|
| 1 | 6 | 11 | 8400 | 7 | 8 (7·8 = 56 ≡ 1) | 403200 |
| 2 | 13 | 16 | 5775 | 15 | 15 (225 ≡ 1) | 1126125 |
| 3 | 9 | 21 | 4400 | 11 | 2 (22 ≡ 1) | 79200 |
| 4 | 19 | 25 | 3696 | 21 | 6 (126 ≡ 1) | 421344 |

- Euclid/Bézout for one inverse (named, since the paper asks): 25 = 1·21 + 4, 21 = 5·4 + 1 → 1 = 21 − 5·4 = 21 − 5(25 − 21) = 6·21 − 5·25 → 21·6 ≡ 1 (mod 25), so y₄ = 6 (Bézout's theorem).
- x = 2029869 ≡ **89469 (mod 92400)**.
- Check: 89469 = 11·8133 + 6 ✓, 16·5591 + 13 ✓, 21·4260 + 9 ✓, 25·3578 + 19 ✓.
- **Minimum: 89,469 animals.**

**Example 1.3 (A3 Q9, mangoes).** x ≡ 3 (4), 2 (5), 6 (7), 0 (9). m = 1260; M = 315, 252, 180, 140; y = 3, 3, 3, 2 → 2835 + 1512 + 3240 + 0 = 7587 ≡ **27**. Check ✓ all four.

**Example 1.4 (NT slide 52, rabbits).** x ≡ 4 (5), 6 (8), 8 (9) → **134 (mod 360)**.

## 1.5 Practice — Part 1
1. (A3 Q8(i)) x ≡ 2 (3), 1 (4), 3 (5).
2. (A3 Q8(ii)) x ≡ 1 (2), 2 (5), 3 (7), 4 (9).
3. x ≡ 1 (3), 2 (4), 3 (5). [New]
4. **Definition.** State the Chinese Remainder Theorem.
5. **Justify.** Can CRT be applied directly to x ≡ 1 (mod 6), x ≡ 3 (mod 4)?

### Solutions — Part 1
1. m = 60; M = 20, 15, 12; y = 2, 3, 3 → 80 + 45 + 108 = 233 ≡ **53**.
2. m = 630; M = 315, 126, 90, 70; y = 1, 1, 6, 4 → 315 + 252 + 1620 + 1120 = 3307 ≡ **157**.
3. m = 60; y = 2, 3, 3 → 40 + 90 + 108 = 238 ≡ **58** (58 = 19·3 + 1 = 14·4 + 2 = 11·5 + 3 ✓).
4. See 1.2.
5. **No:** gcd(6, 4) = 2, so the moduli are not pairwise relatively prime.

---

# PART 2 — Fermat's little theorem

## 2.1 The idea
Powers mod a prime repeat in a cycle whose length divides p − 1. So a huge exponent can be cut down to its remainder mod p − 1.

## 2.2 Theorem (NT slide 66)
> **If p is prime and p ∤ a, then aᵖ⁻¹ ≡ 1 (mod p).** Also aᵖ ≡ a (mod p) for every a.

**Use:** N = (p − 1)q + r → aᴺ = (aᵖ⁻¹)^q·aʳ ≡ **aʳ (mod p)**. Always **write the conditions** "p is prime, p ∤ a".

## 2.3 Worked examples

**Example 2.1 (NT slide 66).** 7²²² mod 11: 11 prime, 11 ∤ 7 → 7¹⁰ ≡ 1. 222 = 22·10 + 2 → 7² = 49 ≡ **5**.

**Example 2.2 — past paper (F23 Final Q5(c), 2 marks).** 7²⁰¹⁹ mod 13.
- 13 prime, 13 ∤ 7 → 7¹² ≡ 1 (mod 13).
- 2019 = 12·168 + 3 → 7²⁰¹⁹ ≡ 7³ = 343 = 26·13 + 5 → **5**.

**Example 2.3 — past paper (S23 Final Q5(g), 2 marks).** 2^1,000,000 mod 127.
- 127 prime, 127 ∤ 2 → 2¹²⁶ ≡ 1.
- 1,000,000 = 126·7936 + 64 → ≡ 2⁶⁴.
- 2⁷ = 128 ≡ 1 → 2⁶⁴ = (2⁷)⁹·2 ≡ **2**.

**Example 2.4 — past paper (M2S24 Q2(b), 2 marks).** 15³⁵ mod 19.
- 19 prime, 19 ∤ 15 → 15¹⁸ ≡ 1. 35 = 18 + 17 → ≡ 15¹⁷.
- 15² ≡ 16, 15⁴ ≡ 9, 15⁸ ≡ 5, 15¹⁶ ≡ 6 → 15¹⁷ ≡ 6·15 = 90 ≡ **14**.
- Check: 15·14 = 210 ≡ 1, so 15³⁵ = 15³⁶/15 ≡ 15⁻¹ = 14 ✓.

## 2.4 Practice — Part 2
1. (Quiz guide) 3¹⁰⁰ mod 7.
2. 5²⁰⁰³ mod 7. [New]
3. **Justify (T/F).** "5¹⁰⁰ mod 10 can be done by Fermat with p = 10."

### Solutions — Part 2
1. 100 = 16·6 + 4 → 3⁴ = 81 ≡ **4**.
2. 2003 = 6·333 + 5 → 5⁵ = 3125 ≡ **3**.
3. **False:** 10 is not prime.

---

# PART 3 — Big powers by repeated squaring

## 3.1 When
The modulus is not prime (713 = 23·31) or the paper says "without Fermat".

## 3.2 Recipe
1. Write the exponent as a sum of powers of 2 (43 = 32 + 8 + 2 + 1).
2. Table a^(2ʲ) mod m: square the previous entry, reduce.
3. Multiply the entries you need, reducing after each product.

## 3.3 Worked example — past paper (S24 Final Q3(b), 2 marks). 12⁴³ mod 713 without Fermat.
```
12¹  ≡ 12
12²  ≡ 144
12⁴  ≡ 144² = 20736 ≡ 59
12⁸  ≡ 59²  = 3481  ≡ 629
12¹⁶ ≡ 629² = 395641 ≡ 639
12³² ≡ 639² = 408321 ≡ 485
12⁴³ = 12³²·12⁸·12²·12¹ ≡ 485·629 = 305065 ≡ 614 → 614·144 = 88416 ≡ 4 → 4·12 = 48
```
**12⁴³ mod 713 = 48.**

## 3.4 Practice — Part 3
1. 7¹⁷ mod 77 (needed for RSA in Part 8).
2. 3²⁰ mod 50.

### Solutions — Part 3
1. 7² = 49; 7⁴ ≡ 2401 ≡ 14; 7⁸ ≡ 196 ≡ 42; 7¹⁶ ≡ 1764 ≡ 70; 7¹⁷ ≡ 490 ≡ **28**.
2. 3² = 9; 3⁴ = 81 ≡ 31; 3⁸ ≡ 961 ≡ 11; 3¹⁶ ≡ 121 ≡ 21; 3²⁰ = 3¹⁶·3⁴ ≡ 21·31 = 651 ≡ **1**.

---

# PART 4 — Hashing

## 4.1 Definition (NT slide 17)
> **A hashing function h assigns a memory location h(k) to the record with key k. Common choice: h(k) = k mod m** (m = number of locations, 0 … m − 1).
Two keys with the same location = **collision**. Simple fix (Rosen §4.5, linear probing): use the next free location.

## 4.2 Worked example — past paper (S23 Final Q5(c), 2 marks).
Memory 0 … 64, h(x) = (x + 9) mod 65, values 63, 509, 197, 832, 652.
- h(63) = 72 mod 65 = **7**; h(509) = 518 mod 65 = **63**; h(197) = 206 mod 65 = **11**; h(832) = 841 mod 65 = **61**; h(652) = 661 mod 65 = **11**.
- 197 and 652 **collide** at 11 → place 652 at the next free location, **12**.

## 4.3 Practice — Part 4
1. (A3 Q11(a)) h(k) = k mod 97 for SSNs 045678912, 172839465, 231907856, 908172635.
2. **Justify.** Why is h(k) = k mod m an onto function onto {0, …, m − 1}?

### Solutions — Part 4
1. **60, 15, 62, 47**.
2. For each location r, the key k = r itself maps to r (NT slide 17: "all memory locations are possible").

---

# PART 5 — Pseudorandom numbers

## 5.1 Definitions (NT slides 18–19, Rosen §4.5)
> **Linear congruential generator: xₙ₊₁ = (a·xₙ + c) mod m** — modulus m, multiplier a, increment c, seed x₀.
> **Power generator: xₙ₊₁ = xₙᵈ mod p.**
Sequences eventually repeat; state the period.

## 5.2 Worked examples

**Example 5.1 (NT slide 19).** xₙ₊₁ = (7xₙ + 4) mod 9, x₀ = 3 → 7, 8, 6, 1, 2, 0, 4, 5, 3, 7, … (period 9).

**Example 5.2 — past paper (F23 Final Q3(c)).** Seed 1, multiplier 2, increment 1, modulus 10.
- xₙ₊₁ = (2xₙ + 1) mod 10: E6 = **3**, E7 = **7**, E8 = 15 mod 10 = **5**, E9 = 11 mod 10 = **1**, E10 = **3**.

**Example 5.3 — past paper (S24 Final Q3(e), 2 marks).** Power generator p = 7, d = 3, x₀ = 2.
- x₁ = 2³ mod 7 = 1, x₂ = 1³ mod 7 = 1, … → **2, 1, 1, 1, …** (stuck at 1: a poor choice of parameters).

## 5.3 Practice — Part 5
1. (A3 Q12) xₙ₊₁ = (3xₙ + 2) mod 13, x₀ = 1, ten iterations.
2. xₙ₊₁ = (5xₙ + 3) mod 8, x₀ = 2. Period? [New]

### Solutions — Part 5
1. 1, 5, 4, 1, 5, 4, 1, 5, 4, 1, 5 (period 3).
2. 2, 5, 4, 7, 6, 1, 0, 3, 2 → **period 8** (full).

---

# PART 6 — Check digits (UPC, ISBN-10)

## 6.1 Rules (NT slides 20–21)
> **UPC (12 digits): 3x₁ + x₂ + 3x₃ + x₄ + … + 3x₁₁ + x₁₂ ≡ 0 (mod 10).** Weights 3, 1, 3, 1, … from the left.
> **ISBN-10: x₁₀ ≡ Σ_{i=1}^{9} i·xᵢ (mod 11)**, equivalently **Σ_{i=1}^{10} i·xᵢ ≡ 0 (mod 11)**. 10 is written X.

**Why they work:** changing one digit changes the weighted sum by a non-multiple of the modulus, so the congruence fails. ISBN also catches swapped adjacent digits because 11 is prime.

## 6.2 Recipe
- UPC check digit: S = 3(odd positions 1–11) + (even positions 2–10); x₁₂ = (−S) mod 10.
- ISBN check digit: x₁₀ = (1x₁ + … + 9x₉) mod 11.
- Validity: full weighted sum ≡ 0?

## 6.3 Worked examples

**Example 6.1 — past paper (S23 Final Q5(b), 2 marks).** UPC check digit for 69277198116.
- Odd positions 6, 2, 7, 9, 1, 6 → 31 → ×3 = 93. Even positions 9, 7, 1, 8, 1 → 26. S = 119.
- 119 + x₁₂ ≡ 0 (mod 10) → **x₁₂ = 1**.

**Example 6.2 — past paper (M2S24 Q2(a)).** UPC 73232184434: 3(7+2+2+8+4+4) + (3+3+1+4+3) = 81 + 14 = 95 → **5**.

**Example 6.3 — past paper (S24 Final Q3(d) = NT slide 21).** ISBN-10 starting 007288008.
- 1·0 + 2·0 + 3·7 + 4·2 + 5·8 + 6·8 + 7·0 + 8·0 + 9·8 = 189 → 189 mod 11 = **2**.

**Example 6.4 — past paper (S23 Final Q5(a), 2 marks).** Is 1259731286 a valid ISBN-10?
- Σ i·xᵢ = 1 + 4 + 15 + 36 + 35 + 18 + 7 + 16 + 72 + 60 = 264 = 24·11 ≡ 0 → **valid**. (This is how the operator verifies it.)

**Note on F23 Q3(e):** the ISBN digits come from the edge weights of F23's graph (Part 5's LCG values in chapter order); apply Example 6.4's check to that 10-digit string.

## 6.4 Practice — Part 6
1. (A3 Q13(a)) UPC check digits for 84512379046 and 59031246780.
2. (A3 Q13(b)) Valid UPCs? 725272730706, 041220187625.
3. (A3 Q13(c)) ISBN check digit for 0-306-40615.
4. (A3 Q13(d)) ISBN 0-131-4Q091-4: find Q.
5. **Justify.** A valid UPC has a digit 4 in an odd position changed to 7. Is the error detected?

### Solutions — Part 6
1. **5** and **1**.
2. First **valid**; second **not valid**.
3. Σ = 145 → **2**.
4. **Q = 7**.
5. **Yes:** the sum changes by 3·3 = 9 ≢ 0 (mod 10).

---

# PART 7 — Shift / Caesar cipher

## 7.1 Rules (NT slides 55–58)
A = 0, B = 1, …, Z = 25.
> **Encrypt f(p) = (p + k) mod 26; decrypt f⁻¹(c) = (c − k) mod 26.** Caesar: k = 3.
```
A B C D E F G H I J K  L  M  N  O  P  Q  R  S  T  U  V  W  X  Y  Z
0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25
```

## 7.2 Worked examples

**Example 7.1 — past paper (F23 Final Q5(d), 2 marks).** f(p) = (p + 3) mod 26, ciphertext "Hwlhqqh Ehcrxw".
- Shift back 3: H→E, w→t, l→i, h→e, q→n, q→n, h→e ; E→B, h→e, c→z, r→o, x→u, w→t → **"ETIENNE BEZOUT"**.

**Example 7.2 — past paper (S23 Final Q5(f), 2 marks).** k = 7, "XBLZAPVU WHWLY" → (c − 7) mod 26 → **"QUESTION PAPER"** (X 23→16 Q, B 1→−6≡20 U, …).

**Example 7.3 — past paper (M2S24 Q2(c)).** Encrypt "HOW ARE YOU", k = 3 → **"KRZ DUH BRX"**.

## 7.3 Practice — Part 7
1. (NT slide 57) Encrypt "STOP GLOBAL WARMING", k = 11.
2. (NT slide 58) Decrypt "LEWLYPLUJL PZ H NYLHA ALHJOLY", k = 7.
3. Decrypt "HFQHZQFYTW", k = 5. [New]

### Solutions — Part 7
1. **"DEZA RWZMLW HLCXTYR"**.
2. **"EXPERIENCE IS A GREAT TEACHER"**.
3. **"CALCULATOR"**.

---

# PART 8 — RSA

## 8.1 The idea
A padlock anyone can close (public key e, n) but only the owner can open (private key d). Closing = raise to e, opening = raise to d. Finding d needs (p − 1)(q − 1), which needs the factors of n.

## 8.2 Rules (NT slides 62–65)
1. Primes p, q. **n = pq, φ = (p − 1)(q − 1).**
2. e with **gcd(e, φ) = 1**.
3. **d = e⁻¹ mod φ** (Guide 03 Part 7).
4. **Encrypt C = Mᵉ mod n; decrypt M = Cᵈ mod n.** Each block M < n.

## 8.3 Worked examples

**Example 8.1 (NT slide 63).** p = 7, q = 17 → n = 119, φ = 96, e = 5, d = 77 (5·77 = 385 = 4·96 + 1). M = 19 → C = 19⁵ mod 119 = **66**; 66⁷⁷ mod 119 = 19 ✓.

**Example 8.2 — past paper (S24 Final Q3(g), 4 marks; = NT slide 64).** Encrypt "HELLO", p = 7, q = 11, e = 17.
- n = 77, φ = 60, gcd(17, 60) = 1 ✓; d = 53 (17·53 = 901 = 15·60 + 1).
- H = 7, E = 4, L = 11, L = 11, O = 14.
- C = M¹⁷ mod 77: **28, 16, 44, 44, 42** (7¹⁷ by squaring in Part 3 Practice 1).
- Ciphertext **28 16 44 44 42**; decrypting with d = 53 gives 07 04 11 11 14 ✓ (NT slide 65).

**Example 8.3 — past paper (S23 Final Q5(h), 2 marks).** Encrypt "SOLUTION", n = 5·7 = 35, e = 11.
- φ = 24, gcd(11, 24) = 1 ✓. Cipher equation **C = M¹¹ mod 35**. (d = 11 since 121 = 5·24 + 1.)
- S 18 → 2 ; O 14 → 14 ; L 11 → 16 ; U 20 → 20 ; T 19 → 24 ; I 8 → 22 ; O 14 → 14 ; N 13 → 27.
- Ciphertext **2 14 16 20 24 22 14 27**.

## 8.4 Practice — Part 8
1. p = 5, q = 11, e = 3: find d and encrypt "HI". [New]
2. **Justify.** Why must gcd(e, φ) = 1?
3. **Justify.** Why must each message block be less than n?

### Solutions — Part 8
1. n = 55, φ = 40, d = 27 (81 = 2·40 + 1). H = 7 → 343 ≡ **13**; I = 8 → 512 ≡ **17**.
2. So that d = e⁻¹ mod φ exists (Guide 03 Part 7).
3. Because results are reduced mod n; two blocks that differ by n would encrypt the same way and could not be told apart.

---

# PART 9 — Putting it together

## 9.1 "State the theorem" lines (F23 Q5 says "state and use")
- **CRT:** If m₁, …, mₙ are pairwise relatively prime positive integers > 1, the system x ≡ aₖ (mod mₖ) has a unique solution modulo m₁⋯mₙ.
- **Bézout:** For positive integers a, b there exist integers s, t with gcd(a, b) = sa + tb.
- **Euclid's step:** if a = bq + r then gcd(a, b) = gcd(b, r).
- **Inverse:** if gcd(a, m) = 1 and m > 1, a has a unique inverse mod m.
- **Fermat:** p prime, p ∤ a ⇒ aᵖ⁻¹ ≡ 1 (mod p).

## 9.2 Traps
1. CRT needs pairwise coprime moduli; say so.
2. Inverse of Mₖ is mod mₖ, not mod m.
3. Fermat needs p prime and p ∤ a.
4. Reduce the exponent mod p − 1, not mod p.
5. Report hash collisions.
6. UPC weights start with 3.
7. ISBN check digit 10 = X.
8. Shift decrypt is minus k; wrap negatives (+26).
9. RSA blocks < n; A = 0 unless told otherwise (state it).
10. Give all CRT solutions: x + mt.

## 9.3 Mixed test (25 minutes)
1. x ≡ 3 (mod 5), 4 (mod 7), 1 (mod 8). [New]
2. 2²⁰²⁶ mod 13 by Fermat. [New]
3. UPC check digit for 03600029145.
4. Decrypt "KHOOR" (Caesar).
5. RSA p = 3, q = 11, e = 7: d and encrypt M = 2.

### Solutions — mixed test
1. m = 280; M = 56, 40, 35; y = 1, 3, 3 → 168 + 480 + 105 = 753 ≡ **193** (193 = 38·5 + 3 = 27·7 + 4 = 24·8 + 1 ✓).
2. 2¹² ≡ 1; 2026 = 12·168 + 10 → 2¹⁰ = 1024 ≡ **10** (1024 = 78·13 + 10).
3. Odd positions 0, 6, 0, 2, 1, 5 → 14 → ×3 = 42; even positions 3, 0, 0, 9, 4 → 16; S = 58 → check digit **2**.
4. **"HELLO"**.
5. n = 33, φ = 20, d = 3 (21 ≡ 1); C = 2⁷ = 128 mod 33 = **29**.

## 9.4 Cheat sheet
```
CRT (pairwise coprime): m = Πmₖ, Mₖ = m/mₖ, yₖ = Mₖ⁻¹ mod mₖ, x = ΣaₖMₖyₖ mod m. CHECK ALL.
FERMAT: p prime, p∤a ⇒ a^(p−1) ≡ 1.  aᴺ ≡ a^(N mod (p−1)) (mod p)
SQUARING: a, a², a⁴, a⁸ … mod m; multiply the binary pieces
HASH: h(k) = k mod m; collisions → next free slot
LCG: xₙ₊₁ = (a xₙ + c) mod m ;  POWER GEN: xₙ₊₁ = xₙᵈ mod p
UPC: 3x₁+x₂+3x₃+…+3x₁₁+x₁₂ ≡ 0 (mod 10)
ISBN-10: x₁₀ = Σ_{1}^{9} i·xᵢ mod 11 (10 = X); valid ⇔ Σ_{1}^{10} i·xᵢ ≡ 0 (mod 11)
SHIFT: E = (p+k) mod 26, D = (c−k) mod 26, A=0…Z=25, Caesar k=3
RSA: n=pq, φ=(p−1)(q−1), gcd(e,φ)=1, d=e⁻¹ mod φ, C=Mᵉ mod n, M=Cᵈ mod n
REPEATS: CRT 11/16/21/25 → 89469 | HELLO p7 q11 e17 → 28 16 44 44 42 | ISBN 007288008 → 2
```
