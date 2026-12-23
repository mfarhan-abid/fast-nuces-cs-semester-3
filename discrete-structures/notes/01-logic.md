# 05 — Logic: propositions, conditionals, equivalences, inference, quantifiers

**Time in timetable:** Day 1, Blocks 1–2 — 4 hours (Logic I = Parts 1–4, Logic II = Parts 5–7), plus Block 7 review.
**Weight in finals:** ≈ 15% — **12 marks in every final** (Q1 of F23, S23, S24). Your Mid 1 weak spot, so go slowly.
**Sources:** Week 01 slides (logic part, slides 15–32), Rosen 7e §1.1–1.6, past papers F23 Q1, S23 Q1, S24 Q1. The Logic slide weeks (2–4) are not in your zip, so the book fills the gap. Every truth table and validity claim below was checked by a Python script that tries all rows.

**Notation (slides = Rosen):** ¬ not, ∧ and, ∨ or, ⊕ exclusive or, → if-then, ↔ if and only if, ≡ logically equivalent, T/F true/false.

---

## Roadmap

| Part | Concept | Past-paper questions on it |
|---|---|---|
| 1 | Propositions | (definition / T-F) |
| 2 | Connectives and truth tables | S23 Q1(c), S24 Q1(g) |
| 3 | The conditional p → q (your weak spot) | F23 Q1(a), S24 Q1(b) |
| 4 | Translating English → logic | S23 Q1(a), S24 Q1(g) |
| 5 | Equivalences and laws; tautology / contradiction / contingency | F23 Q1(b)(d), S23 Q1(d), S24 Q1(a) |
| 6 | Arguments and rules of inference | F23 Q1(c), S23 Q1(b)(c), S24 Q1(g) |
| 7 | Predicates and quantifiers | F23 Q1(e)(f), S23 Q1(e)(f), S24 Q1(c)(d) |
| 8 | Exam layout, traps, mixed test, cheat sheet | all |

Each part: **Idea → Definition / rule → Why → Worked examples (exam style) → Past-paper question → Practice → Solutions.**

---

# PART 1 — Propositions

## 1.1 The idea
Logic only works with sentences that are clearly **true or false**, like a light switch that is either ON or OFF. A question, a command or a sentence with an unknown x is not a switch yet.

## 1.2 Definition (Week 01 slide 15, Rosen §1.1)
> **A proposition is a declarative sentence that is either true or false, but not both.**

Letters p, q, r, s are propositional variables. Truth value: T or F (like 1 and 0 in a circuit).

## 1.3 Worked examples
| Sentence | Proposition? | Reason |
|---|---|---|
| Elephants are bigger than mice. | Yes (T) | Declarative, has one truth value (slide 17) |
| 520 < 111 | Yes (F) | Declarative, false |
| What time is it? | No | A question, not declarative |
| Read this carefully. | No | A command |
| x + 1 = 2 | No | Truth depends on x (it becomes a **predicate**, Part 7) |

## 1.4 Practice — Part 1
1. **Definition.** State the definition of a proposition.
2. Which are propositions? (a) Karachi is in Pakistan. (b) Close the door. (c) 2 + 3 = 7. (d) x > 5.
3. **Justify (T/F).** "Every declarative sentence is a proposition." Give a reason.

### Solutions — Part 1
1. A declarative sentence that is either true or false, but not both.
2. (a) Yes, T. (b) No, command. (c) Yes, F. (d) No, truth depends on x.
3. **False.** "x > 5" is declarative but has no truth value until x is fixed.

---

# PART 2 — Connectives and truth tables

## 2.1 The idea
Connectives glue small propositions into bigger ones, like logic gates (NOT, AND, OR) glue wires in a circuit.

## 2.2 The six connectives (Week 01 slides 22–27, Rosen §1.1 Tables 1–6)

| p | q | ¬p | p ∧ q | p ∨ q | p ⊕ q | p → q | p ↔ q |
|---|---|---|---|---|---|---|---|
| T | T | F | T | T | F | **T** | T |
| T | F | F | F | T | T | **F** | F |
| F | T | T | F | T | T | **T** | F |
| F | F | T | F | F | F | **T** | T |

One-line meaning of each:
- **¬p** flips the value.
- **p ∧ q** true only when **both** are true.
- **p ∨ q** (inclusive or) false only when **both** are false.
- **p ⊕ q** (exclusive or) true when **exactly one** is true. "Soup or salad comes with the meal" means ⊕ (slide 25).
- **p → q** false **only** when p is T and q is F (a broken promise, Part 3).
- **p ↔ q** true when p and q have the **same** value.

**Precedence (Rosen §1.1 Table 8):** ¬ first, then ∧, then ∨, then →, then ↔. Use brackets anyway.

## 2.3 How to build a truth table (recipe)
1. Count variables n → **2ⁿ rows** (2 → 4, 3 → 8, 4 → 16).
2. Fill columns in the standard pattern: first variable TTTT FFFF, next TT FF TT FF, last T F T F …
3. Add one column per sub-expression, inside brackets first.
4. Last column = whole expression.

## 2.4 Worked example (Rosen §1.1 Ex 31(c)) — truth table of (p ∨ ¬q) → q

| p | q | ¬q | p ∨ ¬q | (p ∨ ¬q) → q |
|---|---|---|---|---|
| T | T | F | T | T |
| T | F | T | T | **F** |
| F | T | F | F | T |
| F | F | T | T | **F** |

Not all T and not all F → **contingency** (Part 5).

## 2.5 Practice — Part 2
1. How many rows does a truth table for (p → r) ∨ (¬s → ¬t) ∨ (¬u → v) need? (Rosen §1.1 Ex 30(c))
2. Truth table of (p → q) → (q → p). (Rosen §1.1 Ex 31(f))
3. Truth table of (p ∧ q) → (p ∨ q).
4. **Justify.** "Soup or salad comes with an entrée." Inclusive or exclusive or? Why?

### Solutions — Part 2
1. Variables p, r, s, t, u, v = 6 → 2⁶ = **64 rows**.
2. Rows (TT, TF, FT, FF): p→q = T, F, T, T; q→p = T, T, F, T; result **T, T, F, T** (contingency).
3. p∧q = T, F, F, F; p∨q = T, T, T, F; result **T, T, T, T** → tautology.
4. **Exclusive.** The restaurant means one or the other but not both (Week 01 slide 25).

---

# PART 3 — The conditional p → q (your weak spot)

## 3.1 The idea: a promise
"If you get 100% on the final, then you will get an A" (Week 01 slide 26). The teacher **breaks** the promise only if you score 100% and still don't get an A. If you don't score 100%, the promise is not broken, whatever grade you get. That is why p → q is **false only in the row p = T, q = F**.

p is the **hypothesis** (antecedent), q is the **conclusion** (consequent).

## 3.2 Ten English ways to say p → q (Rosen §1.1)

| English | Logic |
|---|---|
| if p, then q | p → q |
| if p, q | p → q |
| q if p | p → q |
| q when p / q whenever p | p → q |
| p implies q | p → q |
| **p only if q** | **p → q** |
| **p is sufficient for q** | **p → q** |
| **q is necessary for p** | **p → q** |
| q unless ¬p | p → q |
| q follows from p | p → q |

**The three that cause mistakes:**
- **"only if" points forward:** "p only if q" = p → q. (The q after "only if" is the conclusion.)
- **"sufficient"** sits on the **left**: sufficient → necessary.
- **"necessary"** sits on the **right**.

Memory picture: `SUFFICIENT  ──→  NECESSARY`. "Having a ticket is necessary to board" = board → ticket.

## 3.3 Converse, inverse, contrapositive (Week 01 slide 28)

From p → q:

| Name | Form | Equivalent to the original? |
|---|---|---|
| Converse | q → p | **No** |
| Inverse | ¬p → ¬q | **No** (but ≡ converse) |
| **Contrapositive** | ¬q → ¬p | **Yes** |

**Why the contrapositive is equivalent:** p → q is false only when p = T, q = F. ¬q → ¬p is false only when ¬q = T and ¬p = F, i.e. q = F, p = T. Same single false row → same truth table. The converse is false when q = T, p = F, a different row, so it is not equivalent.

Biconditional: **p ↔ q ≡ (p → q) ∧ (q → p)**: "p if and only if q", "p is necessary and sufficient for q".

## 3.4 Worked examples

**Example 3.1 (Week 01 slide 28).** "If it rains, then the ground gets wet."
- Converse: If the ground gets wet, then it rains.
- Inverse: If it doesn't rain, then the ground doesn't get wet.
- Contrapositive: If the ground doesn't get wet, then it didn't rain.

**Example 3.2 — past paper (S24 Final Q1(b), 2 marks).** "Divisibility by 21 is a sufficient condition for divisibility by 7." Write it in if-then form, then the converse, inverse and contrapositive.
- *Thinking:* "sufficient" is on the left.
- **If-then:** If an integer is divisible by 21, then it is divisible by 7.
- **Converse:** If an integer is divisible by 7, then it is divisible by 21. (False: 7.)
- **Inverse:** If an integer is not divisible by 21, then it is not divisible by 7. (False: 14.)
- **Contrapositive:** If an integer is not divisible by 7, then it is not divisible by 21. (True, like the original.)

**Example 3.3 — past paper (F23 Final Q1(a), 2 marks).** Write the **converse** of (i) and the **inverse** of (ii).
(i) "It does not rain or it is not foggy only if the sailing race will be held but the lifesaving demonstration will go on."
(ii) "The trophy will be awarded when the sailing race is held and it is foggy."
- Let r: it rains, f: it is foggy, s: the sailing race is held, l: the lifesaving demonstration goes on, t: the trophy is awarded. ("but" = and.)
- (i) "A only if B" = A → B: **(¬r ∨ ¬f) → (s ∧ l)**.
  **Converse (s ∧ l) → (¬r ∨ ¬f):** "If the sailing race is held and the lifesaving demonstration goes on, then it does not rain or it is not foggy."
- (ii) "B when A" = A → B: **(s ∧ f) → t**.
  **Inverse ¬(s ∧ f) → ¬t ≡ (¬s ∨ ¬f) → ¬t:** "If the sailing race is not held or it is not foggy, then the trophy will not be awarded." (De Morgan on the hypothesis.)
- Pattern to remember: first write the statement in symbols, **then** apply converse/inverse, **then** write English.

## 3.5 Practice — Part 3
1. (Rosen §1.1 Ex 22(a)(e)) Write in "if p, then q" form: (a) It is necessary to wash the boss's car to get promoted. (b) You can access the website only if you pay a subscription fee.
2. (Rosen §1.1 Ex 27(b)) Converse, contrapositive, inverse of "I come to class whenever there is going to be a quiz."
3. (Rosen §1.1 Ex 17) True or false? (a) If 1 + 1 = 2, then 2 + 2 = 5. (b) If 1 + 1 = 3, then 2 + 2 = 4. (c) If monkeys can fly, then 1 + 1 = 3.
4. **Justify (T/F).** "A conditional and its converse are logically equivalent." Give a reason.
5. **Justify.** Why is "If 1 + 1 = 3, then 2 + 2 = 5" true?

### Solutions — Part 3
1. (a) If you get promoted, then you washed the boss's car. (b) If you can access the website, then you paid a subscription fee.
2. Original: quiz → come. Converse: If I come to class, then there is going to be a quiz. Contrapositive: If I do not come to class, then there is not going to be a quiz. Inverse: If there is not going to be a quiz, then I do not come to class.
3. (a) **F** (T → F). (b) **T** (hypothesis false). (c) **T** (hypothesis false).
4. **False.** p → q is false at (p, q) = (T, F) but q → p is true there, so the truth tables differ.
5. The hypothesis is false, and a conditional with a false hypothesis is true (it is "vacuously true"); only T → F is false.

---

# PART 4 — Translating English → logic

## 4.1 Recipe
1. Define a letter for each **simple** statement (positive form).
2. Turn negative words into ¬.
3. "and", "but", "however", "nevertheless" → **∧**.
4. "or" → ∨ (⊕ only if "but not both").
5. Conditional words → use the table in Part 3.2.
6. Put brackets around each side before joining.

## 4.2 Worked examples (Week 01 slides 31–32, from Rosen §1.1)
p: You get an A on the final exam. q: You do every exercise in this book. r: You get an A in this class.

| English | Logic |
|---|---|
| You get an A in this class, but you do not do every exercise in this book. | r ∧ ¬q |
| You get an A on the final, you do every exercise, and you get an A in this class. | p ∧ q ∧ r |
| To get an A in this class, it is necessary for you to get an A on the final. | r → p |
| You get an A on the final, but you don't do every exercise; nevertheless, you get an A in this class. | p ∧ ¬q ∧ r |
| Getting an A on the final and doing every exercise is sufficient for getting an A in this class. | (p ∧ q) → r |
| You will get an A in this class if and only if you either do every exercise or you get an A on the final. | r ↔ (q ∨ p) |

**Past paper (S23 Final Q1(a), 2 marks).** P: The exam date is announced. Q: The papers have been ready. R: 20% students expected to be failed.
- (i) "20% students expected to be failed if the papers have been ready." "R if Q" → **Q → R**.
- (ii) "The papers have not been ready only if the exam date is not announced." "A only if B" → **¬Q → ¬P**.
- (iii) "The papers have been ready but 20% students are not expected to be failed." → **Q ∧ ¬R**.

## 4.3 Practice — Part 4
1. (Rosen §1.1 Ex 22(d)) "Willy gets caught whenever he cheats." Symbols with c: Willy cheats, g: Willy gets caught.
2. h: hiking is safe, b: grizzly bears have been seen, r: berries are ripe (Rosen §1.1 Ex 15(e)). "For hiking on the trail to be safe, it is necessary but not sufficient that berries not be ripe along the trail and that grizzly bears not have been seen."
3. "You can't ride the roller coaster if you are under 4 feet tall unless you are older than 16." r: ride, u: under 4 ft, s: older than 16.

### Solutions — Part 4
1. **c → g** ("q whenever p").
2. Necessary: h → (¬r ∧ ¬b). Not sufficient: ¬((¬r ∧ ¬b) → h). Together: **(h → (¬r ∧ ¬b)) ∧ ¬((¬r ∧ ¬b) → h)**.
3. **(u ∧ ¬s) → ¬r** (Rosen §1.2 Example 1).

---

# PART 5 — Equivalences and laws

## 5.1 The idea
Two formulas are **equivalent** if they always give the same truth value, like 2(x + 1) and 2x + 2 in algebra. Laws let you rewrite without drawing a table.

## 5.2 Definitions (Rosen §1.3)
> **Tautology:** always true. **Contradiction:** always false. **Contingency:** neither.
> **p ≡ q** (logically equivalent) **iff p ↔ q is a tautology.**

## 5.3 The laws you must know (Rosen §1.3 Tables 6–8)

| Law | Form |
|---|---|
| Identity | p ∧ T ≡ p, p ∨ F ≡ p |
| Domination | p ∨ T ≡ T, p ∧ F ≡ F |
| Idempotent | p ∨ p ≡ p, p ∧ p ≡ p |
| Double negation | ¬(¬p) ≡ p |
| Commutative | p ∨ q ≡ q ∨ p, p ∧ q ≡ q ∧ p |
| Associative | (p ∨ q) ∨ r ≡ p ∨ (q ∨ r), same for ∧ |
| Distributive | p ∨ (q ∧ r) ≡ (p ∨ q) ∧ (p ∨ r) ; p ∧ (q ∨ r) ≡ (p ∧ q) ∨ (p ∧ r) |
| **De Morgan** | **¬(p ∧ q) ≡ ¬p ∨ ¬q ; ¬(p ∨ q) ≡ ¬p ∧ ¬q** |
| Absorption | p ∨ (p ∧ q) ≡ p ; p ∧ (p ∨ q) ≡ p |
| Negation | p ∨ ¬p ≡ T ; p ∧ ¬p ≡ F |
| **Conditional (implication)** | **p → q ≡ ¬p ∨ q** |
| Contrapositive | p → q ≡ ¬q → ¬p |
| Negation of → | **¬(p → q) ≡ p ∧ ¬q** |
| Exportation | (p ∧ q) → r ≡ p → (q → r) |
| Biconditional | p ↔ q ≡ (p → q) ∧ (q → p) |

**Why p → q ≡ ¬p ∨ q:** both are false only in the row p = T, q = F.

## 5.4 Recipe — simplify / prove with laws
1. Remove → and ↔ first (conditional law).
2. Push ¬ inwards with De Morgan and double negation.
3. Use distributive / absorption / negation / domination to collapse.
4. **Write the law name at the end of every line.** That is where the marks are.

## 5.5 Worked examples

**Example 5.1 — past paper (S24 Final Q1(a), 2 marks).** Find an equivalent proposition without conditionals: (p → ¬q) → (¬p → q).
```
(p → ¬q) → (¬p → q)
≡ (¬p ∨ ¬q) → (p ∨ q)            (conditional law, twice; ¬¬p ≡ p)
≡ ¬(¬p ∨ ¬q) ∨ (p ∨ q)           (conditional law)
≡ (p ∧ q) ∨ (p ∨ q)              (De Morgan, double negation)
≡ (p ∨ (p ∧ q)) ∨ q              (commutative, associative)
≡ p ∨ q                          (absorption)
```
Answer: **p ∨ q** (checked by truth table).

**Example 5.2 — past paper (F23 Final Q1(d), 2 marks).** Negate (¬R ∨ ¬F) → (S ∧ L) and simplify.
```
¬[(¬R ∨ ¬F) → (S ∧ L)]
≡ (¬R ∨ ¬F) ∧ ¬(S ∧ L)           (¬(p → q) ≡ p ∧ ¬q)
≡ (¬R ∨ ¬F) ∧ (¬S ∨ ¬L)          (De Morgan)
```
Also acceptable: ¬(R ∧ F) ∧ ¬(S ∧ L). In words: "It does not rain or it is not foggy, and the sailing race is not held or the lifesaving demonstration does not go on."

**Example 5.3 — past paper (F23 Final Q1(b), 2 marks; = Rosen §1.3 Ex 30).** Prove that Resolution is valid: [(p ∨ q) ∧ (¬p ∨ r)] → (q ∨ r) is a tautology. (Hint in paper: use a conditional identity.)
```
p ∨ q   ≡ ¬q → p                 (conditional law: ¬q → p ≡ q ∨ p, commutative)
¬p ∨ r  ≡ p → r                  (conditional law)
So (p ∨ q) ∧ (¬p ∨ r) ≡ (¬q → p) ∧ (p → r)
From ¬q → p and p → r we get ¬q → r       (hypothetical syllogism)
¬q → r ≡ q ∨ r                   (conditional law, double negation)
```
Hence whenever both premises are true, q ∨ r is true, so the implication is a tautology and Resolution is valid.

**Example 5.4 — past paper (S23 Final Q1(d), 2 marks).** Is ((p ∨ q) ∧ (p → r)) → (q ∨ r) a tautology, contradiction or contingency? Use laws.
- p → r ≡ ¬p ∨ r (conditional law), so the expression is [(p ∨ q) ∧ (¬p ∨ r)] → (q ∨ r), which is exactly Resolution (Example 5.3) → **tautology**.
- Quick check without laws: the conclusion q ∨ r is F only when q = r = F; then the premise becomes p ∧ ¬p ≡ F, so the implication is T.

## 5.6 Practice — Part 5
1. (Rosen §1.3 Ex 7(a)) Use De Morgan to negate "Jan is rich and happy."
2. Show ¬(p ∨ (¬p ∧ q)) ≡ ¬p ∧ ¬q with laws (Rosen §1.3 Example 7).
3. Classify: (a) ¬(p → q) ∧ q (b) (p → q) ∨ (q → p) (c) p ∧ ¬(p ∨ q).
4. (Rosen §1.3 Ex 29) Show (p → q) ∧ (q → r) → (p → r) is a tautology (truth table or laws).
5. (Rosen §1.3 Ex 32) Show (p ∧ q) → r and (p → r) ∧ (q → r) are **not** equivalent.
6. **Justify (T/F).** "If A ≡ B then A ↔ B is a tautology."

### Solutions — Part 5
1. Jan is not rich or Jan is not happy.
2. ¬p ∧ ¬(¬p ∧ q) (De Morgan) ≡ ¬p ∧ (p ∨ ¬q) (De Morgan, double neg.) ≡ (¬p ∧ p) ∨ (¬p ∧ ¬q) (distributive) ≡ F ∨ (¬p ∧ ¬q) (negation) ≡ ¬p ∧ ¬q (identity).
3. (a) (p ∧ ¬q) ∧ q ≡ p ∧ F ≡ F → **contradiction**. (b) (¬p ∨ q) ∨ (¬q ∨ p) ≡ T → **tautology**. (c) p ∧ ¬p ∧ ¬q ≡ F → **contradiction**.
4. It is false only if p → r is F (p = T, r = F); then (p → q) ∧ (q → r) needs q = T and q = F at once, impossible. So never false → tautology.
5. Row p = T, q = F, r = F: (p ∧ q) → r = T, but (p → r) ∧ (q → r) = F ∧ T = F. Different → not equivalent.
6. **True.** That is the definition of logical equivalence.

---

# PART 6 — Arguments and rules of inference

## 6.1 The idea
An argument is a chain: premises → conclusion. It is **valid** if the conclusion **cannot** be false while all premises are true. Validity is about the **form**, not about whether the premises are actually true.

## 6.2 Definitions (Rosen §1.6)
> **An argument with premises p₁, …, pₙ and conclusion q is valid iff (p₁ ∧ … ∧ pₙ) → q is a tautology.**

**Truth-table test:** find every row where **all premises are T**. If q is T in all those rows → valid. One row with premises T and conclusion F → **invalid** (that row is your counterexample).

## 6.3 Rules of inference (Rosen §1.6 Table 1)

| Rule | Form | Example |
|---|---|---|
| **Modus ponens** | p, p → q ∴ q | It rains; if it rains the road is wet ∴ road wet |
| **Modus tollens** | ¬q, p → q ∴ ¬p | Road not wet ∴ it didn't rain |
| Hypothetical syllogism | p → q, q → r ∴ p → r | chain |
| Disjunctive syllogism | p ∨ q, ¬p ∴ q | Either A or B; not A ∴ B |
| Addition | p ∴ p ∨ q | |
| Simplification | p ∧ q ∴ p | |
| Conjunction | p, q ∴ p ∧ q | |
| **Resolution** | p ∨ q, ¬p ∨ r ∴ q ∨ r | |

**Two famous fallacies (invalid):**
- **Affirming the consequent:** p → q, q ∴ p.
- **Denying the antecedent:** p → q, ¬p ∴ ¬q.

## 6.4 Recipe — "use rules of inference to reach a conclusion"
1. Put each premise in symbols, number them.
2. Each new line: the statement, then **(rule, line numbers)**.
3. End with the conclusion.

## 6.5 Worked examples

**Example 6.1 — past paper (F23 Final Q1(c), 2 marks).** p: you will succeed, q: you will work hard. Prove or disprove validity with a truth table.
(i) "You will work hard if you succeed. You will work hard. Therefore, you will succeed." → p → q, q ∴ p.
(ii) "If you succeed, you will work hard. You don't succeed. Therefore, you will not work hard." → p → q, ¬p ∴ ¬q.

| p | q | p → q | (i) premises T? | (i) concl. p | (ii) premises T? | (ii) concl. ¬q |
|---|---|---|---|---|---|---|
| T | T | T | yes | T | no | — |
| T | F | F | no | — | no | — |
| F | T | T | **yes** | **F** | **yes** | **F** |
| F | F | T | no | — | yes | T |

- Row 3 (p = F, q = T) has all premises true and a false conclusion in both arguments → **both invalid**. (i) is affirming the consequent; (ii) is denying the antecedent.

**Example 6.2 — past paper (S24 Final Q1(g), 4 marks).** "If Rochelle gets the supervisor's position and works hard, then she'll get a raise. If she gets the raise, then she'll buy a new car. She has not purchased a new car. Therefore, either Rochelle did not get the supervisor's position or she did not work hard."
- s: gets position, h: works hard, r: gets raise, c: buys car.
- Premises: (s ∧ h) → r, r → c, ¬c. Conclusion: ¬s ∨ ¬h.
- Inference proof (backs up the truth table):
  1. r → c (premise)
  2. ¬c (premise)
  3. ¬r (modus tollens, 1, 2)
  4. (s ∧ h) → r (premise)
  5. ¬(s ∧ h) (modus tollens, 4, 3)
  6. ¬s ∨ ¬h (De Morgan, 5)
- Truth table (16 rows): the only rows where all three premises are true have c = F, r = F, and not (s = h = T); in every such row ¬s ∨ ¬h = T → **valid**. (In the exam draw the 16-row table with columns s, h, r, c, s∧h, (s∧h)→r, r→c, ¬c, ¬s∨¬h and tick the rows where all premises are T.)

**Example 6.3 — past paper (S23 Final Q1(b)(c)).** Premises from S23 Q1(a): (1) Q → R, (2) ¬Q → ¬P, (3) Q ∧ ¬R. Draw conclusions and name rules.
  4. Q (simplification, 3)
  5. ¬R (simplification, 3)
  6. R (modus ponens, 1, 4)
  7. ¬Q (modus tollens, 1, 5)
  8. ¬P (modus ponens, 2, 7)
- [Certain, checked over all 8 rows] **The three premises can never be true together** (line 6 gives R, line 5 gives ¬R). So (premises) → (any conclusion) is a **tautology** (S23 Q1(c)), because its hypothesis is always false. Say this explicitly: "the premises are inconsistent, so the implication is vacuously true in every row."

## 6.6 Practice — Part 6
1. (Rosen §1.6 Ex 3) Name the rule: (a) Alice is a math major. ∴ Alice is a math major or a CS major. (b) If it snows today, the university will close. The university is not closed today. ∴ It did not snow today. (c) If I go swimming, I will stay in the sun too long. If I stay in the sun too long, I will sunburn. ∴ If I go swimming, I will sunburn.
2. (Rosen §1.6 Ex 6 — same story as F23 Q1(a)(d)) Show that "If it does not rain or if it is not foggy, then the sailing race will be held and the lifesaving demonstration will go on", "If the sailing race is held, then the trophy will be awarded", and "The trophy was not awarded" imply "It rained."
3. (Rosen §1.6 Ex 9(c)) "I am either clever or lucky." "I am not lucky." "If I am lucky, then I will win the lottery." What can you conclude?
4. Is p → q, q → r ∴ r → p valid? Give a counterexample row if not.
5. **Justify (T/F).** "An argument with a false conclusion is always invalid."

### Solutions — Part 6
1. (a) Addition. (b) Modus tollens. (c) Hypothetical syllogism.
2. Premises: (¬r ∨ ¬f) → (s ∧ l), s → t, ¬t.
   4. ¬s (modus tollens, s → t, ¬t)
   5. ¬s ∨ ¬l (addition, 4)
   6. ¬(s ∧ l) (De Morgan, 5)
   7. ¬(¬r ∨ ¬f) (modus tollens, premise 1, 6)
   8. r ∧ f (De Morgan, 7)
   9. **r** (simplification, 8) → It rained. ✓
3. **I am clever** (disjunctive syllogism). The lottery premise gives nothing because "lucky" is false.
4. **Invalid.** Row p = F, q = F, r = T: both premises T, r → p = F.
5. **False.** Validity is about form. A valid argument with a false premise can have a false conclusion.

---

# PART 7 — Predicates and quantifiers

## 7.1 The idea
"x > 5" is not a proposition until you give x a value or say "for all x" / "there is an x". Quantifiers turn a sentence with variables into a proposition.

## 7.2 Definitions (Rosen §1.4)
- **Predicate P(x):** a statement about x that becomes a proposition when x is given a value from the **domain**.
- **Universal ∀x P(x):** "P(x) is true for **every** x in the domain." False if **one** counterexample exists.
- **Existential ∃x P(x):** "there is **at least one** x with P(x)." True if one example exists.

**Golden pairing rule (most important line of this part):**
> **∀ goes with →. ∃ goes with ∧.**
> "Every comedian is funny" = ∀x (C(x) → F(x)). "Some comedian is funny" = ∃x (C(x) ∧ F(x)).

Why: ∀x (C(x) ∧ F(x)) would say "everyone is a comedian and funny" (too strong). ∃x (C(x) → F(x)) is true as soon as one non-comedian exists (too weak).

**Negation (De Morgan for quantifiers):**
> **¬∀x P(x) ≡ ∃x ¬P(x)    ¬∃x P(x) ≡ ∀x ¬P(x)**
Flip the quantifier and negate the inside. Then use ¬(p → q) ≡ p ∧ ¬q and De Morgan inside.

**Nested quantifiers:** read left to right. ∀x ∃y (x + y = 0): for every x there is a y (y may depend on x). ∃y ∀x (x + y = 0): one y works for all x (false over ℝ).

## 7.3 Worked examples

**Example 7.1 — past paper (S23 Final Q1(e)(f); = Rosen §1.4 Ex 7).** C(x): x is a comedian, F(x): x is funny, domain all humans.
- (e)(i) "If a human is a comedian then this human is funny." → **∀x (C(x) → F(x))**.
- (e)(ii) "There exists a human that is a comedian and funny." → **∃x (C(x) ∧ F(x))**.
- (f)(i) ∃x (C(x) → F(x)) → "There is a human who, if they are a comedian, is funny." (Equivalently: someone is either not a comedian or is funny.)
- (f)(ii) ¬∃x (C(x) ∧ F(x)) → "No human is both a comedian and funny" / "No comedian is funny."

**Example 7.2 — past paper (S24 Final Q1(c); = Rosen §1.4 Ex 14).** Truth values over the real numbers:
- ∃x (x³ = −1): **True**, x = −1.
- ∀x ((−x)² = x²): **True**, (−x)² = x² for every real x.
- ∃x (x⁴ < x²): **True**, x = 1/2 gives 1/16 < 1/4.
- ∀x (2x > x): **False**, counterexample x = 0 (0 > 0 is false) or x = −1.
- Pattern: ∃ → give **one example**; ∀ false → give **one counterexample**; ∀ true → give the general reason.

**Example 7.3 — past paper (S24 Final Q1(d), 2 marks).** p(x): x is odd, q(x): x² − 1 is even (the paper prints "x − 1"; the statement uses x² − 1), domain integers. Statement: "If x is odd, then x² − 1 is even."
- (i) **∀x (p(x) → q(x))**.
- (ii) Negation: ¬∀x (p(x) → q(x)) ≡ ∃x ¬(p(x) → q(x)) ≡ **∃x (p(x) ∧ ¬q(x))**: "There is an odd integer x such that x² − 1 is not even."

**Example 7.4 — past paper (F23 Final Q1(f), 2 marks).** Express with quantifiers (domain: real numbers):
- (i) "The difference of a real number and itself is zero." → **∀x (x − x = 0)**.
- (ii) "The product of two negative real numbers is not negative." → **∀x ∀y ((x < 0 ∧ y < 0) → xy ≥ 0)** (or → ¬(xy < 0)).

**Example 7.5 — past paper (F23 Final Q1(e), 2 marks).** Loves(x, y), Traveler(x), City(x), Lives(x, y). Translate:
- (i) ∃x ∀y ∀z ((City(x) ∧ Traveler(y) ∧ Lives(z, x)) → (Loves(y, x) ∧ ¬Loves(z, x))) → **"There is a city that every traveler loves but none of its residents loves."**
- (ii) ∀x ∀y ((Traveler(x) ∧ City(y) ∧ Lives(x, y)) → ¬Loves(x, y)) → **"No traveler loves the city they live in."**
- Pattern: the ∃ at the front chooses **one** thing (a city); the ∀'s range over everyone else.

## 7.4 Practice — Part 7
1. (Rosen §1.4 Ex 13) Domain integers. Truth values: (a) ∀n (n + 1 > n) (b) ∃n (2n = 3n) (c) ∃n (n = −n) (d) ∀n (3n ≤ 4n).
2. (Rosen §1.4 Ex 9(a)(b)) P(x): x speaks Russian, Q(x): x knows C++. (a) There is a student who speaks Russian and knows C++. (b) There is a student who speaks Russian but doesn't know C++.
3. Negate ∀x (P(x) → Q(x)) and simplify. Then negate ∃x (P(x) ∧ ¬Q(x)).
4. Write "Every student in your class has a laptop" and its negation in English and symbols (L(x): x has a laptop).
5. **Justify (T/F).** Over integers, ∀x ∃y (x + y = 0) and ∃y ∀x (x + y = 0) have the same truth value.

### Solutions — Part 7
1. (a) **T** (always). (b) **T** (n = 0). (c) **T** (n = 0). (d) **F** (n = −1: −3 ≤ −4 false).
2. (a) ∃x (P(x) ∧ Q(x)). (b) ∃x (P(x) ∧ ¬Q(x)).
3. ∃x (P(x) ∧ ¬Q(x)). Its negation: ∀x (¬P(x) ∨ Q(x)) ≡ ∀x (P(x) → Q(x)).
4. ∀x L(x); negation ∃x ¬L(x): "Some student in your class does not have a laptop."
5. **False.** The first is true (y = −x). The second is false: no single y makes x + y = 0 for every x.

---

# PART 8 — Putting it together

## 8.1 Full-mark layout
- **Translation:** define every letter first ("Let p: …"), then the symbols, then (if asked) the English.
- **Laws:** one transformation per line, **law name in brackets**.
- **Truth table:** all 2ⁿ rows, every intermediate column, then a sentence: "Rows where all premises are true: … In each, the conclusion is true → valid."
- **Inference:** numbered lines with (rule, line numbers).
- **Quantifier truth value:** example or counterexample written out.

## 8.2 Traps
1. "p **only if** q" is p → q, not q → p.
2. Sufficient on the left, necessary on the right.
3. "but", "nevertheless" = ∧.
4. Converse ≢ original. Contrapositive ≡ original.
5. ¬(p → q) is **p ∧ ¬q**, not ¬p → ¬q.
6. De Morgan flips ∧ ↔ ∨.
7. ∀ with →, ∃ with ∧.
8. Negating a quantifier: flip it **and** negate the inside.
9. A truth table with n variables has 2ⁿ rows. Don't skip rows.
10. Inconsistent premises make any argument "valid" (S23 Q1).

## 8.3 Mixed test (20 minutes)
1. Translate, with p: it is cold, q: the heater is on: "The heater is on only if it is cold."
2. Write the converse and contrapositive of: "A positive integer is prime only if it has no divisors other than 1 and itself." (Rosen §1.1 Ex 27(c))
3. Simplify ¬(p → (q ∧ ¬r)) with laws.
4. Is p ∨ q, ¬p ∴ q valid? Name the rule.
5. Over integers, truth value of ∀n (n² ≥ 0) and ∃n (n² = 2). (Rosen §1.4 Ex 15(a)(b))
6. Negate "Some student failed every quiz" (F(x, y): x failed quiz y).

### Solutions — mixed test
1. **q → p**.
2. Original: prime → no other divisors. Converse: If a positive integer has no divisors other than 1 and itself, then it is prime. Contrapositive: If a positive integer has a divisor other than 1 and itself, then it is not prime.
3. p ∧ ¬(q ∧ ¬r) (¬(a → b) ≡ a ∧ ¬b) ≡ **p ∧ (¬q ∨ r)** (De Morgan, double negation).
4. **Valid**, disjunctive syllogism.
5. **T** (squares are never negative); **F** (√2 is not an integer).
6. ∃x ∀y F(x, y) → negation **∀x ∃y ¬F(x, y)**: "Every student passed at least one quiz."

## 8.4 Cheat sheet
```
PROPOSITION: declarative, T or F, not both.
TABLE: n variables → 2ⁿ rows.
p→q false ONLY at T,F.  p↔q true when same.  ⊕ true when different.
p only if q = p→q | q if p = p→q | p sufficient for q = p→q | q necessary for p = p→q
converse q→p (≢) | inverse ¬p→¬q (≢) | CONTRAPOSITIVE ¬q→¬p (≡)
LAWS: p→q ≡ ¬p∨q | ¬(p→q) ≡ p∧¬q | De Morgan ¬(p∧q)≡¬p∨¬q, ¬(p∨q)≡¬p∧¬q
      absorption p∨(p∧q)≡p | distributive | p∨¬p≡T, p∧¬p≡F | (p∧q)→r ≡ p→(q→r)
Tautology / contradiction / contingency.  A ≡ B iff A↔B tautology.
VALID: (premises)→conclusion tautology; check rows with all premises T.
RULES: MP, MT, HS, DS, addition, simplification, conjunction, resolution
FALLACIES: affirming consequent (p→q, q ∴ p), denying antecedent (p→q, ¬p ∴ ¬q)
QUANTIFIERS: ∀ with →, ∃ with ∧.  ¬∀xP ≡ ∃x¬P,  ¬∃xP ≡ ∀x¬P.
∀ false → 1 counterexample; ∃ true → 1 example.
```

---

## Project update
Logic guide written in the balanced format. Status 🔄 until the mixed test is done. Next: Proofs (Day 1, Block 3).
