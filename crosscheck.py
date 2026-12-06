"""Independent verification by a linear Möbius sieve and sums in prime order.

Optional argument: a path for the sequence of least witnesses in ascending n.
Only the Python standard library is required.
"""

import sys
from array import array

LIMIT = 2_000_000


def mobius_sieve(limit):
    composite = bytearray(limit + 1)
    mu = array("b", [0]) * (limit + 1)
    mu[1] = 1
    primes = []
    for k in range(2, limit + 1):
        if not composite[k]:
            primes.append(k)
            mu[k] = -1
        for p in primes:
            t = k * p
            if t > limit:
                break
            composite[t] = 1
            if k % p == 0:
                break  # mu[t] already equals zero.
            mu[t] = -mu[k]
    return mu, primes


def least_witnesses(limit):
    mu, primes = mobius_sieve(limit)
    starts = [m for m in range(1, limit - 1) if mu[m] and mu[m + 1]]
    least = array("L", [0]) * (limit + 1)
    remaining = limit - 2
    for p in primes:
        for m in starts:
            n = p + m
            if n > limit:
                break
            if least[n] == 0:
                least[n] = p
                remaining -= 1
        if remaining == 0:
            break
    return least


def main():
    if len(sys.argv) > 2:
        raise SystemExit("Usage: python3 crosscheck.py [witness-file]")
    least = least_witnesses(LIMIT)
    exceptions = [n for n in range(3, LIMIT + 1)
                  if least[n] == 0 or 2 * least[n] > n]
    print("range", 3, LIMIT)
    for n in exceptions:
        print("exception", n, "least_prime", least[n])
    checked = LIMIT - 2
    even_checked = LIMIT // 2 - 1
    even_exceptions = sum(n % 2 == 0 for n in exceptions)
    print("integers_checked", checked)
    print("unrestricted_failures", least.count(0) - 3)
    print("half_failures", len(exceptions))
    print("half_successes_even", even_checked - even_exceptions)
    print("half_successes_odd", checked - even_checked - len(exceptions) + even_exceptions)
    print("sum_of_least_primes", sum(least))
    largest = max(least)
    print("largest_least_prime", largest)
    print("first_n_attaining_largest", least.index(largest))
    if len(sys.argv) == 2:
        with open(sys.argv[1], "w", encoding="ascii", newline="\n") as out:
            out.writelines(f"{p}\n" for p in least[3:])


if __name__ == "__main__":
    main()
