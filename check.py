"""Check every code in codes/ from the definition, in two separate ways.

Run: python check.py      (Python 3.8+, standard library only)
"""
import csv, hashlib, json, sys
from itertools import combinations
from pathlib import Path

CODES = Path(__file__).resolve().parent / "codes"


def distance(x, y):
    """Fewest insertions and deletions turning x into y."""
    prev = [0] * (len(y) + 1)
    for a in x:
        cur = [0]
        for j, b in enumerate(y, 1):
            cur.append(prev[j - 1] + 1 if a == b else max(prev[j], cur[j - 1]))
        prev = cur
    return len(x) + len(y) - 2 * prev[-1]


def inside(s, t):
    """True if the letters of s appear in t, in order."""
    it = iter(t)
    return all(ch in it for ch in s)


def far_apart(x, y, d):
    """Second method: True if x and y are at least d apart."""
    if len(x) > len(y):
        x, y = y, x
    gap = len(y) - len(x)
    if gap >= d:
        return True
    m = min((d - 1 - gap) // 2, len(x))
    left = {"".join(c) for c in combinations(x, len(x) - m)}
    return not any(inside(s, y) for s in left)


def problem(words, q, n, d):
    """Return a description of the first fault found, or None."""
    if len(set(words)) != len(words):
        return "repeated word"
    for w in words:
        if len(w) > n or not set(w) <= set("0123456789"[:q]):
            return f"bad word {w!r}"
    for x, y in combinations(words, 2):
        if distance(x, y) < d or not far_apart(x, y, d):
            return f"{x!r} and {y!r} are too close"
    return None


def main():
    failed = 0
    with open(CODES / "summary.csv", newline="") as f:
        rows = list(csv.DictReader(f))
    for r in rows:
        raw = (CODES / r["file"]).read_bytes()
        words = json.loads(raw)
        q, n, d = (int(a) for a in r["file"][1:].split("-")[:3])
        fault = problem(words, q, n, d)
        if not fault and len(words) != int(r["this_repo"]):
            fault = "wrong size"
        if not fault and hashlib.sha256(raw).hexdigest() != r["sha256"]:
            fault = "hash differs"
        failed += bool(fault)
        print("FAIL" if fault else "PASS", r["code"], len(words), fault or "")
    print(f"{len(rows) - failed} of {len(rows)} codes pass.")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
