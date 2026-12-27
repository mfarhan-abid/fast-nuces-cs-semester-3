# 10 — Functions

**Weight in finals:** ≈ 6% (14 of 238 marks): F23 Q2(b)–(f) (10 marks in one question block!), S23 Q2(a), S24 Q2(b), S24 Q3(c). Functions also come back inside Counting (number of functions), Number Theory (f(x) = 2x mod 5, hashing, ciphers) and Graphs (isomorphism = a bijection).
**Sources:** Week 07 Functions slides; Rosen 7e §2.3; Assignment 2 Q1, Q2, Q3, Q13, Q14 (Final Solutions); Study Guide — Functions and Relations (24 p); past papers. Every value below was checked in Python.

**Notation (slides):** f: A → B; f(a) = b; range = f(A); image of a subset S is f(S); **composition (f∘g)(x) = f(g(x)) — g acts first**; f⁻¹ = inverse; ⌊x⌋ floor, ⌈x⌉ ceiling.

**Two slide slips to know [Certain, checked against the definitions]:**
1. The Linda/Max/Kathy/Peter slide says "the range of f is C". It is not: New York is never hit, so the range is {Moscow, Boston, Hong Kong} ≠ C. Range = codomain only when f is onto.
2. The onto slide's symbols dropped out; the correct definition is "for every b ∈ B there is an a ∈ A with f(a) = b" (range = codomain), which is what the slide's next sentence says.

---

## Roadmap

| Part | Concept | Past-paper questions |
|---|---|---|
| 1 | What a function is; domain, codomain, range, image, pre-image, image of a set | F23 Q2(b), S24 Q2(b) |
| 2 | One-to-one, onto, bijection (and how to prove/disprove) | S24 Q3(c), F23 Q2(c) |
| 3 | Inverse functions | S23 Q2(a), F23 Q2(c), A2 Q14 |
| 4 | Composition | F23 Q2(d)(e)(f), A2 Q3 |
| 5 | Floor, ceiling, factorial, partial functions, increasing/decreasing | S24 Q2(b), A2 Q1, Q2 |
| 6 | Traps, full-mark layout, mixed test, cheat sheet | all |

**What the instructor likes [Certain, from the papers]:** a small finite function given as ordered pairs, then "is it invertible / find f∘g and g∘f / if g∘f is onto must f be onto?" (F23 Q2(c)–(e)); a linear inverse on ℝ (S23 Q2(a)); "write f as ordered pairs, one-one or onto? Explain" with a mod function (S24 Q3(c)); a floor-function image (S24 Q2(b) = A2 Q1(i) word for word).

---

# PART 1 — What a function is

## 1.1 The idea
A function is a **vending machine**: each button (input) gives **exactly one** item (output). The machine is broken if some button gives nothing, or if one button gives two different items. Two buttons giving the same item is fine.

## 1.2 Definitions (Week 07 slides; Rosen §2.3 Definitions 1–2)
- **Function:** "Let A and B be nonempty sets. A function f from A to B, denoted f: A → B, is an assignment of **each** element of A to **exactly one** element of B."
- **As ordered pairs:** f ⊆ A × B containing **one and only one** pair (a, b) for every a ∈ A.
- **Domain** = A (the inputs). **Codomain** = B (where outputs are allowed to land).
- If f(a) = b: b is the **image** of a; a is a **pre-image** of b.
- **Range** = f(A) = the set of all images (what is actually hit). **Range ⊆ codomain**.
- **Image of a subset** S ⊆ A: f(S) = {f(s) | s ∈ S} — **a set**.
- **Equal functions:** same domain, same codomain, same output for every input.

## 1.3 How to test "is it a function?"
Look at every element of the **domain** (never at the codomain):
- 0 arrows out → not a function. 2 or more arrows out → not a function. Exactly 1 arrow out of each → function.
```
   A        B              A        B
   a ─────► x              a ─────► x
   b ──┐    y              b ──┬──► y      ← b has two outputs: NOT a function
   c ──┴──► z              c   └──► z      ← c has none: NOT a function
   function (b, c share z: fine)
```

## 1.4 Worked examples

**Example 1.1 (Week 07 slide, image of a subset)** A = {a, b, c, d, e}, B = {1, 2, 3, 4}, f(a) = 2, f(b) = 1, f(c) = 4, f(d) = 1, f(e) = 1.
f({b, c, d}) = {1, 4, 1} = **{1, 4}** (write each value once). Range f(A) = **{1, 2, 4}** (3 is never hit, so range ≠ codomain).

**Example 1.2 (past paper, F23 Q2(b), 2 marks)** "Consider the function g: ℤ → ℤ defined by g(n) = n² + 1. Find g(1) and g({1}). Is g(1) = g({1})? If not, why?"
*Thinking:* g(1) is the image of an **element**; g({1}) is the image of a **set**.
- g(1) = 1² + 1 = **2** (an integer).
- g({1}) = {g(1)} = **{2}** (a set containing 2).
- **Not equal:** 2 is a number and {2} is a set; a number is never equal to a set (2 ∈ {2}, but 2 ≠ {2}).
*Pattern to remember:* f(element) = element; f(set) = set.

**Example 1.3 (past paper, S24 Q2(b), 2 marks = A2 Q1(i) = Rosen §2.3 Ex 31(a))** "Let f(x) = ⌊x²/3⌋. Find f(S) if S = {−2, −1, 0, 1, 2, 3}."
| x | −2 | −1 | 0 | 1 | 2 | 3 |
|---|---|---|---|---|---|---|
| x²/3 | 4/3 | 1/3 | 0 | 1/3 | 4/3 | 3 |
| ⌊x²/3⌋ | 1 | 0 | 0 | 0 | 1 | 3 |
f(S) = **{0, 1, 3}** (each value once).

**Example 1.4 (A2 Q13)** Students related to two courses each: R = {(Ali, DB), (Ali, AI), …}. Is R a function from students to courses? **No** — Ali has two outputs (DB and AI); a function gives exactly one.

## 1.5 Practice — Part 1
1. **Definition:** Define a function f: A → B. Define range. How is the range different from the codomain?
2. **Justify (T/F):** "If two different elements of A have the same image, f is not a function." Reason?
3. (Rosen §2.3 Ex 1) Why is f not a function from ℝ to ℝ if (a) f(x) = 1/x (b) f(x) = √x (c) f(x) = ±√(x² + 1)?
4. (Rosen §2.3 Ex 2) Is f a function from ℤ to ℝ? (a) f(n) = ±n (b) f(n) = √(n² + 1) (c) f(n) = 1/(n² − 4).
5. (A2 Q1(ii)) f(x) = ⌊x²/3⌋, S = {0, 1, 2, 3, 4, 5}. Find f(S).
6. (Rosen §2.3 Ex 30(a)(b)) S = {−1, 0, 2, 4, 7}. Find f(S) if (a) f(x) = 1 (b) f(x) = 2x + 1.
7. (Week 07 slide) f(Linda) = Moscow, f(Max) = Boston, f(Kathy) = Hong Kong, f(Peter) = Boston, codomain C = {Boston, New York, Hong Kong, Moscow}. Find the range, f({Max, Peter}), and the pre-image of Boston.

### Solutions — Part 1
1. An assignment of each element of A to exactly one element of B. Range = {f(a) | a ∈ A}, the outputs actually produced; codomain = B, the declared target. Range ⊆ codomain, and they are equal exactly when f is onto.
2. **False.** That is allowed (it only means f is not one-to-one). f fails to be a function only if an element of A has **no** image or **more than one**.
3. (a) f(0) undefined. (b) √x undefined for x < 0. (c) two values for every x.
4. (a) No: two values (except n = 0). (b) Yes: √(n² + 1) is a real number for every integer. (c) No: undefined at n = ±2.
5. Values 0, 0, 1, 3, 5, 8 → **{0, 1, 3, 5, 8}**.
6. (a) **{1}**. (b) {−1, 1, 5, 9, 15}.
7. Range = **{Moscow, Boston, Hong Kong}** (New York not hit); f({Max, Peter}) = **{Boston}**; pre-image of Boston = **Max and Peter**.

---

# PART 2 — One-to-one, onto, bijection

## 2.1 The idea
Guests (domain) choose seats (codomain).
- **One-to-one (injective):** no two guests share a seat. Empty seats allowed.
- **Onto (surjective):** every seat is taken. Sharing allowed.
- **Bijection:** both — a perfect pairing.
```
  one-to-one, not onto       onto, not one-to-one        bijection
  a ──► x                    a ──► x                     a ──► x
  b ──► y                    b ──┘                       b ──► y
  c ──► z                    c ──► y                     c ──► z
        w (empty)            d ──► z
```

## 2.2 Definitions (Week 07 slides; Rosen §2.3 Definitions 5, 7, 8)
- **One-to-one / injective:** "f(a) = f(b) implies a = b for all a and b in the domain." Equivalent: a ≠ b → f(a) ≠ f(b).
- **Onto / surjective:** for every b ∈ B there is an a ∈ A with f(a) = b. Equivalent: **range = codomain**.
- **Bijection / one-to-one correspondence:** one-to-one **and** onto.
- **Finite-set shortcuts:** if |A| > |B| f cannot be one-to-one (pigeonhole); if |A| < |B| f cannot be onto; if |A| = |B| then one-to-one ⇔ onto.

## 2.3 Recipes (these lines earn the marks)
**Prove one-to-one:** "Let a, b ∈ A with f(a) = f(b). … (algebra) … ∴ a = b. Hence f is one-to-one."
**Disprove one-to-one:** give **two different inputs with the same output**: "f(2) = f(−2) = 5 but 2 ≠ −2."
**Prove onto:** "Let y ∈ B be arbitrary. Choose x = (solve f(x) = y for x). Then x ∈ A and f(x) = y." (Check x really is in the domain!)
**Disprove onto:** name **one element of the codomain that is never hit**, with a reason: "f(n) = 2n + 3 is always odd, so 0 has no pre-image."
**Finite function given as pairs:** list the outputs; repeated output → not one-to-one; missing codomain element → not onto.

## 2.4 Why the finite shortcuts work
One-to-one uses |A| different outputs, so needs |A| ≤ |B|. Onto needs every one of the |B| outputs hit by at least one input, so needs |A| ≥ |B|. If |A| = |B| and no output is repeated, all |B| outputs are used.

## 2.5 Worked examples

**Example 2.1 (past paper, S24 Q3(c), 2 marks)** "Let f be the function from X = {2, 3, 4, 5, 6, 7} into Y = {0, 1, 2, 3, 4} defined by f(x) = 2x (mod 5). Write f as a set of ordered pairs. Is f one-one or onto? Explain."
| x | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|
| 2x | 4 | 6 | 8 | 10 | 12 | 14 |
| 2x mod 5 | 4 | 1 | 3 | 0 | 2 | 4 |
f = {(2, 4), (3, 1), (4, 3), (5, 0), (6, 2), (7, 4)}.
- **Not one-to-one:** f(2) = f(7) = 4 but 2 ≠ 7. (Also |X| = 6 > |Y| = 5, so it could never be.)
- **Onto:** range = {0, 1, 2, 3, 4} = Y — every element of Y has a pre-image.

**Example 2.2 (A2 Q3(b))** f(a) = 2a + 3, g(a) = 3a + 2 on ℤ.
- f one-to-one: 2a + 3 = 2b + 3 ⇒ 2a = 2b ⇒ a = b.
- f not onto ℤ: 2a + 3 is always odd, so no even integer (e.g. 0) is hit.
- g not onto ℤ: g(a) = 0 needs a = −2/3 ∉ ℤ.

**Example 2.3 (Rosen §2.3 Example 12 type)** f: ℤ → ℤ, f(x) = x². **Not one-to-one:** f(1) = f(−1) = 1. **Not onto:** −1 is never a square.
*Same formula, different sets:* f: ℝ⁺ → ℝ⁺, f(x) = x² **is** a bijection. Always state the domain and codomain before deciding.

**Example 2.4 (Rosen §2.3 Ex 10–11)** Functions {a, b, c, d} → itself:
(a) a→b, b→a, c→c, d→d: one-to-one **and** onto. (b) a→b, b→b, c→d, d→c: not one-to-one (a, b → b), not onto (a missed). (c) a→d, b→b, c→c, d→d: not one-to-one (a, d → d), not onto (a missed).

## 2.6 Practice — Part 2
1. **Definition:** Define one-to-one and onto. Write the one-to-one definition in quantifiers.
2. **Justify (T/F):** "A function from a 5-element set to a 4-element set can be one-to-one." Reason?
3. **Justify (T/F):** "Every strictly increasing function from ℝ to ℝ is one-to-one." Reason?
4. (Rosen §2.3 Ex 12–13) For f: ℤ → ℤ decide one-to-one and onto: (a) n − 1 (b) n² + 1 (c) n³ (d) ⌈n/2⌉.
5. (Rosen §2.3 Ex 22) Bijection from ℝ to ℝ? (a) −3x + 4 (b) −3x² + 7 (c) (x + 1)/(x + 2) (d) x⁵ + 1.
6. (Rosen §2.3 Ex 20) Give a function ℕ → ℕ that is (a) one-to-one but not onto (b) onto but not one-to-one.
7. [New] f: {1, 2, 3, 4, 5, 6} → {0, 1, …, 6}, f(x) = x² mod 7. Write f as ordered pairs. One-to-one? Onto?
8. [New] f: {0, 1, …, 6} → {0, 1, …, 6}, f(x) = 3x mod 7. Is f a bijection?

### Solutions — Part 2
1. One-to-one: f(a) = f(b) → a = b, i.e. ∀a ∀b (f(a) = f(b) → a = b). Onto: ∀y ∈ B ∃x ∈ A (f(x) = y).
2. **False.** 5 inputs into 4 outputs: by pigeonhole two inputs share an output.
3. **True.** If a ≠ b, say a < b, then f(a) < f(b), so f(a) ≠ f(b) (slides: strictly monotone ⇒ one-to-one).
4. (a) one-to-one ✓, onto ✓ (pre-image of y is y + 1). (b) neither (f(1) = f(−1); 0 not hit). (c) one-to-one ✓, not onto (2 is not a cube). (d) not one-to-one (⌈1/2⌉ = ⌈2/2⌉ = 1), onto ✓ (pre-image of m is 2m).
5. (a) **Yes** (inverse (4 − y)/3). (b) No (f(1) = f(−1)). (c) **Not even a function** ℝ → ℝ (undefined at x = −2). (d) **Yes** (inverse (y − 1)^{1/5}).
6. (a) f(n) = n + 1 (0 never hit). (b) f(n) = ⌊n/2⌋ (0 and 1 both → 0; every m is hit by 2m).
7. f = {(1,1), (2,4), (3,2), (4,2), (5,4), (6,1)}. Not one-to-one (f(3) = f(4) = 2). Not onto (0, 3, 5, 6 are not hit).
8. Outputs 0, 3, 6, 2, 5, 1, 4 — all 7 different, so one-to-one; same-size finite sets, so onto too. **Bijection** (because gcd(3, 7) = 1).

---

# PART 3 — Inverse functions

## 3.1 The idea
The inverse **undoes** f: if f "adds 3", f⁻¹ "subtracts 3". To undo, every output must come from **exactly one** input — so only bijections have inverses.

## 3.2 Definition (Week 07 slides; Rosen §2.3 Definition 9)
"The inverse function of the bijection f: A → B is the function f⁻¹: B → A with **f⁻¹(b) = a whenever f(a) = b**." A function with an inverse is called **invertible**.

## 3.3 Why it must be a bijection (slides)
- **One-to-one** guarantees uniqueness: if f(a₁) = f(a₂) = b, f⁻¹(b) would need two values.
- **Onto** guarantees completeness: if b is never hit, f⁻¹(b) has no value.
Both together → f⁻¹ is a proper function.

## 3.4 Recipe — find the inverse of a formula
1. Show f is one-to-one and onto (or say why not — then "not invertible" + reason).
2. Write y = f(x). Solve for x in terms of y.
3. f⁻¹(y) = that expression. Check: f(f⁻¹(y)) = y.

## 3.5 Worked examples

**Example 3.1 (past paper, S23 Q2(a), 2 marks)** "Let f: ℝ → ℝ be defined by f(x) = 2x − 3. Find an inverse of f if it exists, otherwise give the reason."
- One-to-one: 2a − 3 = 2b − 3 ⇒ 2a = 2b ⇒ a = b.
- Onto: for any y ∈ ℝ take x = (y + 3)/2 ∈ ℝ; then f(x) = 2·(y + 3)/2 − 3 = y.
- So f is a bijection and invertible. y = 2x − 3 ⇒ x = (y + 3)/2.
- **f⁻¹(y) = (y + 3)/2.** Check: f((y + 3)/2) = y + 3 − 3 = y ✓.

**Example 3.2 (past paper, F23 Q2(c), 2 marks)** A = {2, 3}, B = {a, b, c}, C = {5}; f = {(2, a), (3, b)}, g = {(a, 5), (b, 5), (c, 5)}. "Are f and g invertible?"
- **f is not invertible:** f is one-to-one, but **not onto** — c ∈ B has no pre-image, so f⁻¹(c) would be undefined. (Also |A| = 2 ≠ |B| = 3, so no bijection is possible.)
- **g is not invertible:** g is onto (5 is hit) but **not one-to-one** — g(a) = g(b) = 5 with a ≠ b, so g⁻¹(5) would have three values.

**Example 3.3 (A2 Q14)** F(C) = (9/5)C + 32. One-to-one (F(c₁) = F(c₂) ⇒ c₁ = c₂). y = (9/5)C + 32 ⇒ C = (5/9)(y − 32). **F⁻¹(x) = (5/9)(x − 32)**; F⁻¹(95) = 35 °C.

**Example 3.4 (Week 07 slide, finite)** f(a) = 2, f(b) = 3, f(c) = 1 on {a, b, c} → {1, 2, 3} is a bijection; **f⁻¹(1) = c, f⁻¹(2) = a, f⁻¹(3) = b** (reverse every arrow).

## 3.6 Practice — Part 3
1. **Definition:** Define the inverse of a function. Which functions have one?
2. **Justify (T/F):** "f: ℝ → ℝ, f(x) = x² is invertible." Reason?
3. (Rosen §2.3 Ex 39) Show f(x) = ax + b (a ≠ 0) from ℝ to ℝ is invertible and find f⁻¹.
4. (Week 07 slide, Example 2) f: ℤ → ℤ, f(x) = x + 1. Invertible? Inverse?
5. (Rosen §2.3 Ex 29) Why is f(x) = |x| from ℝ to ℝ≥0 not invertible? Which domain restriction fixes it?
6. [New] f: ℝ → ℝ, f(x) = (5x + 1)/3. Find f⁻¹ and check it.

### Solutions — Part 3
1. For a bijection f: A → B, f⁻¹: B → A with f⁻¹(b) = a iff f(a) = b. Only bijections are invertible.
2. **False.** f(2) = f(−2) = 4 (not one-to-one) and −1 is never hit (not onto).
3. One-to-one: ax₁ + b = ax₂ + b ⇒ x₁ = x₂ (a ≠ 0). Onto: x = (y − b)/a gives f(x) = y. **f⁻¹(y) = (y − b)/a**.
4. Bijection (shift); **f⁻¹(y) = y − 1**.
5. |2| = |−2| (not one-to-one). Restrict the domain to x ≥ 0: then |x| = x and f⁻¹(y) = y.
6. y = (5x + 1)/3 ⇒ 3y = 5x + 1 ⇒ **f⁻¹(y) = (3y − 1)/5**. Check: f((3y − 1)/5) = (3y − 1 + 1)/3 = y ✓.

---

# PART 4 — Composition

## 4.1 The idea
A factory line: g does its job first, then f works on g's output. (f∘g)(x) = f(g(x)) — **read right to left**.

## 4.2 Definition (Week 07 slides; Rosen §2.3 Definition 10)
"Let g: A → B and f: B → C. The composition f∘g is the function from A to C defined by **(f∘g)(a) = f(g(a))**."
**Condition:** f∘g is defined only when **the range of g ⊆ the domain of f**.
**Usually f∘g ≠ g∘f.**

## 4.3 Why the condition
f(g(a)) means feeding g's output into f. If g outputs something f has never heard of, f(g(a)) is meaningless.

## 4.4 Facts worth quoting (Rosen §2.3 Ex 33–35)
- f, g one-to-one ⇒ f∘g one-to-one. f, g onto ⇒ f∘g onto.
- **If f∘g is onto, then f (the outer, last one) must be onto** — but g need not be.
- **If f∘g is one-to-one, then g (the inner, first one) must be one-to-one** — but f need not be.
- f⁻¹∘f = identity on A, f∘f⁻¹ = identity on B.

## 4.5 Worked examples

**Example 4.1 (Week 07 slide; A2 Q3(a))** f(x) = 2x + 3, g(x) = 3x + 2 on ℤ.
(f∘g)(x) = f(3x + 2) = 2(3x + 2) + 3 = **6x + 7**. (g∘f)(x) = g(2x + 3) = 3(2x + 3) + 2 = **6x + 11**. Not equal.

**Example 4.2 (Week 07 slide, finite)** g on {a, b, c}: g(a) = b, g(b) = c, g(c) = a; f: {a, b, c} → {1, 2, 3}: f(a) = 3, f(b) = 2, f(c) = 1.
f∘g: a ↦ f(b) = 2, b ↦ f(c) = 1, c ↦ f(a) = 3. **g∘f is not defined:** the range of f is {1, 2, 3}, not a subset of g's domain {a, b, c}.

**Example 4.3 (past paper, F23 Q2(d), 2 marks)** f: A → B, g: B → C with A = {2, 3}, B = {a, b, c}, C = {5}, f = {(2, a), (3, b)}, g = {(a, 5), (b, 5), (c, 5)}. "Find f∘g and g∘f. If any does not exist, give proper reason."
- **g∘f** (f first, then g): A → C. (g∘f)(2) = g(f(2)) = g(a) = 5; (g∘f)(3) = g(b) = 5. **g∘f = {(2, 5), (3, 5)}.**
- **f∘g does not exist:** f∘g means g first, giving 5, then f(5); but 5 ∉ A = domain of f (range of g = {5} ⊄ {2, 3}).

**Example 4.4 (past paper, F23 Q2(e), 2 marks)** "If f∘g OR g∘f obtained in part (d) is an onto function, must f be onto?"
- g∘f = {(2, 5), (3, 5)} maps onto C = {5}, so **g∘f is onto**.
- **No, f need not be onto:** in this very example f misses c ∈ B, yet g∘f is onto. (What *must* be onto is the outer function g: if g∘f is onto then g is onto.) The counterexample is the given data itself — say so.

**Example 4.5 (past paper, F23 Q2(f), 2 marks)** "Is the composition obtained in part (d) a POSET relation?"
- A poset relation is a relation **on one set** that is reflexive, antisymmetric and transitive.
- g∘f = {(2, 5), (3, 5)} ⊆ A × C is a relation **from A to C**, not on a single set, so it **cannot be a partial order**. Even viewed on the set {2, 3, 5}, it is **not reflexive** ((2, 2) ∉ g∘f), so it is not a POSET. (Antisymmetric and transitive do hold vacuously — mention that for full marks.) See guide 11 for the properties.

## 4.6 Practice — Part 4
1. **Definition:** Define f∘g. When is it defined?
2. **Justify (T/F):** "f∘g = g∘f for all functions f, g: ℝ → ℝ." Reason with a counterexample.
3. (Rosen §2.3 Ex 36) f(x) = x² + 1, g(x) = x + 2 on ℝ. Find f∘g and g∘f.
4. (Rosen §2.3 Ex 33(a)) Prove: if f and g are one-to-one, then f∘g is one-to-one.
5. [New] f = {(1, x), (2, y), (3, x)} from {1, 2, 3} to {x, y}; g = {(x, 7), (y, 9)} from {x, y} to {7, 9}. Find g∘f. Is f∘g defined? Is g∘f onto? one-to-one?
6. [New] If g∘f is one-to-one, must g be one-to-one? Use f(x) = x on {1} and g: {1, 2} → {0}.

### Solutions — Part 4
1. (f∘g)(x) = f(g(x)); defined when range(g) ⊆ domain(f).
2. **False.** f(x) = 2x + 3, g(x) = 3x + 2: f∘g = 6x + 7, g∘f = 6x + 11.
3. f∘g = (x + 2)² + 1 = **x² + 4x + 5**; g∘f = x² + 1 + 2 = **x² + 3**.
4. Suppose (f∘g)(a) = (f∘g)(b), i.e. f(g(a)) = f(g(b)). Since f is one-to-one, g(a) = g(b) (def. of one-to-one). Since g is one-to-one, a = b. Hence f∘g is one-to-one. ∎
5. g∘f = {(1, 7), (2, 9), (3, 7)}. f∘g is not defined (range of g = {7, 9} ⊄ {1, 2, 3}). g∘f is onto {7, 9}; not one-to-one ((1, 7), (3, 7)).
6. **No.** g∘f: {1} → {0} is one-to-one (one input), but g(1) = g(2) = 0 is not one-to-one. (It is the **inner** function f that must be one-to-one.)

---

# PART 5 — Floor, ceiling and other important functions

## 5.1 The idea
Floor rounds **down** to an integer, ceiling rounds **up**. On the number line, ⌊x⌋ is the integer at or to the left of x, ⌈x⌉ the integer at or to the right.
```
   −3     −2     −1      0      1      2
    |------|------|------|------|------|
            ⌊−1.5⌋=−2  ⌈−1.5⌉=−1        (round toward −∞ / +∞, not toward 0!)
```

## 5.2 Definitions and properties (Week 07 slides; Rosen §2.3 Definition 12, Table 1)
- **⌊x⌋ = the largest integer ≤ x. ⌈x⌉ = the smallest integer ≥ x.**
- ⌊x⌋ = n ⇔ n ≤ x < n + 1. ⌈x⌉ = n ⇔ n − 1 < x ≤ n.
- x − 1 < ⌊x⌋ ≤ x ≤ ⌈x⌉ < x + 1.
- ⌊−x⌋ = −⌈x⌉, ⌈−x⌉ = −⌊x⌋.
- ⌊x + n⌋ = ⌊x⌋ + n, ⌈x + n⌉ = ⌈x⌉ + n (n integer).
- **Factorial:** f(n) = n! = 1·2⋯n, 0! = 1 (slides).
- **Partial function:** defined only on part of the domain (slides: f(n) = √n from ℤ to ℝ is defined only for n ≥ 0).
- **Increasing** if x < y → f(x) ≤ f(y); **strictly increasing** if x < y → f(x) < f(y) (same for decreasing with ≥, >).
- **Identity function** i_A(x) = x is a bijection.

## 5.3 Applications (slides; Rosen §2.3 Examples 22–23)
- Bytes needed for 100 bits of data: ⌈100/8⌉ = **13**.
- ATM cells (424 bits each) in 1 minute at 500 kbit/s: ⌊30,000,000/424⌋ = **70,754**.
Rule: "how many full packets fit" → floor; "how many containers needed" → ceiling.

## 5.4 Proof recipe for floor/ceiling identities
Write x = n + ε with n = ⌊x⌋ and 0 ≤ ε < 1, then split into cases on ε.

## 5.5 Worked examples

**Example 5.1 (A2 Q2; Rosen §2.3 Ex 54)** Prove ⌊−x⌋ = −⌈x⌉.
Let ⌈x⌉ = n. Then n − 1 < x ≤ n (definition of ceiling). Multiply by −1 (inequalities reverse): −n ≤ −x < −n + 1. So −n is the largest integer ≤ −x, i.e. ⌊−x⌋ = −n = −⌈x⌉ (definition of floor). ∎ Check: x = 2.3: ⌊−2.3⌋ = −3 = −⌈2.3⌉ ✓.

**Example 5.2 (Week 07 slide; Rosen §2.3 Example 26)** Prove that for every real x, ⌊2x⌋ = ⌊x⌋ + ⌊x + 1/2⌋.
Let x = n + ε, n = ⌊x⌋, 0 ≤ ε < 1.
- **Case 1: 0 ≤ ε < 1/2.** 2x = 2n + 2ε with 0 ≤ 2ε < 1, so ⌊2x⌋ = 2n. x + 1/2 = n + (ε + 1/2) with 1/2 ≤ ε + 1/2 < 1, so ⌊x + 1/2⌋ = n. RHS = n + n = 2n = LHS.
- **Case 2: 1/2 ≤ ε < 1.** 2x = 2n + 1 + (2ε − 1) with 0 ≤ 2ε − 1 < 1, so ⌊2x⌋ = 2n + 1. x + 1/2 = (n + 1) + (ε − 1/2) with 0 ≤ ε − 1/2 < 1/2, so ⌊x + 1/2⌋ = n + 1. RHS = n + n + 1 = 2n + 1 = LHS. ∎

**Example 5.3 (disproof)** "⌈x + y⌉ = ⌈x⌉ + ⌈y⌉ for all reals." **False:** x = y = 1/2: ⌈1⌉ = 1 but ⌈1/2⌉ + ⌈1/2⌉ = 2.

## 5.6 Practice — Part 5
1. **Definition:** Define ⌊x⌋ and ⌈x⌉.
2. **Justify (T/F):** "⌊x⌋ = −⌈−x⌉ for every real x." Reason?
3. (Rosen §2.3 Ex 8) Find (a) ⌊1.1⌋ (b) ⌈1.1⌉ (c) ⌊−0.1⌋ (d) ⌈−0.1⌉ (e) ⌈2.99⌉ (f) ⌈−2.99⌉ (g) ⌊1/2 + ⌈1/2⌉⌋ (h) ⌈⌊1/2⌋ + ⌈1/2⌉ + 1/2⌉.
4. (A2 Q1(iii)) f(x) = ⌊x²/3⌋, S = {1, 5, 7, 11}. Find f(S).
5. Prove ⌈−x⌉ = −⌊x⌋.
6. (Rosen §2.3 Ex 20(d)) Give a function ℕ → ℕ that is neither one-to-one nor onto.
7. [New] How many 8-bit bytes are needed to store 1000 bits?

### Solutions — Part 5
1. ⌊x⌋ = largest integer ≤ x; ⌈x⌉ = smallest integer ≥ x.
2. **True.** From the property ⌈−x⌉ = −⌊x⌋, multiply both sides by −1: ⌊x⌋ = −⌈−x⌉. (Check x = 2.3: −⌈−2.3⌉ = −(−2) = 2 = ⌊2.3⌋.)
3. (a) 1 (b) 2 (c) −1 (d) 0 (e) 3 (f) −2 (g) ⌊1/2 + 1⌋ = 1 (h) ⌈0 + 1 + 1/2⌉ = 2.
4. 0, 8, 16, 40 → **{0, 8, 16, 40}**.
5. Let ⌊x⌋ = m, so m ≤ x < m + 1 (definition). Multiply by −1: −m − 1 < −x ≤ −m. So −m is the smallest integer ≥ −x: ⌈−x⌉ = −m = −⌊x⌋. ∎
6. f(n) = 0 for all n (0 = f(1) = f(2), and 1 is never hit).
7. ⌈1000/8⌉ = **125**.

---

# PART 6 — Traps, full-mark layout, mixed test, cheat sheet

## 6.1 Traps
1. **f(1) vs f({1}):** a number vs a set (F23 Q2(b)).
2. **Image of a set lists each value once:** {1, 4, 1} = {1, 4}.
3. **Range ≠ codomain** unless f is onto (the slide slip).
4. **Domain/codomain change the answer:** x² is a bijection on ℝ⁺ → ℝ⁺ but neither on ℤ → ℤ.
5. **Onto proof must check the pre-image lies in the domain:** for 2n + 3 on ℤ, x = (y − 3)/2 is not an integer when y is even.
6. **Composition order:** f∘g = g first. f∘g undefined when range(g) ⊄ domain(f) — give that reason in words.
7. **"If g∘f is onto must f be onto?"** → No; the **outer** function g must be onto. (If g∘f is one-to-one, the **inner** f must be one-to-one.)
8. **Floor of negatives:** ⌊−0.1⌋ = −1, not 0.
9. **Not a function at all** (division by zero, ±, two arrows out) — say that before testing one-to-one/onto.

## 6.2 How a full-mark answer looks (2 marks)
```
f(x) = 2x − 3, f: ℝ → ℝ.
1-1: f(a) = f(b) ⇒ 2a − 3 = 2b − 3 ⇒ a = b.                  ← method line (1 mark)
Onto: for y ∈ ℝ, x = (y+3)/2 ∈ ℝ gives f(x) = y.
∴ bijection ⇒ invertible, f⁻¹(y) = (y + 3)/2.                ← answer + reason (1 mark)
```
For "not invertible": name the exact failure with the element ("c has no pre-image", "g(a) = g(b) = 5").

## 6.3 Mixed test (20 minutes, 6 × 2 marks)
1. f: ℤ → ℤ, f(n) = 3n − 1. One-to-one? Onto? Justify.
2. f = {(1, b), (2, c), (3, a)} from {1, 2, 3} to {a, b, c}. Is f invertible? If yes, give f⁻¹ as ordered pairs.
3. f(x) = x² − 1, g(x) = 2x + 1 on ℝ. Find f∘g and g∘f, and (f∘g)(2).
4. Find f(S) for f(x) = ⌈x/2⌉, S = {−3, −2, −1, 0, 1, 2, 3}.
5. Prove or disprove: ⌊x + y⌋ = ⌊x⌋ + ⌊y⌋ for all real x, y.
6. f: ℝ → ℝ, f(x) = 7 − 4x. Find f⁻¹ if it exists.

### Solutions — mixed test
1. One-to-one: 3a − 1 = 3b − 1 ⇒ a = b ✓. Not onto: 3n − 1 = 0 ⇒ n = 1/3 ∉ ℤ, so 0 has no pre-image.
2. Every output appears once and every element of {a, b, c} is hit → bijection. **f⁻¹ = {(a, 3), (b, 1), (c, 2)}**.
3. f∘g = (2x + 1)² − 1 = **4x² + 4x**; g∘f = 2(x² − 1) + 1 = **2x² − 1**; (f∘g)(2) = 16 + 8 = **24**.
4. ⌈−1.5⌉ = −1, ⌈−1⌉ = −1, ⌈−0.5⌉ = 0, 0, ⌈0.5⌉ = 1, 1, ⌈1.5⌉ = 2 → **{−1, 0, 1, 2}**.
5. **False:** x = y = 1/2: ⌊1⌋ = 1 but ⌊1/2⌋ + ⌊1/2⌋ = 0.
6. One-to-one and onto (linear, slope ≠ 0). y = 7 − 4x ⇒ **f⁻¹(y) = (7 − y)/4**. Check: 7 − 4·(7 − y)/4 = y ✓.

## 6.4 Cheat sheet
```
FUNCTION: each a ∈ A → exactly ONE b ∈ B. Check arrows OUT of the domain.
domain A | codomain B | range f(A) ⊆ B | f(S) is a SET | f(1) ≠ f({1})
1-1:  f(a)=f(b) ⇒ a=b      disprove: f(x₁)=f(x₂), x₁≠x₂
ONTO: ∀y ∃x f(x)=y (range = codomain)   disprove: name a y never hit
BIJECTION = 1-1 + onto ⇔ invertible.  |A|>|B| → not 1-1 ; |A|<|B| → not onto
INVERSE: y = f(x) → solve for x → f⁻¹(y); check f(f⁻¹(y)) = y
COMPOSITION: (f∘g)(x) = f(g(x)) (g first). Needs range(g) ⊆ dom(f). f∘g ≠ g∘f usually.
  g∘f onto ⇒ g (outer) onto, f need not be.  g∘f 1-1 ⇒ f (inner) 1-1.
FLOOR ⌊x⌋ largest int ≤ x ; CEILING ⌈x⌉ smallest int ≥ x ; ⌊−x⌋ = −⌈x⌉ ; ⌊x+n⌋ = ⌊x⌋+n
  "how many fit" → floor ; "how many needed" → ceiling. Proofs: x = n + ε, cases on ε.
strictly increasing/decreasing ⇒ 1-1 ; # functions m-set→n-set = nᵐ ; # 1-1 = P(n,m)
REPEATS: g(1)=2, g({1})={2} | f(S)={0,1,3} | 2x mod 5: not 1-1, onto | 2x−3 → (y+3)/2
         F23: f not onto, g not 1-1 → neither invertible; g∘f={(2,5),(3,5)}, f∘g undefined
```
