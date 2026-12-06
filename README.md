# A prime and two consecutive squarefree integers

For each integer `n` from 3 through 2,000,000, the programs determine the least prime `p < n` for which both `n - p` and `n - p + 1` are squarefree. Every integer in the range has a witness. The least prime exceeds half of `n` exactly when `n` is 3, 5, 6, 14, 22, or 30.

The [verification note](verification.pdf) describes the algorithms, endpoint arithmetic, and checksums. Its [LaTeX source](verification.tex) is included.

## Reproduce the finite computation

Run these commands from the repository root with a C++17 compiler and Python 3.8 or later. The Python programs use only the standard library.

```sh
c++ -std=c++17 -O2 verify.cpp -o verify
./verify cpp-witnesses.txt > cpp-summary.txt
python3 crosscheck.py python-witnesses.txt > python-summary.txt
cmp cpp-summary.txt expected.txt
cmp python-summary.txt expected.txt
cmp cpp-witnesses.txt python-witnesses.txt
```

Each witness file contains one prime per line in ascending order of `n`, beginning with `n = 3`. The [C++ program](verify.cpp) searches candidate primes for each integer. The [independent Python program](crosscheck.py) computes the Möbius function with a linear sieve and enumerates sums in ascending prime order. Both print the [reference summary](expected.txt). Successful comparisons produce no output.

## Check the analytic constants

The [endpoint verifier](constants.py) uses rational arithmetic to bound the prime sums, logarithms, and normalized error terms in the analytic estimate.

```sh
python3 constants.py
```
