# Practice pack — Sets + IE, Logic, Proofs, Functions, Relations, Graphs
Built 2026-12-18.
Every past-paper question below already has a full worked solution in the guide named next to it.
[New] questions have their answer key at the end of each section (checked in Python where numeric).

---

## 1. SETS + INCLUSION–EXCLUSION (Guide 08)

### Must-do past-paper / F25 (solutions in Guide 08 unless stated)
1. **F25 Q1(g)** A = {x | x multiple of 2}, B = {x | x multiple of 3}. Describe A ∩ B, A ∪ B, A − B. *(answer: multiples of 6; multiples of 2 or 3; multiples of 2 but not 3)*
2. **F25 Q1(f)** (i) represent a subset as a bit string; (ii) product of multisets A·B. *(setup lost; practise with [New] S5, S6 below)*
3. **F23 Q2(a)** Venn diagram of (A ∩ Bᶜ) ∪ (A ∩ Cᶜ). — Guide 08 Ex 3.3
4. **S23 Q1(h)** 21 typists, M/E/W Venn fill. — Guide 08 Ex 3.4
5. **F23 Q1(g)** Prove/disprove with set identities: if A ⊆ U then A ⊕ U = Aᶜ. — Ex 4.1
6. **S23 Q1(g)** Prove/disprove A ∩ (B ∪ C) = (A ∩ B) ∪ (B ∩ C). — Ex 4.2
7. **Rosen §2.2 Ex 10** Prove (A ∩ B)ᶜ = Aᶜ ∪ Bᶜ by set-builder AND by membership table. — Ex 4.3, 4.4
8. **S24 Q2(f)** 600 freshmen, 80 first showing, 125 second, 450 neither — how many both? — Ex 5.1
9. **F23 Q1(h)** 250 failed; Math/Physics/Chem three-set IE. — Ex 5.2
11. **Mid 1 Fall 2026 (M1F26) Q2** — full solutions in `papers/Mid1-Fall2026-solution.docx`.
   - (a)(i) A = {2, 3, 5, 7}. Find |A| and |P(A)|. *(4; 16)*
   - (a)(ii) A = factors of 12 that are ≤ 6, B = {2, 4, 6, 8, 10}. How many ordered pairs (x, y), x ∈ A, y ∈ B, have x + y an odd prime? *(A = {1,2,3,4,6}; 8 pairs)*
   - (b) Survey of 220 users: 110 use W, 90 use I, 80 use F; 50 use W & I, 40 W & F, 30 I & F; 15 use all three. (i) How many use none? (ii) How many use exactly one? *(union 175 → none 45; exactly one 35 + 25 + 25 = 85)*
   - (c) Simplify with laws: (A ∩ B) ∪ (A ∩ B′) ∪ (A′ ∩ B) ∪ (A′ ∩ B′). *(= U)*
   - (d) Multisets A = {a:2, b:1, c:3}, B = {a:1, b:2, c:2, d:1}. Find A ∪ B, A ∩ B, A + B, A − B. *({a²,b²,c³,d}; {a,b,c²}; {a³,b³,c⁵,d}; {a,c})*
12. Guide 08 practice sets Parts 1–5 (power set, Cartesian product, identities, IE).

### [New]
- S1. |P(P({a}))| = ?
- S2. A = {1, 2, 3}. |A × P(A)| = ?
- S3. Is ∅ ∈ {∅}? Is ∅ ⊆ ∅? Is {∅} ⊆ ∅? (T/F each)
- S4. 100 students: 45 tea, 40 coffee, 30 juice; 15 T&C, 12 T&J, 10 C&J, 5 all three. How many like none?
- S5. U = {1, …, 8}. Bit string of {2, 4, 6}. Then bit string of {2,4,6} ∪ {1,2,3} and ∩.
- S6. Multisets A = {a, a, b, c}, B = {a, b, b, d}. Find A ∪ B (max), A ∩ B (min), A − B, A + B (sum), and A·B (F25 key: product of multiplicities, elements missing from one set drop out).
- S7. Prove A − B = A ∩ Bᶜ by element-chasing (x ∈ … ⇔ …).

**Key:** S1 = 4 · S2 = 3·2³ = 24 · S3 T, T, F · S4 100 − (45+40+30−15−12−10+5) = **17** · S5 01010100; ∪ 11110100; ∩ 01000000 · S6 ∪ {a², b², c, d}; ∩ {a, b}; A−B {a, c}; A+B {a³, b³, c, d}; A·B {a², b²} · S7 x ∈ A−B ⇔ x∈A ∧ x∉B ⇔ x∈A ∧ x∈Bᶜ ⇔ x ∈ A∩Bᶜ ∎

---

## 2. LOGIC (Guide 05) — 15% of paper, weak spot

### Must-do past-paper / F25
1. **F25 Q1(a)** D/F/V translation: "overheats unless fan running", "fan only if voltage stable", "not overheat if voltage stable"; whole compound. *(answer: [(¬F → D) ∧ (F → V)] → (V → ¬D))*
2. **F25 Q1(b)** Contrapositive of (D ∧ F) → V, symbolic + English, then De Morgan. *(answer: ¬V → (¬D ∨ ¬F))*
3. **F25 Q1(c)** Alarm/door/police premises — rules of inference. *(answer: U → A, A → N, N → P, U ⊢ P by modus ponens ×3)*
4. **F25 Q1(d)** Negate in English: (i) Everyone in your class has an Internet connection. (ii) Everyone in your class who has an Internet connection has chatted with someone else in your class. *(answer: (i) Someone in your class does not have an Internet connection. (ii) Someone in your class has an Internet connection but has not chatted with anyone else in your class.)*
5. **F25 Q1(e)** Quantifiers (integers): (i) sum of two negatives is negative; (ii) not always true that the difference of two positives is positive. *(answer: (i) ∀x∀y((x<0 ∧ y<0) → x+y<0); (ii) ¬∀x∀y((x>0 ∧ y>0) → x−y>0))*
6. **S24 Q1(b)** "Divisibility by 21 is sufficient for divisibility by 7" → if-then, converse, contrapositive. — Guide 05 Ex 3.2
7. **F23 Q1(a)** Converse / inverse. — Ex 3.3
8. **S24 Q1(a)** Equivalent without conditionals: (p → ¬q) → (¬p → q). — Ex 5.1
9. **F23 Q1(d)** Negate (¬R ∨ ¬F) → (S ∧ L) and simplify. — Ex 5.2
10. **F23 Q1(b)** Resolution is a tautology (laws). — Ex 5.3
11. **S23 Q1(d)** Tautology/contradiction/contingency with laws. — Ex 5.4
12. **F23 Q1(c)** Validity by truth table. — Ex 6.1
13. **S24 Q1(g)** Rochelle argument, rules of inference (4 marks). — Ex 6.2
14. **S23 Q1(e)(f)** Comedian/funny quantifiers. — Ex 7.1
15. **S24 Q1(c)(d)** Truth values over reals; p(x)/q(x). — Ex 7.2, 7.3
16. **F23 Q1(e)(f)** Loves/Traveler/City translation; quantifier expressions. — Ex 7.4, 7.5

17. **Mid 1 Fall 2026 (M1F26) Q1(a)–(h)** — the student found these hardest. Full solutions in `papers/Mid1-Fall2026-solution.docx`.
   - (a) p: dragon hiding in castle, q: knight carries magic sword, r: princess opens secret door, s: treasure protected by spell, t: kingdom celebrates. (i) "The dragon is not hiding in the castle, and either the dragon is hiding in the castle or the knight does not carry a magic sword." (ii) "If the kingdom celebrates victory, then either (the princess opens the secret door and the treasure is protected by a spell) or the dragon is not hiding in the castle." *(¬p ∧ (p ∨ ¬q); t → ((r ∧ s) ∨ ¬p))*
   - (b) "The hallway is recorded unless the security camera is not working" (r, c): implication, converse, inverse, contrapositive. *(c → r; r → c; ¬c → ¬r; ¬r → ¬c)*
   - (c) Prove by laws: [(p ∨ q) ∧ (p → r) ∧ (q → r)] → r is a tautology.
   - (d) Over ℝ: ∀x∃y (x² = y); ∀x∃y (x² − y² = 1); ∃y∀x (x² = y); ∃y∀x (x² − y² = 1). *(T, F, F, F)*
   - (e) "Every prime > 2 is odd"; "All expensive books are good". *(∀x[(P(x) ∧ G(x)) → O(x)]; ∀x[(B(x) ∧ E(x)) → G(x)])*
   - (f) "Either every customer buys something, or every customer recommends someone"; "Every employee knows someone, and that person helps someone". *(∀x∃y B(x,y) ∨ ∀x∃y R(x,y); ∀x∃y∃z[K(x,y) ∧ H(y,z)])*
   - (g) Simplify ¬∃y(Q(y) ∧ ∀x ¬R(x, y)) and translate. *(∀y(Q(y) → ∃x R(x,y)): every qualified student is recommended by someone)*
   - (h) Premises s ∨ b, s → d, b → ¬d, ¬d ⊢ b ∧ ¬d. *(Modus tollens → ¬s; disjunctive syllogism → b; conjunction)*

### [New]
- L1. Converse, inverse, contrapositive of "If it snows, then school is closed." Which one is equivalent to the original?
- L2. Translate: "You can access the internet only if you are a CS major or not a freshman." (a: access, c: CS major, f: freshman)
- L3. Show [(p → q) ∧ (q → r)] → (p → r) is a tautology (truth table).
- L4. Negate ∀x ∃y (x + y = 0) and decide the truth value of both over ℤ.
- L5. Is (p → q) ≡ (q → p)? Give a row that shows the difference.

**Key:** L1 converse q→p "If school is closed then it snows"; inverse ¬p→¬q; contrapositive ¬q→¬p "If school is not closed then it does not snow" — only the contrapositive ≡ original · L2 a → (c ∨ ¬f) · L3 all 8 rows T (checked) · L4 ∃x ∀y (x + y ≠ 0); original TRUE (y = −x), negation FALSE · L5 No: p = T, q = F gives p→q F but q→p T.

---

## 3. PROOFS (Guide 06) — 8 marks in F23, S23, F25

### Must-do past-paper / F25
1. **F25 Q3(c)** Direct: odd − even is odd. *(a = 2r+1, b = 2s → a − b = 2(r−s)+1)*
2. **F25 Q3(d)** Contraposition (a, b ≥ 0): if a² − 4b² < 0 then a < 2b. *(contrapositive: a ≥ 2b ⇒ a² ≥ 4b²)*
3. **F25 Q3(e)** Contradiction: if n is divisible by 2 then n + 1 is odd.
4. **F25 Q3(f)** Counterexample: "for every prime p, p² − 1 is composite." *(p = 2 → 3 prime)*
5. **S23 Q4(c)** Direct: if 3 | (n − 2) then 3 | (n² − 1). — Guide 06 Ex 2.4
6. **S23 Q4(e)** Contraposition: a + b odd ⇒ a odd or b odd. — Ex 3.2
7. **F23 Q4(e)** n = ab ⇒ a ≤ √n or b ≤ √n. — Ex 3.3
8. **M2F24 Q1b(iv)** x² − 6x + 5 even ⇒ x odd. — Ex 3.4
9. **F23 Q4(a) = S23 Q4(d)** (asked twice!) No integers with x² = 4y + 2. — Ex 4.1
10. **F23 Q4(d)** For every prime p, 2p + 1 prime? — Ex 5.1
11. **S23 Q2(g)** n! ≤ n² for all n? — Ex 5.2
12. **S24 Q1(e)** x² − x even for all integers (cases). — Ex 6.1
13. **M2F24 Q1b(iii)** mn odd ⇒ m + n even. — Ex 6.2
14. Rosen §1.7 Ex 10: √2 irrational. — Ex 4.2

### [New]
- P1. Direct: the sum of an even and an odd integer is odd.
- P2. Contraposition: if n² is even then n is even.
- P3. Contradiction: there is no largest even integer.
- P4. Counterexample: "n² + n + 41 is prime for every n ≥ 0."
- P5. Cases: n² + n is even for every integer n.

**Key:** P1 2a + (2b+1) = 2(a+b)+1 · P2 assume n odd = 2k+1 → n² = 2(2k²+2k)+1 odd · P3 assume largest even N; N+2 is even and larger — contradiction · P4 n = 40: 1681 = 41² · P5 n even: n=2k → 2k(2k+1); n odd: n=2k+1 → (2k+1)(2k+2) = 2(2k+1)(k+1); both even.
**Layout check every time:** quote the definition (odd = 2k + 1), state the method in line 1 ("Assume for contradiction…" / "We prove the contrapositive: …"), justify each line, end with ∎.

---

## 4. FUNCTIONS (Guide 10) — full question text, short answers in italics

### Past papers / F25
1. **F25 Q2(a)** Let f: ℝ → ℤ be the floor function, f(x) = ⌊x⌋. Is f onto? Is f one-to-one? Justify. *(Onto: every integer m has ⌊m⌋ = m. Not 1-1: ⌊3.4⌋ = ⌊3.7⌋ = 3.)*
2. **F25 Q1(h)** S = {s₁, s₂, s₃, s₄} students, C = {c₁, c₂, c₃} courses, f: S → C assigns each student a course. (i) Can f be onto? (ii) Can f be one-to-one? Justify. *(i Yes, e.g. s₁,s₂→c₁, s₃→c₂, s₄→c₃. ii No: 4 > 3, pigeonhole.)*
3. **F23 Q2(b)** g: ℤ → ℤ, g(n) = n² + 1. Find g(1) and g({1}). Is g(1) = g({1})? If not, why? *(g(1) = 2, an integer; g({1}) = {2}, a set; not equal.)*
4. **S24 Q2(b)** f(x) = ⌊x²/3⌋. Find f(S) for S = {−2, −1, 0, 1, 2, 3}. *({0, 1, 3})*
5. **S24 Q3(c)** f: X = {2, 3, 4, 5, 6, 7} → Y = {0, 1, 2, 3, 4}, f(x) = 2x mod 5. Write f as ordered pairs. One-to-one? Onto? *({(2,4),(3,1),(4,3),(5,0),(6,2),(7,4)}; not 1-1 (f(2) = f(7) = 4); onto (0–4 all hit).)*
6. **S23 Q2(a)** f: ℝ → ℝ, f(x) = 2x − 3. Find the inverse if it exists, otherwise give the reason. *(Bijection; f⁻¹(x) = (x + 3)/2.)*
7. **F23 Q2(c)–(f)** A = {2, 3}, B = {a, b, c}, C = {5}; f: A → B = {(2,a), (3,b)}, g: B → C = {(a,5), (b,5), (c,5)}.
   - (c) Are f and g invertible? *(f no: not onto (c missed). g no: not 1-1 (g(a) = g(b)).)*
   - (d) Find f∘g and g∘f; if one doesn't exist, give the reason. *(g∘f = {(2,5),(3,5)}; f∘g doesn't exist: 5 ∉ domain of f.)*
   - (e) If the composition is onto, must f be onto? *(No: g∘f is onto but f misses c. The outer g must be onto.)*
   - (f) Is the composition a POSET relation? *(No: it is from A to C, not on one set; not reflexive.)*

### Guide / book practice
8. **(Rosen §2.3 Ex 12–13)** f: ℤ → ℤ. One-to-one? Onto? (a) n − 1 (b) n² + 1 (c) n³ (d) ⌈n/2⌉. *(a both; b neither; c 1-1 not onto; d onto not 1-1)*
9. **(Rosen §2.3 Ex 22)** Bijection ℝ → ℝ? (a) −3x + 4 (b) −3x² + 7 (c) (x + 1)/(x + 2) (d) x⁵ + 1. *(a yes; b no; c not even a function (x = −2); d yes)*
10. **(Rosen §2.3 Ex 1)** Why is f not a function ℝ → ℝ: (a) 1/x (b) √x (c) ±√(x² + 1)? *(undefined at 0; undefined for x < 0; two values)*
11. **(Guide 10 P2 #7)** f: {1,…,6} → {0,…,6}, f(x) = x² mod 7. Ordered pairs; 1-1? onto? *({(1,1),(2,4),(3,2),(4,2),(5,4),(6,1)}; neither)*
12. **(Guide 10 P2 #8)** f: {0,…,6} → {0,…,6}, f(x) = 3x mod 7. Bijection? *(Yes: outputs 0,3,6,2,5,1,4 all different)*
13. **(A2 Q2; Rosen §2.3 Ex 54)** Prove ⌊−x⌋ = −⌈x⌉. *(Let ⌈x⌉ = n: n−1 < x ≤ n ⇒ −n ≤ −x < −n+1 ⇒ ⌊−x⌋ = −n.)*
14. **(Rosen §2.3 Example 26)** Prove ⌊2x⌋ = ⌊x⌋ + ⌊x + ½⌋. *(x = n + ε; cases 0 ≤ ε < ½ and ½ ≤ ε < 1.)*
15. **T/F:** "A function from a 5-element set to a 4-element set can be one-to-one." *(False, pigeonhole)*
16. **(Week 07 slide)** f(x) = 2x + 3, g(x) = 3x + 2 on ℤ. Find f∘g and g∘f. *(f∘g = 6x + 7; g∘f = 6x + 11)*

### [New]
- F1. f(x) = 3x − 5 on ℝ: show bijection, find f⁻¹.
- F2. f(x) = x² + 1, ℝ → ℝ: 1-1? onto?
- F3. ⌊−2.5⌋, ⌈−2.5⌉, ⌊2.5⌋ + ⌈2.5⌉.
- F4. f(x) = x + 1, g(x) = 2x. Find f∘g and g∘f. Equal?

**Key:** F1 f(a)=f(b) ⇒ a=b; y = 3x−5 ⇒ x = (y+5)/3 → f⁻¹(x) = (x+5)/3 · F2 not 1-1 (f(1)=f(−1)), not onto (0 never reached) · F3 −3, −2, 5 · F4 f∘g = 2x+1, g∘f = 2x+2, not equal.

---

## 5. RELATIONS (Guide 11) — full question text, short answers in italics

### Past papers / F25
1. **F25 Q2(b)** In a tournament every pair of distinct players plays exactly once, no ties. R = "beats". Is R reflexive, antisymmetric, transitive? Justify each. *(Not reflexive: no one beats themselves. Antisymmetric: x beats y ⇒ y doesn't beat x. Not transitive: x beats y, y beats z, z beats x is possible.)*
2. **S24 Q2(g)** List all ordered pairs of R = {(a, b) | a divides b} on {1, 2, 3, 4, 5, 6}. Is R irreflexive? antisymmetric? asymmetric? Justify. *(14 pairs: (1,1)…(1,6),(2,2),(2,4),(2,6),(3,3),(3,6),(4,4),(5,5),(6,6). Irreflexive no; antisymmetric yes; asymmetric no.)*
3. **M2F24 Q1(a)** Same "divides" R on {1,…,6}: (i) list pairs and draw the digraph/matrix; (ii) symmetric? transitive? asymmetric? antisymmetric?; (iii) is "divides" an equivalence relation on integers?; (iv) check POSET properties. *(ii no, yes, no, yes; iii no (2|4, 4∤2); iv reflexive ✓ antisymmetric ✓ transitive ✓ → poset)*
4. **S23 Q2(b)(c)** Rock beats scissors, scissors beat paper, paper beats rock. (b) Adjacency matrix of "beats". (c) Is it a partial order? Show all properties. *(Order R,P,S: rows R[0 0 1], P[1 0 0], S[0 1 0]. Not reflexive, antisymmetric, not transitive → not a PO.)*
5. **M2S24 Q1(a)(b)** A = {a, b, c, d}, R = {(a,a), (a,c), (a,d), (b,b), (c,a), (c,c), (d,a), (d,d)}. (a) Tabular form and adjacency matrix. (b) Equivalence relation? Partial order? *(Reflexive, symmetric, NOT transitive ((c,a),(a,d) but no (c,d)) → not equivalence; not antisymmetric → not PO.)*
6. **M2S24 Q1(c)** R = {(1,3), (1,4), (2,3), (2,4), (3,1), (3,4)}. Find R⁻¹∘R (R first, then R⁻¹). *({(1,1),(1,2),(1,3),(2,1),(2,2),(2,3),(3,1),(3,2),(3,3)})*

### Guide / book practice
7. **(Rosen §9.1 Ex 3)** On {1,2,3,4}, check reflexive / symmetric / antisymmetric / transitive: (a) {(2,2),(2,3),(2,4),(3,2),(3,3),(3,4)} (b) {(1,1),(1,2),(2,1),(2,2),(3,3),(4,4)} (c) {(2,4),(4,2)}. *(a ✗✗✗✓; b ✓✓✗✓; c ✗✓✗✗)*
8. **(Rosen §9.1 Ex 4)** On people: "a is taller than b"; "born on the same day"; "have a common grandparent". Which properties? *(irreflexive, asymmetric, transitive; equivalence; reflexive, symmetric, not transitive)*
9. **(A2 Q12)** Strings, aRb ⇔ length(a) = length(b). Equivalence relation? Classes? *(Yes; classes = strings of each length)*
10. **(A2 Q9(i))** On {1,2,3}: R₁ = ">", R₂ = "≥". Find R₂∘R₁. *({(2,1),(3,1),(3,2)} = R₁)*
11. **T/F:** "If R is not symmetric, then R is antisymmetric." *(False: {(1,2),(2,1),(1,3)} is neither)*

### [New]
- R1. On {1,2,3}: R = {(1,1),(2,2),(3,3),(1,2),(2,1)}. Equivalence? Classes?
- R2. On {1,2,3,4}: R = {(1,2),(2,3)}. Reflexive? Symmetric? Antisymmetric? Transitive?
- R3. Is "≤" on ℤ a partial order? Justify all three properties.
- R4. R = {(1,2),(2,3)}, S = {(2,4),(3,1)}. Find S∘R.

**Key:** R1 yes; classes {1,2}, {3} · R2 not reflexive, not symmetric, antisymmetric, NOT transitive ((1,2),(2,3) but no (1,3)) · R3 yes: a ≤ a; a ≤ b ∧ b ≤ a ⇒ a = b; a ≤ b ∧ b ≤ c ⇒ a ≤ c · R4 S∘R = {(1,4),(2,1)} (R first, then S).

---

## 6. GRAPHS (Guide 12) — revision

### Must-do past-paper / F25
1. **F25 Q2(d)** Connected planar, 30 edges, 20 regions → vertices? *(v = 12)*
2. **F25 Q2(e)** Incidence matrix (figure lost) — practise Guide 12 Ex 4.1.
3. **F25 Q2(f)** Dijkstra table (figure lost; edge list reconstructed in `F25-final-paper-and-answers.md`).
4. **F25 Q2(c)** Tree or not (cycle / not connected).
5. **F23 Q3(a)** Handshaking: 26 vertices, 58 edges, degrees… — Guide 12 Ex 2.2
6. **S24 Q4(b)** Adjacency list/matrix, in/out degree. — Ex 2.3
7. **S24 Q4(c)(d)** K₃,₄ bipartite, chromatic number, planar? — Ex 3.1, 8.1
8. **F23 Q3(f), S23 Q3(b)(c), S24 Q4(e), M2F24 Q2(a)(iv)** Euler / Hamilton. — Ex 5.1–5.4
9. **M2F24 Q2(a)(i), S23 Q3(h), S24 Q4(f)** Isomorphism. — Ex 6.1–6.3
10. **F23 Q3(d), M2F24 Q2(b)(ii)** Dijkstra tables. — Ex 7.3, 7.5
11. **S24 Q4(g)** Travelling salesman. — Ex 7.6

### [New]
- G1. 15 vertices each of degree 4: how many edges?
- G2. Can a graph have degrees 3, 3, 3, 2? Why?
- G3. Edges of K₇? Is K₇ Eulerian?
- G4. Is K₃,₃ planar? Use e ≤ 2v − 4.

**Key:** G1 2e = 60 → 30 · G2 No: sum 11 is odd (handshaking) · G3 21; every degree 6 even → Euler circuit yes · G4 e = 9 > 2·6 − 4 = 8 → not planar.
