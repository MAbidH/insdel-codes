# Larger variable-length insertion/deletion codes

Fifteen explicit binary and ternary codes, each larger than the entry in the 2008 table of Baker, Flack and Houghten. Thirteen are also larger than the values Craftly Cloud published on 16 December 2026.

**Md Abid Hasan**, December 2026.

## Results

Dq(n,d) is the largest number of words of length **at most** n, over an alphabet of q symbols, such that any two words are at least d insertions and deletions apart.

| Code | 2008 table | Craftly | This repo | Seed |
|---|---|---|---|---|
| D2(11,3) | 205–511 | 261 | **262** | 3 |
| D2(11,5) | 30–87 | 34 | **35** | 2 |
| D2(11,6) | 24–55 | – | **26** | 1 |
| D2(12,5) | 45–175 | 52 | **54** | 2 |
| D2(12,6) | 36–111 | – | **42** | 1 |
| D3(7,3) | 158–364 | 175 | **180** | 3 |
| D3(7,4) | 122–337 | 136 | **140** | 3 |
| D3(8,3) | 396–1093 | 431 | **444** | 3 |
| D3(8,4) | 310–1012 | 334 | **350** | 3 |
| D3(8,5) | 43–130 | 49 | **50** | 3 |
| D3(8,6) | 36–112 | 40 | **42** | 3 |
| D3(9,5) | 92–391 | 100 | **103** | 2 |
| D3(9,6) | 75–337 | 82 | **84** | 2 |
| D3(9,7) | 20–76 | 22 | **23** | 2 |
| D3(9,8) | 18–67 | 20 | **21** | 2 |

Each code is a list of words in `codes/`. Sizes, seeds and SHA-256 hashes are in `codes/summary.csv`.

## What is and isn't claimed

- These are lower bounds. None is claimed to be optimal.
- On 17 December 2026 we found no larger public values for these fifteen entries. The 2008 table is old, so there may be work we missed. If you know of any, please open an issue and it will be credited here.
- This has not been peer reviewed.
- The same search did not do well on D2(12,3). It reached 408, while [Craftly](https://cloud.craftlyrobot.com/research/) has 480 and [another repository](https://github.com/MD-Mushfiqur123/d2-12-3-482) has 482.

## Check it yourself

Python 3.8 or newer, nothing to install:

```
python check.py
```

It tests every pair of words in two ways: with a longest common subsequence, and by deleting letters and looking for what is left inside the other word. It also compares hashes.

## How the codes were found

Each possible word is a point, and two words are joined if they are too close. A code is then a set of points with no joins between them. `search.c` looks for a large set with tabu search: it repeatedly adds the word that clashes with the fewest chosen words, removes those that clash, and bars them from returning for a few steps.

Every run started from an empty code and used no one else's codes. Runs lasted from 30 seconds to 3 minutes on one processor core.

```
gcc -O3 -march=native search.c -o search
./search 3 8 5 120 3 out.json
```

The arguments are q, n, d, seconds, seed and output file. The same seed follows the same path, so a slower computer needs more time to reach the same code. The largest cases need about 1 GB of memory.

## Sources and thanks

- S. Baker, R. Flack and S. Houghten, "Optimal Variable-Length Insertion-Deletion Correcting Codes and Edit Metric Codes", *Congressus Numerantium* 186 (2008), 65–80. [Online table](https://www.cosc.brocku.ca/~houghten/insdel.html), last modified 5 August 2008.
- [Craftly Cloud research page](https://cloud.craftlyrobot.com/research/). Checking their published results is what led to this work, and their values were the targets to beat.

## Licence

MIT, for the code and the word lists.
