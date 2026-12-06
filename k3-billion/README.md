# Three prime factors through one billion

For each integer from 3 through 1,000,000,000, inclusive, the programs seek a prime
`p` such that `m = n - p` and `m + 1` are positive and squarefree, and `m`
has at most three distinct prime factors. With `--parity`, the programs impose
at most two prime factors for even `n` and at most three for odd `n`.
The integer 1 has zero prime factors.
For 999,999,992 of the 999,999,998 inputs there is a witness with `2p <= n`.
The six exceptions are 3, 5, 6, 14, 22 and 30. Each has a witness with `p < n`.

## Reproduce the check

In this directory, use a C++17 compiler and run the programs sequentially.

```sh
c++ -std=c++17 -O3 -Wall -Wextra -pedantic segmented.cpp -o segmented
./segmented > segmented.out && cmp expected.txt segmented.out
./segmented --parity > segmented-parity.out && cmp expected-parity.txt segmented-parity.out

c++ -std=c++17 -O3 -Wall -Wextra -pedantic products.cpp -o products
./products > products.out && cmp expected.txt products.out
./products --parity > products-parity.out && cmp expected-parity.txt products-parity.out
```

Both programs test every integer in the interval. A successful run exits with
status zero. The two computations construct admissible remainders independently.

* `segmented.cpp` factors the integers in overlapping blocks. For squarefree
  inputs, dividing by every prime divisor up to the square root of the block
  endpoint leaves either 1 or one further prime. A separate sieve marks
  multiples of prime squares. After testing the prime 2, the witness search
  uses the unique odd residue class modulo 4 that avoids a factor 4 in each
  remainder.
* `products.cpp` marks 1, every prime, and all products of two or three
  distinct primes in increasing order. It clears every position `m` for
  which `m + 1` is divisible by a prime square. It then tests consecutive
  primes in increasing order against this table. In parity mode, a second
  table records exactly the products of three distinct primes and excludes
  those remainders for even inputs.

Both searches allow primes through 2,000, subject to the half bound. They
verify the entire allowed prime range for each of the six exceptions and
then find its least unrestricted witness. At every other input they find a
positive witness within the cutoff. Without the parity option, the largest
least witness is 797, first attained at 608,140,951. With the parity option,
it is 1,031, first attained at 462,605,608. Both modes have the same six exceptions.

The transcript reports the sum of the least witnesses and a 64-bit rolling
checksum at three endpoints. Starting with `h = 14695981039346656037`, the
checksum uses `h = (h XOR p) * 1099511628211` modulo 2 to the power 64 for
each successive witness. These summaries allow comparison between runs.
