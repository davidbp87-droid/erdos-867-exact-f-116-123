# Novelty check — exact f(N), N = 116..123 (29 December 2026)

Checked before computing and again before publishing.  A negative search
is **not** proof of priority.

- OEIS A403276 (6 Dec 2026) lists f(n) to n = 70 (per EPAD reviews; the
  sequence was located via the #839 reviews, not by term search — an
  initial term search under #867 missed it, which is why an unpublished
  pilot table to N = 60 was discarded).
- EPAD 41ahab (VERIFIED 25 Dec 2026): exact f(N), N = 71..97, f(97) = 56.
- EPAD 05dzb4 (VERIFIED 28 Dec 2026): exact f(N), N = 98..115:
  57,57,57,58,58,59,59,60,61,61,62,62,63,63,64,64,65,65.  Its review
  states no published values past 97 were found in OEIS or DataCite
  descriptions as of 28 Dec (limited search).
- EPAD #867 entries (Dec 2026, sw6jhv/gub4hu/q33ekd/972zu7) give
  asymptotic lower coefficients (≈0.5506), not exact small-N values.
- Zenodo/DataCite web searches (29 Dec 2026) for exact f(N) values past
  115 returned nothing.  Gap: web search, not an exhaustive DataCite API
  audit; OEIS b-file/Links for A403276 were not directly inspected.
- teorth/erdosproblems: #867 disproved (Lean), no prize, OEIS "Possible"
  on the #867 page (the sequence is attached to #839).
- Own repositories: `gh repo list davidbp87-droid` (529) has no
  erdos-867-* repo; the earlier erdos-839-* repo covers N ≤ 97 and is not
  duplicated here.

Claim: only f(116..123) = 66,67,67,68,68,69,69,70 as a finite partial
result.  If earlier values past 115 exist that these searches missed,
read this as an independent confirmation.
