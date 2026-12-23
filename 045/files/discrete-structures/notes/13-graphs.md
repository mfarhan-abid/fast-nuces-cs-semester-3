# 12 — Graphs

**Weight in finals:** ≈ 14% (34 of 238 marks), the third-heaviest topic. Every final has a full graph question: F23 Q3 (16 marks built on one figure), S23 Q3 (a)–(c), (g), (h), S24 Q4 (16 marks). M2F24 Q2 adds isomorphism, planarity, bipartite, Euler and Dijkstra. Minimum spanning trees (Prim) are in guide 13 (Trees).
**Sources:** Week 10 Graph Theory slides; Rosen 7e §10.1–10.7 (the past-paper figures for S23 and S24 are Rosen figures); Assignment 2 Q16–Q35 (Final Solutions); Study Guide — Graphs and Trees; Rosen excerpt pp. 710–739 (connectivity); past papers. **I read every past-paper figure from the scanned PDFs at high resolution.** Every degree, path, mapping and distance below was checked in Python by brute force: all permutations for isomorphism and Hamilton circuits, a Dijkstra run, and every tour for the TSP.

**Notation (slides):** G = (V, E); deg(v); deg⁻(v) is the in-degree and deg⁺(v) the out-degree; N(v) is the neighbourhood; Kₙ, Cₙ, Wₙ, Qₙ, K_{m,n}.

**Path words (slides vs Rosen):**
- A "path" may repeat vertices.
- A "simple path" does not repeat an edge. Some books call it a trail.
- A "circuit" is a closed path.
- Euler means every **edge** once. Hamilton means every **vertex** once.

---

## Roadmap

| Part | Concept | Past-paper questions |
|---|---|---|
| 1 | Graph types, terminology, graph models | S24 Q4(a), S23 Q3(a) |
| 2 | Degree, handshaking theorem, in/out-degree | F23 Q3(a), S24 Q4(b) |
| 3 | Special graphs, bipartite graphs, union | S24 Q4(c)(d), S23 Q3(g), F23 Q3(b), M2F24 Q2(a)(iii) |
| 4 | Representing graphs (adjacency list, adjacency matrix, incidence matrix) | S24 Q4(b) |
| 5 | Paths, connectivity, Euler and Hamilton | F23 Q3(f), S23 Q3(b)(c), S24 Q4(e), M2F24 Q2(a)(iv) |
| 6 | Isomorphism | S23 Q3(h), S24 Q4(f), M2F24 Q2(a)(i) |
| 7 | Weighted graphs: Dijkstra, travelling salesman | F23 Q3(c)(d)(e), S24 Q4(g), M2F24 Q2(b)(ii) |
| 8 | Planar graphs and Euler's formula | S24 Q4(c), M2F24 Q2(a)(ii) |
| 9 | Traps, full-mark layout, mixed test, cheat sheet | all |

**What the instructor likes [Certain, from the papers]:**
- **One figure, many parts.** F23 Q3 runs union → LCG weights → Dijkstra → ISBN check → Euler/Hamilton → Prim → bipartite. Lose part (b) and you lose the chain, so **draw the union carefully first**.
- Euler/Hamilton on every paper.
- An isomorphism pair on every paper.
- A Dijkstra table in the slides' **"N′ | D(v), p(v)" format**.
- K_{m,n} for planar and bipartite questions.

---

# PART 1 — What a graph is

## 1.1 The idea
A graph is **dots and lines**. The dots (vertices) are things such as cities, people or computers. The lines (edges) are connections such as roads, friendships or cables. Only *who is connected to whom* matters. Edge lengths and crossings in the drawing mean nothing.

## 1.2 Definitions (Week 10 slides; Rosen §10.1)
- **Graph G = (V, E):** a non-empty set V of vertices and a set E of edges. Each edge has one or two endpoints.
- **Simple graph:** no loops and no multiple edges. **Multigraph:** multiple edges allowed, no loops. **Pseudograph:** loops and multiple edges allowed.
- **Directed graph (digraph):** each edge is an ordered pair (u, v), from u to v. A **simple directed graph** has no loops and no multiple edges. A **directed multigraph** may have multiple directed edges (and, in Rosen, loops).

## 1.3 Worked examples

**Example 1.1 (past paper, S24 Q4(a), 2 marks = Rosen §10.1 Table 1)** "Complete the table with Yes or No."

| Type | Edges | Multiple edges allowed? | Loops allowed? |
|---|---|---|---|
| Simple graph | Undirected | **No** | **No** |
| Multigraph | Undirected | **Yes** | **No** |
| Pseudograph | Undirected | **Yes** | **Yes** |
| Simple directed graph | Directed | **No** | **No** |
| Directed multigraph | Directed | **Yes** | **Yes** |

**Example 1.2 (past paper, S23 Q3(a), 2 marks)** "Represent this scenario using a connected graph." The data:
- Shahrah-e-Faisal–Attock Pump 8.5 km
- Shahrah-e-Faisal–Brooks Chowrangi 4.8 km
- Brooks–Attock 2.1 km
- Attock–Lucknow Society 1.3 km
- Brooks–Lucknow 3.3 km

Vertices: S (Shahrah-e-Faisal), A (Attock Pump), B (Brooks Chowrangi), L (Lucknow Society). The graph is weighted, undirected and simple, with 5 edges:
```
          8.5
     S ─────────── A
      \          / │
   4.8 \    2.1 /  │ 1.3
        \      /   │
         B ────────L
             3.3
```
**Pattern to remember:** a place is a vertex, a road is an edge, and a distance is a weight. State the model in one line.

## 1.4 Practice — Part 1
1. **Definition.** Define a simple graph, a multigraph and a pseudograph.
2. **Justify (T/F).** "A graph is non-planar if its drawing has crossing edges." Give a reason.
3. (Rosen §10.1 Ex 3–9 style) A graph has edges a–b twice, b–c, and a loop at c. Is it simple, a multigraph or a pseudograph?
4. (A2 Q19) Employees Ping (Hardware, Networking, Wireless), Quiggley (Software, Networking), Ruiz (Networking, Wireless) and Sitea (Hardware, Software). Which graph model fits?

### Solutions — Part 1
1. Simple graph: no loops and no multiple edges. Multigraph: multiple edges allowed, no loops. Pseudograph: both are allowed.
2. **False.** Only the connections matter. A drawing with crossings may be redrawable without crossings (K₄ is an example).
3. It has a loop, so it is a **pseudograph**.
4. A **bipartite graph** with V₁ = employees and V₂ = areas. There is an edge when the employee is qualified, which gives 9 edges.

---

# PART 2 — Degree and the handshaking theorem

## 2.1 The idea
The degree of a vertex is the number of edge-ends touching it. Each edge has two ends. So adding up all the degrees counts every edge twice.

## 2.2 Definitions and theorems (Week 10 slides; Rosen §10.2)
- **deg(v)** is the number of edges incident with v. **A loop adds 2.** N(v) is the set of neighbours of v.
- An isolated vertex has degree 0. A pendant vertex has degree 1.
- **Handshaking theorem:** Σ deg(v) = 2|E|.
- **Corollary:** every graph has an **even number of odd-degree vertices**.
- **Digraphs:**
  - deg⁻(v) = edges coming in. deg⁺(v) = edges going out.
  - A loop adds 1 to each.
  - **Σ deg⁻ = Σ deg⁺ = |E|.**

## 2.3 Why (slides)
Each edge contributes 1 to each of its two endpoints, so it adds 2 to the total. A loop adds 2 to its one vertex. The sum of the odd degrees equals 2|E| minus the sum of the even degrees, which is even. An even total of odd numbers needs an even count of them.

## 2.4 Worked examples

**Example 2.1 (slides)** A graph has 10 vertices of degree 6. Then 2m = 60, so **m = 30 edges**. Can 5 vertices each have degree 3? The sum would be 15, which is odd. **Impossible.**

**Example 2.2 (past paper, F23 Q3(a), 2 marks)** "A graph has 26 vertices and 58 edges. There are five vertices of degree 4, six vertices of degree 5, and seven vertices of degree 6. If the remaining vertices all have the same degree, what is this degree?"
- Σ deg = 2 · 58 = 116 (handshaking theorem).
- Known part: 5·4 + 6·5 + 7·6 = 20 + 30 + 42 = 92.
- Remaining vertices: 26 − (5 + 6 + 7) = 8.
- So 8x = 116 − 92 = 24, which gives **x = 3**.

**Example 2.3 (past paper, S24 Q4(b), 3 marks; figure G1 = Rosen §10.2 Ex 7)** "Write the adjacency list, adjacency matrix, in-degree and out-degree of each vertex of figure G1. Is G1 connected?"

Edges read from the figure (tail → head):
- loops at a and at d
- a→b, a→c, c→a, a→d
- c→b
- b→d, d→b
- d→c

That is 10 edges.

| Vertex | Adjacency list (out-neighbours) | deg⁻ | deg⁺ |
|---|---|---|---|
| a | a, b, c, d | 2 | 4 |
| b | d | 3 | 1 |
| c | a, b | 2 | 2 |
| d | b, c, d | 3 | 3 |

```
        a b c d
    a [ 1 1 1 1 ]
    b [ 0 0 0 1 ]
    c [ 1 1 0 0 ]
    d [ 0 1 1 1 ]
```
Check: Σ deg⁻ = 10 = Σ deg⁺ = |E| ✓.

**Connected:** yes, and in fact **strongly connected**, because the directed cycle a → b → d → c → a passes through every vertex.

**Example 2.4 (A2 Q24)**
- 15 people, each with exactly 3 friends? 15 × 3 = 45 is odd, so **no**.
- 10 people, everyone shakes hands once with everyone else: C(10, 2) = **45** handshakes (the edges of K₁₀).

## 2.5 Practice — Part 2
1. **Definition.** State the handshaking theorem and its corollary.
2. **Justify (T/F).** "There is a simple graph with degrees 3, 3, 3, 3, 2." Give a reason.
3. (A2 Q23) Is there a graph with degrees (a) 1, 1, 2, 3 (b) 1, 1, 3, 3 as a multigraph (c) 1, 1, 3, 3 as a simple graph?
4. (A2 Q24(e)) A 4-regular graph has 10 edges. How many vertices?
5. [New] A graph has 15 edges, 3 vertices of degree 4 and all other vertices of degree 3. How many vertices?
6. (Rosen §10.2) How many edges do K₆, C₆, W₆ and Q₃ have?

### Solutions — Part 2
1. Σ deg(v) = 2|E|. So the number of odd-degree vertices is even.
2. **True.** The sum is 14 (even, so 7 edges), and one such graph exists: take K₅ on {1, 2, 3, 4, 5} and delete the edges 5–1, 5–2 and 3–4. Then vertex 5 has degree 2 and 1, 2, 3, 4 have degree 3. (Brute force finds 30 such labelled graphs.) *Exam tip: an even degree sum does not prove a graph exists, so either draw one or give a reason it can't exist.*
3. (a) Sum 7 is odd, so **impossible**. (b) **Yes**: a–c, c–d twice, d–b. (c) **No**: each degree-3 vertex must join all three others, so the degree-1 vertices would get degree ≥ 2.
4. 4n = 2 · 10, so **n = 5** (this is K₅).
5. 2 · 15 = 30 = 3 · 4 + 3(n − 3), so 3(n − 3) = 18 and **n = 9**.
6. K₆: 15; C₆: 6; W₆: 12; Q₃: 12.

---

# PART 3 — Special graphs, bipartite graphs, union

## 3.1 Definitions (Week 10 slides; Rosen §10.2)

| Graph | Description | Vertices | Edges |
|---|---|---|---|
| Kₙ (complete) | every pair joined | n | n(n − 1)/2 |
| Cₙ (cycle, n ≥ 3) | v₁–v₂–⋯–vₙ–v₁ | n | n |
| Wₙ (wheel) | Cₙ plus a hub joined to all | n + 1 | 2n |
| Qₙ (n-cube) | bit strings, joined if they differ in one bit | 2ⁿ | n·2ⁿ⁻¹ |
| K_{m,n} (complete bipartite) | every vertex of V₁ (size m) joined to every vertex of V₂ (size n) | m + n | mn |

- **Bipartite:** V splits into V₁ and V₂ so that every edge goes between V₁ and V₂.
  - Equivalent: the graph can be **2-coloured**.
  - Equivalent: it has **no odd cycle** (A2 Q20 uses this).
- **Union** G₁ ∪ G₂ = (V₁ ∪ V₂, E₁ ∪ E₂). An edge in both graphs is counted **once**.

## 3.2 Recipe for testing bipartite
1. Colour any vertex red. Colour its neighbours blue, their neighbours red, and so on (BFS).
2. If two neighbours ever get the same colour, the graph is **not bipartite**. Point to the odd cycle, for example a triangle.
3. Otherwise, list V₁ = red and V₂ = blue.

## 3.3 Worked examples

**Example 3.1 (past paper, S24 Q4(c)(d), 4 marks)** "Draw K₃,₄ … is it bipartite? Chromatic number?"
```
   V₁:   x₁     x₂     x₃
         │╲╳╳╳╳╳╱│   (every xᵢ joined to every yⱼ: 12 edges)
   V₂:  y₁   y₂   y₃   y₄
```
- **Bipartite: yes.** By definition, V₁ = {x₁, x₂, x₃} and V₂ = {y₁, …, y₄}, and every edge goes between the two sets.
- **Chromatic number = 2.** Colour V₁ red and V₂ blue. One colour is not enough because there are edges.
- Planarity is in Part 8: **not planar**.

**Example 3.2 (past paper, S23 Q3(g), 2 marks)** "Draw a bipartite graph from X = {1, 3, 7, 15, 31} to Y = {1, 3, 6, 10, 15} with edges where gcd(x, y) ≠ 1."
(The paper calls this the "relatively prime relation", but the condition it gives is gcd ≠ 1. Follow the stated condition.)

Edges:
- 3–3, 3–6, 3–15
- 15–3, 15–6, 15–10, 15–15

That is **7 edges**. In X, the vertices 1, 7 and 31 are isolated. In Y, the vertex 1 is isolated.
```
X:  1    3          7    15           31
         │╲╲        ╱│╲╲╲
Y:  1    3  6  10  15     (3→3,6,15 ; 15→3,6,10,15)
```

**Example 3.3 (past paper, F23 Q3(b), 2 marks)** "Find the union G = G₁ ∪ G₂ of the simple graphs in Figure 01."

Reading the figure:
- G₁ has E1 a–b (6), E2 b–c (5), E7 b–f, E6 f–d, E9 f–g, E5 f–e (1).
- G₂ has E8 a–f, E10 a–g, E7 b–f, E2 b–c (5), E3 c–d (5), E4 d–e (6).

E2 and E7 appear in both graphs and are written once. The union has V = {a, b, c, d, e, f, g} and **10 edges**: E1 ab, E2 bc, E3 cd, E4 de, E5 ef, E6 fd, E7 bf, E8 af, E9 fg, E10 ag.
```
        E1        E2
    a ────── b ────── c
    │╲       │        │ E3
 E10│ ╲E8    │E7      │
    │  ╲     │   E6   │
    g ─── f ────────── d
      E9    ╲ E5     ╱ E4
              e ────╱
```

**Example 3.4 (past paper, M2F24 Q2(a)(iii), 2 marks)** "Is graph G2 bipartite?" G2 contains a triangle: the top vertex and the two bottom vertices are mutually joined. A triangle is an odd cycle, so **G2 is not bipartite**.

## 3.4 Practice — Part 3
1. **Definition.** Define a bipartite graph and K_{m,n}.
2. **Justify (T/F).** "Every cycle Cₙ is bipartite." Give a reason.
3. (Slides) Show C₆ is bipartite and C₃ is not.
4. (A2 Q21) Bipartite? (a) the 6-cycle a–f–d–b–c–e–a (b) a single 7-cycle (c) a star with centre d and 8 leaves.
5. (A2 Q16(a)) A₁ = {0,2,4,6,8}, A₂ = {0,1,2,3,4}, A₃ = {1,3,5,7,9}, A₄ = {5,6,7,8,9}, A₅ = {0,1,8,9}. Draw the intersection graph, with an edge when the sets meet. How many edges?
6. [New] For which n is Kₙ bipartite?

### Solutions — Part 3
1. V = V₁ ∪ V₂ (disjoint), and every edge joins V₁ to V₂. K_{m,n} has |V₁| = m, |V₂| = n and all mn edges between them.
2. **False.** Only even cycles are bipartite. C₃ and C₅ have odd length.
3. C₆: V₁ = {v₁, v₃, v₅} and V₂ = {v₂, v₄, v₆}. C₃: two of its three vertices land in the same part, and they are adjacent.
4. (a) **Yes**: {a, d, c} and {f, b, e}, an even cycle. (b) **No**: odd cycle. (c) **Yes**: {d} and the 8 leaves (K₁,₈).
5. All pairs except A₁–A₃ and A₂–A₄ meet, which gives **8 edges**.
6. n = 1 and n = 2 only. K₃ already contains a triangle.

---

# PART 4 — Representing graphs

## 4.1 Definitions (Week 10 slides; Rosen §10.3)
- **Adjacency list:** each vertex followed by its neighbours (out-neighbours in a digraph).
- **Adjacency matrix A:** a_ij = 1 if vᵢ and vⱼ are adjacent, otherwise 0.
  - It is **symmetric** for an undirected graph.
  - A loop is a 1 on the diagonal.
  - For multiple edges, the entry is the **number** of edges.
  - The diagonal is all 0 for a simple graph.
- **Incidence matrix M (n × m):** m_ij = 1 if edge eⱼ touches vertex vᵢ.
  - Every column has two 1s, one for each endpoint.
  - A loop column has a single 1.

## 4.2 Worked example
**Example 4.1 (A2 Q35(i))** Each incidence-matrix column gives one edge:
- e1 = v1–v2
- e2 = e3 = v2–v5 (parallel edges)
- e4 = v2–v3, e5 = v3–v4, e6 = v1–v4, e7 = v3–v5

## 4.3 Practice — Part 4
1. **Justify (T/F).** "The adjacency matrix of a directed graph is symmetric." Give a reason.
2. [New] Write the adjacency matrix (order a, b, c, d) of the undirected graph with edges ab, ac, bc, cd and a loop at d.
3. What does the row sum of an undirected adjacency matrix give, when there are no loops?

### Solutions — Part 4
1. **False.** a→b does not imply b→a. (S24 G1 has b→d and d→b, but a→b without b→a.)
2. Rows: a [0 1 1 0], b [1 0 1 0], c [1 1 0 1], d [0 0 1 1].
3. The degree of that vertex.

---

# PART 5 — Paths, connectivity, Euler and Hamilton

## 5.1 The idea
- **Euler** is the "postman" problem: walk **every street (edge) once**.
- **Hamilton** is the "tourist" problem: visit **every city (vertex) once**.
- Euler has an easy test (count the odd degrees). Hamilton has no easy test, so you search for one, or argue that none can exist.

## 5.2 Definitions and theorems (Week 10 slides; Rosen §10.4–10.5)
- **Connected:** there is a path between every pair of vertices.
- **Euler circuit:** a simple circuit that uses every edge once. **Euler path:** a simple path that uses every edge once.
- **Theorem (Euler; slides).** Let G be a connected multigraph with at least 2 vertices.
  - It has an **Euler circuit iff every vertex has even degree**.
  - It has an **Euler path (not a circuit) iff exactly two vertices have odd degree**. The path starts at one of them and ends at the other.
- **Hamilton path / circuit:** passes through **every vertex exactly once** (the circuit returns to the start).
- **Dirac:** if G is simple, n ≥ 3, and every deg(v) ≥ n/2, then G has a Hamilton circuit.
- **Ore:** if G is simple, n ≥ 3, and deg(u) + deg(v) ≥ n for every non-adjacent pair, then G has a Hamilton circuit.
- Dirac and Ore are **sufficient only**. If they fail, a Hamilton circuit may still exist.

## 5.3 Why Euler's test works (slides' argument)
Every time a circuit passes through a vertex, it uses one edge to come in and one to go out. Edges at a vertex are used up in pairs, so every degree is even. An open path breaks the pairing only at its start and its end, so those two vertices have odd degree.

## 5.4 Recipes
**Euler**
1. Check that the graph is connected.
2. List every degree.
3. Count the odd-degree vertices: 0 means an Euler circuit, 2 means an Euler path (odd vertex to odd vertex), more than 2 means neither.
4. Construct the walk. Cross off each edge as you use it, and don't use a bridge you could avoid (Fleury's idea). Check that the edge count matches.

**Hamilton (no circuit)** — give one of these arguments:
- **Degree-1 vertex.** A circuit needs 2 edges at every vertex.
- **Degree-2 vertices force edges.** Both edges at a degree-2 vertex must be used. If the forced edges close a small cycle early, or give some vertex 3 forced edges, there is no circuit (A2 Q31(ii), Q32(ii)).
- **Cut vertex.** If removing one vertex disconnects the graph, there is no Hamilton circuit.

## 5.5 Worked examples

**Example 5.1 (past paper, F23 Q3(f), 2 marks)** "Does G = G₁ ∪ G₂ have an Euler circuit and a Hamiltonian path?"
- Degrees: a 3, b 3, c 2, d 3, e 2, f 5, g 2.
- **Euler circuit: no.** There are four odd-degree vertices (a, b, d, f). For the same reason there is no Euler path either.
- **Hamilton path: yes.** For example a – b – c – d – e – f – g, using edges ab, bc, cd, de, ef, fg. Since g–a is also an edge, a – b – c – d – e – f – g – a is even a **Hamilton circuit**.

**Example 5.2 (past paper, S23 Q3(b)(c), 4 marks)** The rider graph from Example 1.2.
- Degrees: S 2, A 3, B 3, L 2.
- **Euler:** exactly two odd vertices (A and B), so there is **an Euler path but no Euler circuit**. Path: A – S – B – A – L – B. It uses AS, SB, BA, AL, LB, all 5 edges once.
- **Hamilton circuit: yes.** S – A – L – B – S (edges SA, AL, LB, BS). A Hamilton path is S – A – L – B.

**Example 5.3 (past paper, S24 Q4(e), 2 marks; figure G2)** Edges read from the figure:
- top row a–g, g–f, f–e
- bottom row b–c, c–d
- verticals a–b, g–c, f–d
- diagonals g–b, f–c, e–d

Degrees: a 2, b 3, c 4, d 3, e 2, f 4, g 4.
- **Euler circuit: no.** b and d have odd degree. (There is an Euler path from b to d.)
- **Hamilton circuit: yes.** a – g – f – e – d – c – b – a uses ag, gf, fe, ed, dc, cb and ba, and visits all 7 vertices once.

**Example 5.4 (past paper, M2F24 Q2(a)(iv), 2 marks)** "State the theorem for Euler circuits and paths. Does each graph in Figure 2 have an Euler circuit or Euler path?"
- **Theorem:** as in 5.2.
- **(a)** Edges read from the scan: a–b, a–d, a–e, b–c, b–f, c–d, c–e, c–f. Degrees: a 3, b 3, c 4, d 2, e 2, f 2.
  - Two odd vertices, so **an Euler path from a to b and no circuit**.
  - Path: a – d – c – e – a – b – c – f – b (8 edges).
- **(b)** Edges: a–b, b–c, a–d, b–d, b–e, c–e. Degrees: a 2, b 4, c 2, d 2, e 2.
  - All even, so **an Euler circuit**: a – b – c – e – b – d – a.
- *Scan note:* the Fall'24 copy is a phone photo. I read the edges at 400 dpi and they match Rosen's standard figures, but check them against your own copy. [Likely]

**Example 5.5 (A2 Q30, dominoes)** Each domino (i, j) with 1 ≤ i < j ≤ 5 is an edge of K₅. Every vertex of K₅ has degree 4, which is even, so an Euler circuit exists and the dominoes can form a closed ring: 1-2-3-4-5-1-3-5-2-4-1.

## 5.6 Practice — Part 5
1. **Definition.** Define an Euler circuit and a Hamilton circuit. State the Euler circuit/path theorem.
2. **Justify (T/F).** "If a connected graph has an Euler circuit, it has a Hamilton circuit." Give a reason.
3. **Justify (T/F).** "Dirac's condition fails, so G has no Hamilton circuit." Give a reason.
4. (Slides, Königsberg) The four land masses have degrees 3, 3, 3, 5. Is the walk possible?
5. (A2 Q29) Rooms with doorways A–G, G–H, F–H, H–I, F–E, H–E, I–E, E–K, K–J, J–D, D–C, C–B. Is there a trail from A to B through every doorway once?
6. (A2 Q33(ii) idea) A connected graph has 4 vertices of odd degree. Euler circuit? Euler path?
7. [New] For which n does Kₙ have an Euler circuit? For which n ≥ 3 does it have a Hamilton circuit?
8. [New] Does the star K₁,₄ have a Hamilton path?

### Solutions — Part 5
1. An Euler circuit uses every edge once. A Hamilton circuit passes through every vertex once. Theorem: a connected multigraph has an Euler circuit iff all degrees are even, and an Euler path iff exactly two degrees are odd.
2. **False.** Two triangles sharing one vertex (a bow-tie) have all degrees even, so there is an Euler circuit. But the shared vertex would have to be visited twice, so there is no Hamilton circuit.
3. **False.** Dirac's theorem is only sufficient. C₅ has every degree 2 < 5/2 but is itself a Hamilton circuit.
4. All four degrees are odd, so there is **no Euler path or circuit**.
5. Degrees: A 1, B 1, and E 4, H 4, all others 2. There are exactly two odd vertices, A and B, so **yes**. One trail: A-G-H-F-E-H-I-E-K-J-D-C-B.
6. Neither.
7. Euler circuit: deg = n − 1 must be even, so **n odd**. Hamilton circuit: **every n ≥ 3**.
8. **No.** A path through all 5 vertices would visit the centre twice, since each leaf can only be an endpoint and there are 4 leaves.

---

# PART 6 — Isomorphism

## 6.1 The idea
Two graphs are isomorphic if they are **the same network drawn differently**. You can rename the vertices of one and get exactly the edges of the other.

## 6.2 Definition and invariants (Week 10 slides; Rosen §10.3)
"G₁ and G₂ are isomorphic if there is a **one-to-one and onto function f: V₁ → V₂** such that **a and b are adjacent in G₁ iff f(a) and f(b) are adjacent in G₂**."

**Invariants** (properties that must match; slides' list):
- the number of vertices and of edges
- the degree sequence
- having a vertex of degree k
- simple circuits of length k (for example, triangles)
- being connected
- having an Euler circuit or a Hamilton circuit
- bipartiteness

## 6.3 Recipe
1. Compare |V|, |E| and the degree sequences. If they differ, the graphs are **not isomorphic**; name the invariant.
2. If they match, look for finer invariants: triangles, the degrees of neighbours, connectedness.
3. If everything matches, build f.
   - Map unique degrees first.
   - Then map neighbours to neighbours.
4. **Verify every edge** under f, edge by edge. This line earns the marks.

## 6.4 Worked examples

**Example 6.1 (past paper, M2F24 Q2(a)(i), 2 marks)** G1 has V = {a, b, c, d, e} and E = {ab, ac, ae, bd, be, cd}. G2 is a quadrilateral, top-left – top-right – bottom-right – bottom-left, plus an apex vertex joined to both bottom corners.

Name G2's vertices by position: T (apex), UL, UR, LL, LR. The scan's letters are partly handwritten, so write your paper's letters in place of these. Then:
- G1 degrees: a 3, b 3, c 2, d 2, e 2. G2 degrees: LL 3, LR 3, T 2, UL 2, UR 2. Both have 6 edges.
- In both graphs the two degree-3 vertices are adjacent and lie on a triangle with a degree-2 vertex: a-b-e in G1, LL-LR-T in G2.

f: a ↦ LL, b ↦ LR, e ↦ T, c ↦ UL, d ↦ UR.

Edge check:
- ab → LL–LR ✓
- ac → LL–UL ✓
- ae → LL–T ✓
- bd → LR–UR ✓
- be → LR–T ✓
- cd → UL–UR ✓

All six edges map to edges, so the graphs are **isomorphic**. (Brute-force check: this mapping works.)

**Example 6.2 (past paper, S23 Q3(h), 2 marks; G = cube, H = two concentric squares with spokes)**
Edges read from the figure:
- **G:** u1u2, u1u6, u1u8, u2u3, u2u7, u6u7, u6u5, u7u4, u8u3, u8u5, u3u4, u5u4.
- **H:** outer square v1v2v3v4, inner square v6v7v8v5, spokes v1v6, v2v7, v3v8, v4v5.

Both graphs have 8 vertices, 12 edges and every degree equal to 3. Both are the cube Q₃.

f: u1↦v1, u2↦v2, u3↦v3, u8↦v4, u5↦v5, u6↦v6, u7↦v7, u4↦v8.

Edge check:
- u1u2→v1v2 ✓, u1u6→v1v6 ✓, u1u8→v1v4 ✓
- u2u3→v2v3 ✓, u2u7→v2v7 ✓
- u6u7→v6v7 ✓, u6u5→v6v5 ✓, u7u4→v7v8 ✓
- u8u3→v4v3 ✓, u8u5→v4v5 ✓
- u3u4→v3v8 ✓, u5u4→v5v8 ✓

All 12 edges map to edges, so the graphs are **isomorphic**.

**Example 6.3 (past paper, S24 Q4(f), 2 marks; G3, G4)**
- **G3:** hexagon a-b-c-d-e-f-a with chords a–c and f–d.
- **G4:** hexagon u-v-w-x-y-z-u with crossing chords u–x and z–w.

Both have 6 vertices, 8 edges and degrees (3,3,3,3,2,2). But **G3 has triangles** (a-b-c and d-e-f) and **G4 has none** (brute-force check). "Has a simple circuit of length 3" is an invariant, so the graphs are **not isomorphic**.

**Example 6.4 (slides)** Two graphs with 5 vertices and 7 edges. G′ has a vertex of degree 5 and G does not, so they are **not isomorphic**.

## 6.5 Practice — Part 6
1. **Definition.** Define a graph isomorphism. List four invariants.
2. **Justify (T/F).** "Two graphs with the same degree sequence are isomorphic." Give a reason.
3. (A2 Q26(c)) G has degrees v6 = 4, v2 = v3 = 3 and the rest 2. G′ has degrees u1 = 4, u3 = u4 = 3 and the rest 2. Which vertices must v6, v2 and v3 map to?
4. [New] Are C₆ and two disjoint triangles isomorphic?
5. [New] Are K₃,₃ and the prism (two triangles joined by 3 edges) isomorphic?

### Solutions — Part 6
1. A bijection f: V₁ → V₂ such that a ~ b ⇔ f(a) ~ f(b). Invariants: |V|, |E|, the degree sequence, connectedness (also cycles of length k, Euler/Hamilton circuits, bipartiteness).
2. **False.** S24 G3 and G4 have the same degree sequence, but only G3 has triangles.
3. v6 ↦ u1, and {v2, v3} ↦ {u3, u4}, keeping their adjacency: the solution uses v2↦u4, v3↦u3.
4. **No.** Both are 2-regular with 6 vertices and 6 edges, but C₆ is connected and the triangles are not.
5. **No.** Both are 3-regular with 6 vertices and 9 edges, but the prism has triangles and K₃,₃ is bipartite (no odd cycles).

---

# PART 7 — Weighted graphs: Dijkstra and the travelling salesman

## 7.1 The idea
A weight is a cost on an edge: km, rupees or minutes. Dijkstra finds the **cheapest route from one start vertex to every other vertex**. It works by always settling the closest unsettled vertex next, the way water spreads out from a source.

## 7.2 Dijkstra's algorithm (Week 10 slides; Rosen §10.6)
1. D(start) = 0, every other D = ∞. N′ = {start}.
2. Update the neighbours of the newest vertex in N′: D(v) = min(D(v), D(u) + w(u, v)). Record the predecessor, as in "6,w".
3. Add the unsettled vertex with the **smallest D** to N′.
4. Repeat until every vertex is in N′. Read each path by **tracing predecessors** backwards.

The table layout follows the slides exactly. Each row is one step: the N′ column, then D(x), p(x) for every unsettled vertex.

**Why it works:** weights are non-negative. When the smallest-labelled vertex u is settled, any other route to u would have to leave N′ through a vertex whose label is already ≥ D(u). So no route to u can be cheaper than D(u).

## 7.3 Worked examples

**Example 7.1 (slides' first example: u, v, w, x, y, z)** The slides' table ends with these values (verified):
- D(w) = 3 via u, D(x) = 5 via u, D(v) = 6 via w, D(y) = 10 via v, D(z) = 12 via y.
- Shortest u→z path: **u – w – v – y – z, length 12**.

**Example 7.2 (past paper, F23 Q3(c), 2 marks)** "Pseudo-random number generator: seed E5 = 1, multiplier 2, increment 1, modulus 10. Find the weights of E6, …, E10."
The generator is xₙ₊₁ = (2xₙ + 1) mod 10.
- E6 = (2·1 + 1) mod 10 = **3**
- E7 = (2·3 + 1) mod 10 = **7**
- E8 = (2·7 + 1) mod 10 = 15 mod 10 = **5**
- E9 = (2·5 + 1) mod 10 = 11 mod 10 = **1**
- E10 = (2·1 + 1) mod 10 = **3**

Full weighted G: ab 6, bc 5, cd 5, de 6, ef 1, fd 3, bf 7, af 5, fg 1, ag 3.

**Example 7.3 (past paper, F23 Q3(d), 2 marks)** "Shortest path from a to all other nodes, using the table."

| Step | N′ | D(b) | D(c) | D(d) | D(e) | D(f) | D(g) |
|---|---|---|---|---|---|---|---|
| 0 | a | 6,a | ∞ | ∞ | ∞ | 5,a | **3,a** |
| 1 | a g | 6,a | ∞ | ∞ | ∞ | **4,g** | |
| 2 | a g f | 6,a | ∞ | 7,f | **5,f** | | |
| 3 | a g f e | **6,a** | ∞ | 7,f | | | |
| 4 | a g f e b | | 11,b | **7,f** | | | |
| 5 | a g f e b d | | **11,b** | | | | |
| 6 | a g f e b d c | | | | | | |

Reading the table:
- At step 1, f improves from 5 to 3 + 1 = 4.
- At step 2, d becomes 4 + 3 = 7.
- At step 4, c = 6 + 5 = 11 via b. The route through d would give 7 + 5 = 12, which is larger, so b is the predecessor.

Final distances and paths:
- b = 6 (a–b)
- c = 11 (a–b–c)
- d = 7 (a–g–f–d)
- e = 5 (a–g–f–e)
- f = 4 (a–g–f)
- g = 3 (a–g)

**Example 7.4 (past paper, F23 Q3(e), 2 marks)** "The edge weights in order E1…E10 form an ISBN-10. Is it valid?"
- The digits are 6 5 5 6 1 3 7 5 1 3.
- Σ i·xᵢ = 1·6 + 2·5 + 3·5 + 4·6 + 5·1 + 6·3 + 7·7 + 8·5 + 9·1 + 10·3 = 206.
- 206 mod 11 = 8 ≠ 0, so the code is **not valid**. (The ISBN-10 rule Σ i·xᵢ ≡ 0 (mod 11) is from guide 04.)

**Example 7.5 (past paper, M2F24 Q2(b)(ii), 2 marks; Figure 3)**
Edges read from the figure:
- A–C 4, A–F 8, A–E 6
- F–C 5, C–B 3, C–D 1, D–B 2
- E–D 6, G–E 13

Dijkstra from A:

| Step | N′ | D(B) | D(C) | D(D) | D(E) | D(F) | D(G) |
|---|---|---|---|---|---|---|---|
| 0 | A | ∞ | **4,A** | ∞ | 6,A | 8,A | ∞ |
| 1 | AC | 7,C | | **5,C** | 6,A | 8,A | ∞ |
| 2 | ACD | 7,C | | | **6,A** | 8,A | ∞ |
| 3 | ACDE | **7,C** | | | | 8,A | 19,E |
| 4 | ACDEB | | | | | **8,A** | 19,E |
| 5 | ACDEBF | | | | | | **19,E** |

Notes on the table:
- At step 2, D(B) = min(7, 5 + 2) = 7. This is a tie, and either predecessor (C or D) is fine.
- D(F) stays 8, since 4 + 5 = 9 > 8.

Final: B 7, C 4, D 5, E 6, F 8, G 19 (G via A–E–G).

**Example 7.6 (past paper, S24 Q4(g), 3 marks; figure G5 = Rosen §10.6 airfare exercise)** "Find a route with the least total airfare that visits each city."
Fares read from the figure:
- SF–LA 69, SF–Den 179, SF–Det 329, SF–NY 359
- LA–Den 209, LA–Det 349, LA–NY 379
- Den–Det 229, Den–NY 279, Det–NY 189

This is a travelling-salesman search. With 5 cities there are 4!/2 = **12 distinct circuits**. The cheapest:
- **SF – Denver – Detroit – New York – LA – SF = 179 + 229 + 189 + 379 + 69 = $1045** (checked over all tours).
- If the route need not return (a Hamilton path): **LA – SF – Denver – Detroit – NY = 69 + 179 + 229 + 189 = $666**.

Write both lines, because the question does not say whether you must return.

**Example 7.7 (A2 Q28(c))** Four cities: AB 10, AC 15, AD 20, BD 25, CD 30, BC 35. There are 3 tours:
- ABCDA = 95
- **ABDCA = 80** (the cheapest)
- ACBDA = 95

## 7.4 Practice — Part 7
1. **Definition.** What does Dijkstra's algorithm compute? Why must the weights be non-negative?
2. **Justify (T/F).** "Dijkstra's shortest a–z path and Prim's minimum spanning tree always use the same edges." Give a reason.
3. (A2 Q27(b)) Weights: a–b 4, a–c 3, b–c 2, b–d 5, c–d 3, c–e 6, d–e 1, d–f 5, e–g 5, f–g 2, f–z 7, g–z 4. Shortest a→z?
4. (A2 Q27(c)) Weights: a–b 12, a–c 10, a–f 12, b–c 8, b–d 12, c–d 11, c–e 3, c–f 9, d–e 11, d–z 10, e–f 7, e–z 6, f–z 9. Shortest a→z?
5. (S23 Q3 data) Use Dijkstra to find the shortest Shahrah-e-Faisal → Lucknow route. Then compare it with the route through a petrol pump.
6. (A2 Q28(a)) AB 30, BC 30, CD 25, AD 40, AC 50, BD 35. Find the shortest tour from A.

### Solutions — Part 7
1. It computes the shortest distance (and path) from one source to every vertex. A negative edge could make an already-settled vertex cheaper later, which breaks the "settle the smallest" rule.
2. **False.** Rider graph: Dijkstra S→L gives S–B–L = 8.1 km, but Prim's tree uses B–A and A–L instead of B–L.
3. **16**, by a–c–d–e–g–z (3 + 3 + 1 + 5 + 4). Settling order: a 0, c 3, b 4, d 6, e 7, f 11, g 12, z 16.
4. **19**, by a–c–e–z (10 + 3 + 6).
5. Settling order: S 0, B 4.8, A 6.9 (via B), L 8.1 (via B). The shortest route is **S–B–L = 8.1 km**. But Brooks Chowrangi is not a pump, and the rider must refuel. Through Attock Pump, the best route is **S–B–A–L = 4.8 + 2.1 + 1.3 = 8.2 km**, which is also the path inside Prim's tree. Mention the fuel condition.
6. ABCDA = 125, ABDCA = 140, ACBDA = 155. The shortest is **A–B–C–D–A = 125 km**.

---

# PART 8 — Planar graphs and Euler's formula

## 8.1 The idea
A planar graph can be **redrawn with no crossings**. The utilities puzzle (3 houses, 3 utilities = K₃,₃) is the classic example of one that cannot.

## 8.2 Results (Week 10 slides; Rosen §10.7)
- **Euler's formula:** for a connected planar graph, **r = e − v + 2** (r = regions, including the outer region).
- **Corollary 1:** for a connected planar simple graph with v ≥ 3, **e ≤ 3v − 6**.
- **Corollary 2:** such a graph has a vertex of degree ≤ 5.
- **Corollary 3:** if v ≥ 3 and there are **no triangles**, **e ≤ 2v − 4**.
- K₅ (e = 10 > 3·5 − 6 = 9) and K₃,₃ (e = 9 > 2·6 − 4 = 8) are **non-planar**.
- **Warning:** the corollaries only **disprove** planarity. Passing the inequality proves nothing.

## 8.3 Why the corollaries hold
Each region is bounded by at least 3 edges (at least 4 if there are no triangles), and each edge borders at most 2 regions. So 3r ≤ 2e. Put r = e − v + 2 into 3r ≤ 2e to get e ≤ 3v − 6. With 4r ≤ 2e you get e ≤ 2v − 4.

## 8.4 Worked examples

**Example 8.1 (past paper, S24 Q4(c), 2 marks)** "Draw K₃,₄ and determine whether it is planar using Euler's theorem."
- v = 7, e = 3 · 4 = 12. K₃,₄ is bipartite, so it has **no triangles** (no odd cycles).
- If it were planar, Corollary 3 would require e ≤ 2v − 4 = 10. But e = 12 > 10, so **K₃,₄ is not planar**.
- (Alternative: K₃,₄ contains K₃,₃, which is non-planar.)
- **Do not use** e ≤ 3v − 6 = 15 here. It passes, and that proves nothing.

**Example 8.2 (past paper, M2F24 Q2(a)(ii), 2 marks)** "Is G2 planar? If yes, redraw it. Using Euler's formula, find the number of regions."
- **Planar: yes.** Move the apex vertex T **below** the bottom edge LL–LR. Then T–LL and T–LR no longer cross the top edge UL–UR.
- Euler's formula: v = 5, e = 6, so **r = 6 − 5 + 2 = 3**. In the redrawn picture the regions are the quadrilateral, the triangle T-LL-LR, and the outer region.
```
     UL ─────── UR
      │          │
     LL ─────── LR
        ╲      ╱
           T
```

**Example 8.3 (slides)** A planar drawing with 4 vertices and 6 edges (K₄) has r = 6 − 4 + 2 = **4** regions.

## 8.5 Practice — Part 8
1. **Definition.** Define a planar graph. State Euler's formula.
2. **Justify (T/F).** "A graph with e ≤ 3v − 6 is planar." Give a reason.
3. (Slides) Show that K₅ is non-planar.
4. (Rosen §10.7) A connected planar simple graph has 20 vertices, each of degree 3. How many regions?
5. [New] Is Q₃ planar? (v = 8, e = 12.) If yes, how many regions?

### Solutions — Part 8
1. A planar graph can be drawn in the plane with no edge crossings. r = e − v + 2.
2. **False.** The inequality is only a necessary condition. K₃,₃ has e = 9 ≤ 3·6 − 6 = 12 but is not planar.
3. v = 5, e = 10. If K₅ were planar, e ≤ 3v − 6 = 9. But 10 > 9, so it is not planar.
4. e = (20 · 3)/2 = 30, so r = 30 − 20 + 2 = **12**.
5. **Yes.** Draw one square inside the other with spokes: that is S23's graph H, which has no crossings. r = 12 − 8 + 2 = **6**.

---

# PART 9 — Traps, full-mark layout, mixed test, cheat sheet

## 9.1 Traps
1. **A loop adds 2 to the degree** (1 to in and 1 to out in a digraph).
2. **Union:** a shared edge is counted once (F23 E2 and E7).
3. **Euler vs Hamilton:** edges vs vertices. Euler has a test; Hamilton needs a construction or an argument.
4. **The Euler test needs a connected graph.** Two separate even cycles have all even degrees but no Euler circuit.
5. **Euler path endpoints** must be the two odd vertices.
6. **Isomorphism:** a matching degree sequence is not enough. Always **verify every edge** of the mapping.
7. **Planarity inequalities only disprove.** For K_{m,n} use e ≤ 2v − 4, because there are no triangles.
8. **Dijkstra:** settle the smallest *unsettled* label, carry the predecessor, and don't stop early when asked for "all nodes".
9. **Prim ≠ Dijkstra.** An MST minimises total edge weight, not the distance from a. (S23 Q3(d) asks for a "route using Prim", so say what Prim actually gives.)
10. **Scanned figures:** write the edge list you read before solving. Then a misread costs one mark, not the whole chain.

## 9.2 How a full-mark Euler/Hamilton answer looks
```
Degrees: a3 b3 c2 d3 e2 f5 g2.                        ← evidence
Odd-degree vertices: a, b, d, f (4) ⇒ no Euler circuit/path (Euler's theorem).
Hamilton circuit: a–b–c–d–e–f–g–a (all 7 vertices once; edges ab, bc, cd, de, ef, fg, ga ∈ E). ← construction with edge check
```

## 9.3 Mixed test (30 minutes, 7 parts)
1. A simple graph has 12 edges and all vertices have degree 4. How many vertices?
2. Draw W₄. Write its degree sequence. Does it have an Euler circuit? A Hamilton circuit?
3. Is the graph with edges ab, bc, cd, da, ac bipartite? Planar? How many regions?
4. Graph: a–b 2, a–c 5, b–c 1, b–d 4, c–d 1, d–e 3, c–e 6. Run Dijkstra from a and give every distance with its path.
5. G: path a–b–c–d plus edge b–d. H: path p–q–r–s plus edge p–r. Are G and H isomorphic? If yes, give f.
6. Prove that in any graph the number of odd-degree vertices is even.
7. Is K₂,₃ planar? Does it have a Hamilton circuit?

### Solutions — mixed test
1. 4n = 24, so **n = 6**.
2. W₄: the hub has degree 4 and the four rim vertices have degree 3. Sequence (4, 3, 3, 3, 3). **No Euler circuit** (four odd vertices). **Hamilton circuit: yes**, e.g. hub – r1 – r2 – r3 – r4 – hub.
3. The triangle a-b-c makes it **not bipartite**. It is **planar** as drawn, a square with one diagonal. r = 5 − 4 + 2 = **3**.
4. Results:
   - b 2 (a–b)
   - c 3 (a–b–c)
   - d 4 (a–b–c–d; the direct route a–b–d costs 2 + 4 = 6, which is larger)
   - e 7 (a–b–c–d–e)
5. G degrees: a 1, b 3, c 2, d 2. H degrees: p 2, q 1, r 3, s 1. G has one degree-1 vertex and H has two, so they are **not isomorphic**.
6. Σ deg = 2|E| is even (handshaking). Σ deg = Σ_even deg + Σ_odd deg, and Σ_even deg is even, so Σ_odd deg is even. A sum of odd numbers is even only when there is an even number of terms. ∎
7. K₂,₃ has v = 5, e = 6 ≤ 2·5 − 4 = 6, so the test passes. It **is planar**: put the 2-side vertices above and below the 3-side row. **No Hamilton circuit:** a circuit in a bipartite graph alternates sides, so both sides need the same size, and 2 ≠ 3.

## 9.4 Cheat sheet
```
TYPES: simple (no loop, no multi) | multigraph (multi) | pseudograph (loops+multi) | digraph
Σ deg = 2|E| ; #odd-degree vertices even ; loop = +2 ; digraph Σdeg⁻ = Σdeg⁺ = |E|
Kₙ: n(n−1)/2 edges | Cₙ: n | Wₙ: 2n | Qₙ: n·2ⁿ⁻¹ | K_{m,n}: mn
BIPARTITE ⇔ 2-colourable ⇔ no odd cycle. χ(K_{m,n}) = 2.
REPRESENT: adjacency list | adjacency matrix (symmetric if undirected) | incidence (n × m)
EULER (connected): circuit ⇔ all even ; path ⇔ exactly 2 odd (start/end there)
HAMILTON: construct + check edges; "no" via degree-1, forced degree-2 edges, cut vertex
  Dirac: deg ≥ n/2 ⇒ HC ; Ore: deg u + deg v ≥ n (non-adjacent) ⇒ HC  (sufficient only)
ISOMORPHISM: compare |V|, |E|, degree seq, triangles, connected → build f → CHECK EVERY EDGE
DIJKSTRA: table N′ | D(x),p(x) ; settle smallest ; trace predecessors
TSP: list (n−1)!/2 tours, pick min
PLANAR: r = e − v + 2 ; e ≤ 3v − 6 ; no triangles: e ≤ 2v − 4 (only DISPROVE). K₅, K₃,₃ non-planar
REPEATS: F23: deg = 3 | LCG 3,7,5,1,3 | Dijkstra b6 c11 d7 e5 f4 g3 | ISBN 206 mod 11 = 8 invalid
         | 4 odd ⇒ no Euler | HC a-b-c-d-e-f-g-a
         S23: Euler path A…B, HC S-A-L-B-S, cube ≅ H | S24: G1 deg⁻ 2,3,2,3 deg⁺ 4,1,2,3
         | K₃,₄ non-planar (12 > 10) | G2 no Euler, HC a-g-f-e-d-c-b-a | G3 ≇ G4 (triangles) | TSP $1045
         M2F24: G1 ≅ G2 | G2 planar r = 3, not bipartite | Fig 2(a) Euler path a→b, (b) Euler circuit | Dijkstra B7 C4 D5 E6 F8 G19
```
