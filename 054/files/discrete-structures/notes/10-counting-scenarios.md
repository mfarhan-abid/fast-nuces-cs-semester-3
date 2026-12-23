# Counting — "which method?" scenario bank (revision)
Built 2026-12-17 from the side-chat practice sets (Guide 09 Parts 1–3). Every answer checked in Python (brute force where possible).
Use: cover the "Method" and "Answer" columns, read the scenario, name the method, then solve.

## Key ideas (read first)
**Counting rules:** steps → × ; separate cases → + ; overlapping "or" → A + B − both ; "at least one" → all − none (subtract the number of BANNED symbols, not always 1).
**Slot method:** draw slots, write choices left, multiply. Fill the most restricted slot first; if 0 can't lead, split cases.
**Swap test:** swap two picks — different result → P(n,r) = n!/(n−r)! ; same → C(n,r) = n!/(r!(n−r)!).
**Restrictions:** together → glue (× inside order) ; not together → all − together, or gaps (arrange others, P(gaps, k)) ; circle → fix one person, (n−1)! ; neighbours-only/necklace → ÷2 more.
**Repetition box:** order+repeat → nʳ ; no order+repeat (kinds/types/identical) → C(n+r−1, r) ; identical letters → n!/(n₁!n₂!…) ; different items into fixed-size groups → C·C·C… ; "positive" solutions → give 1 to each first.
**Pigeonhole:** name objects + boxes (k) + target (r). At least how many → ⌈N/k⌉. Minimum to guarantee r of ANY kind → k(r−1)+1 (worst case r−1 per box, +1). Specific kind → take all other kinds first, then r. "Show at least…" → assume ≤ answer−1 per box, total < N, contradiction. Sometimes boxes must be counted first (C(8,5) plans, 3·4 shirt types, 0..100 = 101 marks, pairs adding to a target).

## Must-do questions before the exam
- Counting: F25 Q5(b)(d)(f) ; M2S24 Q1(e) ; A3 Q20–22 ; even 4-digit distinct (2296) ; ≥1 repeat PIN (4960).
- P&C: S23 Q4(f) ; F23 Q5(e)(f) ; CAB+BED (24) ; no two women adjacent (gaps) ; A3 Q34, Q36 ; 5-card exactly 2 aces ; "7·C(15,4)" T/F trap.
- Repetition: S24 Q2(d) ; x₁+…+x₄ = 17 ; positive x₁+x₂+x₃ = 10 ; MISSISSIPPI ; 3 jobs to 5 employees (nʳ, not stars & bars).
- Pigeonhole: F25 Q5(a)(c) ; F23 Q5(h) ; S23 Q2(h) ; S24 Q2(e) ; M2S24 Q1(d) ; socks 10R/8B/6G all four parts ; sum-to-11 pairs.

## 0. The 3 questions to ask every time
1. **Steps or cases?** One after another → multiply (product rule). Either/or separate cases → add (sum rule). Overlapping "or" → add − both.
2. **Swap test:** swap two chosen things. Different result → order matters (P / slots). Same → C.
3. **Restriction?** "at least one" → all − none. Together → glue. Not together → all − together, or gaps. Fixed spot / restricted person → place it first. Circle → fix one person.

## 1. Simple counting (product / sum / subtraction / complement)
| # | Scenario | Method | Answer |
|---|---|---|---|
| 1 | Plates: 3 letters+3 digits OR 4 letters+2 digits (Rosen §6.1 Ex 30 = A3 Q20(a)) | sum of two products | 26³10³ + 26⁴10² = 63,273,600 |
| 2 | 8 slots / 2 parallel / 4 serial ports; 3 cards, printer, mouse, modem (M2S24 Q1(e)) | product of P's | 336·2·12 = 8064 |
| 3 | 5-letter strings with at least one *a* (A3 Q17) | complement | 26⁵ − 25⁵ = 2,115,751 |
| 4 | "4·26³ strings contain x" T/F | False, overcount → complement | 26⁴ − 25⁴ = 66,351 |
| 5 | Password 6–8 chars, letters+digits, ≥1 digit (F25 Q5(f)) | complement per length, then sum | Σ(36ⁿ − 26ⁿ) = 2,684,483,063,360 |
| 6 | Bit strings length 8 start 11 OR end 000 (A3 Q22(a)) | subtraction rule | 64 + 32 − 8 = 88 |
| 7 | Bit strings length 10 start 1 OR end 11 [New] | subtraction rule | 512 + 256 − 128 = 640 |
| 8 | 1–1000 divisible by 7 or 11 (A3 Q20(b)) | incl–excl with lcm | 142 + 90 − 12 = 220 |
| 9 | Bit strings of length 1..6 (Rosen §6.1 Ex 12) | sum over lengths | 126 |
| 10 | Hex keys of length 6, 8 or 10 (A3 Q16) | sum over lengths | 1,103,823,372,288 |
| 11 | PIN with at least one repeated digit [New] | all − all-different (P) | 10⁴ − 5040 = 4960 |
| 12 | 3-digit numbers with at least one 7 [New] | complement, first digit ≠ 0 | 900 − 648 = 252 |
| 13 | Odd 3-digit numbers, all digits different [New] | most restricted slot first | 5·8·8 = 320 |
| 14 | Even 4-digit numbers, all digits different [New] | cases on units = 0 or not | 504 + 1792 = 2296 |
| 15 | 5-letter strings, no two neighbours equal [New] | slots 26·25·25·25·25 | 10,156,250 |
| 16 | 7-letter palindromes [New] | only first ⌈n/2⌉ free | 26⁴ = 456,976 |
| 17 | Functions {1..n}→{0,1,2}; one-to-one 4-set→6-set (A3 Q18) | nʳ ; P | 3ⁿ ; 360 |
| 18 | Officers P/T/S from P,Q,R,S; Q not treasurer; P or R president (A3 Q21) | cases on president | 8 |
| 19 | 100 T/F questions (T,F,blank); 20 MCQ (4+blank) (F25 Q5(b)) | product | 3¹⁰⁰ ; 5²⁰ |
| 20 | Amy & Bunny shirts 5, pants 4, shoes 2, different items (F25 Q5(d)) | product of P's | 20·12·2 = 480 |
| 21 | Loops `i=5..50, j=10..20` ; `j=1..i` i=1..4 ; `j=i..10` i=1..10 | independent → ×; dependent → + | 506 ; 10 ; 55 |
| 22 | 3 different prizes to 10 students, repeats allowed / not [New] | nʳ / P | 1000 / 720 |

## 2. Permutations (order matters)
| # | Scenario | Method | Answer |
|---|---|---|---|
| 1 | 6 names on a ballot (S23 Q4(f)) | P(6,6) | 720 |
| 2 | Pres, VP, Sec from 10 [New]; 4 officers from 18 (A3 Q27(a)) | P(n,r) | 720 ; 73,440 |
| 3 | ABCDEFGH containing BA and FGH (F23 Q5(e)) | glue 2 blocks → 5 units | 5! = 120 |
| 4 | ABCDEFGH containing CAB and BED (Rosen §6.3 Ex 22(e)) | shared B → merge CABED | 4! = 24 |
| 5 | 6 books, 2 together (A3 Q35(b)) | glue × inside | 5!·2! = 240 |
| 6 | COMPUTER, vowels together [New] | glue × inside | 6!·3! = 4320 |
| 7 | COMPUTER starts C ends R [New] | fix ends | 6! = 720 |
| 8 | 7 people, A and B not together [New] | all − together | 5040 − 1440 = 3600 |
| 9 | 8 men 5 women, no two women adjacent (Rosen §6.3 Ex 23) | gaps | 8!·P(9,5) = 609,638,400 |
| 10 | 6 boys 4 girls, no two girls adjacent [New] | gaps | 6!·P(7,4) = 604,800 |
| 11 | Pitcher bats in last 3 of 9 (A3 Q31) | restricted first | 3·8! = 120,960 |
| 12 | 100 tickets, 4 different prizes; 47 wins grand; 47 wins one (Rosen §6.3 Ex 25) | P ; fix ; choose which prize | 94,109,400 ; 941,094 ; 3,764,376 |
| 13 | Round table 4 / 6 people (Rosen §6.1 Ex 20) | fix one → (n−1)! | 6 ; 120 |
| 14 | Round table 6, A&B together / not / opposite [New] | glue+circle ; complement ; fix A | 48 ; 72 ; 24 |
| 15 | Round table, only neighbours matter (Rosen §6.1 Ex 45) | ÷2 more | 60 |
| 16 | 4 men 4 women alternate at round table [New] | men circle, women in fixed gaps | 3!·4! = 144 |
| 17 | Choose 5 of 8 and seat round table [New] | C × (r−1)! | 1344 |

## 3. Combinations (order doesn't matter)
| # | Scenario | Method | Answer |
|---|---|---|---|
| 1 | Choose 10 of 13 / assign 10 positions / ≥1 of 3 women (F23 Q5(f) = S23 Q4(g)) | C ; P ; complement | 286 ; 1,037,836,800 ; 285 |
| 2 | 10 men 15 women, committee 6: equal / more women (A3 Q36) | C·C ; cases | 54,600 ; 96,460 |
| 3 | Bit strings len 10: exactly 4 ones / ≤4 / ≥4 / equal (Rosen §6.3 Ex 11) | choose positions | 210 ; 386 ; 848 ; 252 |
| 4 | Club 25: committee 4 / 4 officers (Rosen §6.3 Ex 27) | C vs P | 12,650 ; 303,600 |
| 5 | XI with 1K 4Bo 2AR 4Ba; captain+VC (A3 Q34) | product of C's ; P | 450 ; 110 |
| 6 | 7W 9M, ≥1 woman and ≥1 man (Rosen §6.3 Ex 30(b)) | all − noW − noM | 4221 |
| 7 | "7·C(15,4)" for ≥1 woman — T/F (Rosen §6.3 Ex 30(a)) | False, overcount | 4242 |
| 8 | 6 CS 4 EE, committee 5 with ≥2 EE (Guide 09 P3 #8) | complement | 186 |
| 9 | Length 10, starts 1, exactly three 1s (Guide 09 P3 #9) | fix, then C(9,2) | 36 |
| 10 | Team 4 of 12 [New] | C | 495 |
| 11 | 5-card hand, exactly 2 aces [New] | C(4,2)·C(48,3) | 103,776 |
| 12 | Committee 4 of 8, A&B refuse together [New] | all − both | 70 − 15 = 55 |
| 13 | 10 points: lines / triangles [New] | C(10,2) ; C(10,3) | 45 ; 120 |

## 3b. Repetition / identical items (Guide 09 Part 4)
| # | Scenario | Method | Answer |
|---|---|---|---|
| 1 | 12 different books to 4 children, 3 each (S24 Q2(d)) | C·C·C·C = 12!/(3!)⁴ | 369,600 |
| 2 | Non-negative solutions x₁+x₂+x₃+x₄ = 17 (Rosen §6.5 Ex 14) | stars & bars C(n+r−1, r) | C(20,3) = 1140 |
| 3 | Dozen donuts from 21 varieties (Rosen §6.5 Ex 8) | stars & bars | C(32,12) = 225,792,840 |
| 4 | SUCCESS / KARACHI / MISSISSIPPI / BANANA | n!/(repeats!) | 420 / 2520 / 34,650 / 60 |
| 5 | 3 scoops from 5 flavours, repeats — "C(5,3)" T/F | False → C(7,3) | 35 |
| 6 | 3 different jobs to 5 employees, repeats allowed (Rosen §6.5 Ex 5) | nʳ (order matters) | 5³ = 125 |
| 7 | 12 different objects into 6 boxes, 2 each (Rosen §6.5 Ex 23) | 12!/(2!)⁶ | 7,484,400 |
| 8 | POSITIVE solutions x₁+x₂+x₃ = 10 [New] | give each 1 first, then stars & bars on 7 | C(9,2) = 36 |
| 9 | BANANA starting with B [New] | fix B, arrange ANANA | 5!/(3!2!) = 10 |
| 10 | 6 fruits from 3 kinds [New] vs 3 students from 6 | stars & bars vs C | C(8,2) = 28 vs 20 |
| 11 | 10 identical chocolates to 4 kids [New] vs 4 of 10 different chocolates | stars & bars vs C | C(13,3) = 286 vs 210 |
| 12 | 5 bills from 7 denominations (Rosen §6.5 Example 3) | stars & bars | C(11,5) = 462 |
| 13 | Non-negative x₁+x₂+x₃ = 11 (Rosen §6.5 Example 4) | stars & bars | C(13,2) = 78 |
| 14 | 5 identical balls into 3 boxes [New] vs 3 different books to 5 students (repeats) | stars & bars vs nʳ | 21 vs 125 |

## 3d. Binomial (Guide 09 Part 5)
Formula: (x+y)ⁿ = Σ C(n,j) x^(n−j) y^j, n+1 terms; j = power of 2nd term; k-th term → j = k−1; keep the sign.
| # | Scenario | Answer |
|---|---|---|
| 1 | x⁷y² in (x+3y)⁹ (S23 Q4(h)) | C(9,2)·3² = 324 |
| 2 | x³y² in (3x−7y)⁵ (S24 Q2(a)) | 10·27·49 = 13,230 |
| 3 | x⁷y¹⁰ in (3x+2y)¹⁷ (F25 Q5(e)) | C(17,10)·3⁷·2¹⁰ = 43,553,562,624 |
| 4 | x⁹ in (2−x)¹⁹ (Rosen §6.4 Ex 7) | −C(19,9)·2¹⁰ = −94,595,072 |
| 5 | 45th term (a/2+b/2)¹⁰⁰ (M2S24 Q1(f)) ; 51st term (F23 Q5(g)) | C(100,44)a⁵⁶b⁴⁴/2¹⁰⁰ ; C(100,50)a⁵⁰b⁵⁰/2¹⁰⁰ |
| 6 | Expand (3x−y²)⁴ (F25 Q3(h)) | 81x⁴ − 108x³y² + 54x²y⁴ − 12xy⁶ + y⁸ |
| 7 | 4th term (2a+b)⁶ [New] ; 5th term of (x+y)¹⁰ has y⁴ not y⁵ | 160a³b³ |

### Plate ranking
| # | Scenario | Method | Answer |
|---|---|---|---|
| 8 | Plates BHY 026 → CDX 100 inclusive (F25 Q5(g)) | serial = (base-26 letters, A=0)×1000 + digits; last − first + 1 | 571,075 |

## 3c. Pigeonhole (Guide 09 Part 6)
| # | Scenario | Method | Answer |
|---|---|---|---|
| 1 | 365 days, temps −10..40 (F25 Q5(a)) | boxes 51; ⌈N/k⌉ | two share; ≥ 8 days |
| 2 | Guarantee 3 same first letter (S23 Q2(h)) | k(r−1)+1 | 53 |
| 3 | Guarantee 6 same grade of 5 (Rosen §6.2 Ex 6) | k(r−1)+1 | 26 |
| 4 | Socks 12 brown 12 black: 2 same / 2 black (Rosen §6.2 Ex 3) | formula / worst case | 3 / 14 |
| 5 | 451 students, 10 rooms (M2S24 Q1(d)) | ⌈N/k⌉ | 46 |
| 6 | Plan of 5 of 8 courses, 10 same plan (F25 Q5(c)) | boxes = C(8,5) = 56; k(r−1)+1 | 505 |
| 7 | Cards: 3 same suit / 3 hearts (Rosen §6.2 Ex 7) | formula / worst case | 9 / 42 |
| 8 | 6 workers Rs 1500, player Rs 320 (F23 Q5(h)) | contradiction: 6·320 > 1500 | proof |
| 9 | f: 4 students → 3 courses one-to-one? (F25 Q1(h)(ii)) | 4 > 3 | No |
| 10 | 38 periods, 677 classes → rooms (A3 Q24(c) style) | 38r ≥ 677 | 18 |
| 11 | 25M phones, NXX-NXX-XXXX area codes (S24 Q2(e)) | ⌈25M / 8M⌉ | 4 |
| 12 | Pick from 1..6 to force sum 7 / from 1..20 to force sum 21 | boxes = pairs | 4 / 11 |
| 13 | Set 2 [New]: 2 same month / 4 same weekday / 4 same month | k(r−1)+1 | 13 / 22 / 37 |
| 14 | 100 people → same month ; 30 students 4 sections ; 50 balls 7 boxes [New] | ⌈N/k⌉ | 9 ; 8 ; 8 |
| 15 | Marks 0..100, 3 same [New] | 101 boxes | 203 |
| 16 | Shirts 3 sizes × 4 colours, 3 identical [New] | 12 boxes | 25 |
| 17 | 2 of 6 electives, 5 same pair [New] | C(6,2) = 15 boxes | 61 |
| 18 | Bit strings length 4, two identical ; integers, same remainder mod 7 [New] | 16 / 7 boxes | 17 ; 8 |
| 19 | Socks 10R 8B 6G: 2 same / 3 same / 2 red / one of each [New] | formula / formula / worst / worst | 4 / 7 / 16 / 19 |
| 20 | 5R 5B balls, 3 same ; 2 aces from deck [New] | formula ; worst case | 5 ; 50 |
| 21 | From 1..10 force sum 11 [New] | 5 pair-boxes | 6 |
| 22 | Any 8 integers: two differ by a multiple of 7 [New] | 7 remainder boxes | proof |

## 4. Trap list
- "Pick one, then the rest" for at least one → overcounts. Use all − none.
- Banned symbols: subtract how many are banned (36 − 10), not always 1.
- 0 can't lead a number → case on where 0 goes.
- Strings sharing a letter → merge before gluing.
- Circle: −1 only for the FIRST group seated; later groups go into fixed gaps.
- "Choose" vs "assign positions" → C vs P.
- Exactly k special → the rest from the NON-special ones.
- Repeats allowed + order doesn't matter → C(n+r−1, r), NOT C(n, r).
- "Positive" (≥1) solutions → hand out 1 to each variable first, then stars and bars.
- Pigeonhole "specific kind" (2 black, 3 hearts) → take all others first, NOT k(r−1)+1.
- Count boxes with +1 for ranges (−10..40 = 51).
- Pigeonhole "one of each colour" → worst case = take the two BIGGEST colours first, then +1.
