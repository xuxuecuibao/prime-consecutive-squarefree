#!/usr/bin/env python3
"""Exact arithmetic for the endpoint and the two finite sums in the proof."""

from fractions import Fraction as F
from math import isqrt


def prime_sum(first, last):
    return sum(
        F(1, q * (q - 1))
        for q in range(first, last + 1)
        if all(q % d for d in range(2, isqrt(q) + 1))
    )


def log_bounds(value, terms=3):
    """Bound log(value) by its atanh series and a geometric remainder."""
    t = (value - 1) / (value + 1)
    lower = sum(2 * t**j / j for j in range(1, 2 * terms, 2))
    j = 2 * terms + 1
    return lower, lower + 2 * t**j / (j * (1 - t**2))


def check(condition, message):
    if not condition:
        raise ArithmeticError(message)
    print("PASS", message)


small = prime_sum(3, 47)
middle = prime_sum(48, 97)
check(small < F(27, 100), "prime sum on [3, 47] < 27/100")
check(middle < F(21, 10000), "prime sum on (47, 97] < 21/10000")
check(F(21, 10000) + F(1, 288) < F(1, 175), "21/10000 + 1/288 < 1/175")

# 10 = 2^3 * (5/4).
lo2, hi2 = log_bounds(F(2))
lo54, hi54 = log_bounds(F(5, 4))
lo, hi = F(69, 5), F(14)
check(lo < 6 * (3 * lo2 + lo54) < 6 * (3 * hi2 + hi54) < hi,
      "69/5 < log(10^6) < 14")
log4_upper, sqrt2_upper = F(7, 5), F(10, 7)
check(2 * hi2 < log4_upper, "log(4) < 7/5")
check(2 < sqrt2_upper**2, "sqrt(2) < 10/7")

losses = (
    F(553, 1000) / lo,
    2 * hi / (175 * (lo / 3 - log4_upper)),
    hi / (6 * (100 - 6)),
    2 * sqrt2_upper * hi / 3000,
    hi / 10000,
)
caps = [F(k, 10000) for k in (401, 500, 249, 134, 14)]
check(all(loss <= cap for loss, cap in zip(losses, caps)),
      "endpoint loss caps in units of 1/10000: 401 500 249 134 14")
check(sum(caps) == F(1298, 10000) and F(23, 100) - sum(caps) > F(1, 10),
      "sum of caps = 1298/10000; 23/100 - 1298/10000 > 1/10")
