# Erdős Problems 867 / 839 — exact f(N) for N = 116..123 (finite partial result)

**Author:** David Balsa <davidbp87@gmail.com> (consent: yes).
**Disclosure:** produced with Muse (Meta) Spark 1.3 at David Balsa's
direction; David authorised the work and did not personally check the
mathematics. Not peer reviewed.

## Problem and prior table

Call $A\subseteq\{1,\dots,N\}$ *valid* if no sum of two or more consecutive
members of $A$ (in increasing order) belongs to $A$, and let $f(N)$ be the
largest $|A|$.  Erdős #867 asked whether $|A|\le N/2+O(1)$ (answer: no;
Freud 1993, Coppersmith–Phillips 1996, and December 2026 lower-density
improvements to about $0.5506$; no prize on #867).  The same $f(N)$ is the
finite function behind #839.  Prior exact values: OEIS A403276 to $N=70$;
EPAD submission 41ahab (David Balsa, VERIFIED 25 Dec 2026) $N=71..97$;
EPAD submission 05dzb4 (Aleznox, VERIFIED 28 Dec 2026) $N=98..115$ with
$f(115)=65$.  This package extends the table by eight values.  It does not
answer either density question.

## Result (finite, exact)

```
N      116 117 118 119 120 121 122 123
f(N)    66  67  67  68  68  69  69  70
```

Witnesses for every $N$ are in `results.json` (for non-increment $N$ the
previous witness is reused).  Since $f$ increases by at most 1 per step,
each $N$ is one decision: does a valid set of size $f(N-1)+1$ exist in
$[1,N]$?  Increment steps ($116,117,119,121,123$) have explicit witnesses
checked directly from the definition; non-increment steps
($118,120,122$) are proved infeasible by exhaustive search.

## Method

* `solver.c` — primary exhaustive DFS (OpenMP, task-split at depth 22).
  Ascending include/exclude search; state is the selected prefix plus a
  forbidden mask of all sums of $\ge2$ consecutive selected elements
  (such a value can never be selected later); prune when
  selected + unforbidden remaining $< K$.  Decision log in `chain.log`
  (nodes: $3.0$–$10.7\times10^9$ per decision; also reproduced the known
  decisions $f(115)<66$ infeasible, and $N=60,97,99$ spot decisions).
* `verify2.c` — second, independently structured implementation:
  single-threaded, chooses the next selected element directly instead of
  include/exclude branching.  It re-decides the three infeasible cases
  $118/68$, $120/69$, $122/70$ (`v2-*.log`).
* `verify.py` — solver-free: every witness valid by the literal
  definition, sizes correct, chain consistent from $f(115)=65$, negative
  control (tampered witness) rejected.

Caveat: optimality of the non-increment steps rests on the two exhaustive
searches agreeing; there is no independently checkable infeasibility
certificate (no proof log), as with the prior table extensions.

## Reproduce

```
gcc -O3 -march=native -fopenmp -o solver solver.c
nice -n 10 ./solver 118 68 22     # exit 1: no 68-set in [1,118]
nice -n 10 ./solver 123 70 22     # exit 0: witness printed
gcc -O3 -march=native -o verify2 verify2.c
nice -n 10 ./verify2 118 68       # second implementation, exit 1
python3 verify.py
```

Each decision takes roughly 0.5–4 minutes on 4 cores (`solver.c`).
`./run.sh` runs the definition checks and one small decision ($N=60$,
$K=37$, infeasible) as a clean-copy smoke test.

## Novelty

See `NOVELTY.md`.  The values $N\le115$ are prior work (credited above);
only $116..123$ are claimed here, subject to the search gaps declared
there.  An earlier pilot table $f(N)$, $N\le60$, computed in this session
was **not** published: the pre-publication novelty refresh found it was
already covered by OEIS A403276 and the #839 submissions.
