#!/usr/bin/env python3
"""Solver-free verification: witnesses valid by literal definition, sizes,
chain consistency f(N) in {f(N-1), f(N-1)+1} from f(115)=65 (prior table),
and negative controls.  Optimality of non-increment steps rests on the
exhaustive searches (solver.c and verify2.c), not on this script."""
import json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))

def valid(A):
    A = sorted(A); S = set(A)
    for i in range(len(A)):
        s = A[i]
        for j in range(i + 1, len(A)):
            s += A[j]
            if s in S: return False
            if s > A[-1]: break
    return True

def check(data):
    prev = data["prior_f115"]
    assert prev == 65
    for row in data["rows"]:
        N, f, w = row["N"], row["f"], row["witness"]
        assert f in (prev, prev + 1), (N, f, prev)
        assert len(w) == f and all(1 <= v <= N for v in w)
        assert len(set(w)) == len(w) and valid(w), (N, w)
        prev = f
    return True

def main():
    data = json.load(open(os.path.join(HERE, "results.json")))
    check(data)
    print("witnesses valid; chain from f(115)=65 consistent;",
          "f(%d)=%d" % (data["rows"][-1]["N"], data["rows"][-1]["f"]))
    bad = json.loads(json.dumps(data))
    bad["rows"][-1]["witness"] = sorted(set(bad["rows"][-1]["witness"]) | {1, 2})
    bad["rows"][-1]["f"] = len(bad["rows"][-1]["witness"])
    try:
        check(bad); print("NEGATIVE CONTROL FAILED"); sys.exit(1)
    except AssertionError:
        print("negative control (tampered witness) rejected OK")
    assert not valid([2, 3, 5]) and valid([2, 3, 6])
    print("VERIFY PASS")

if __name__ == "__main__":
    main()
