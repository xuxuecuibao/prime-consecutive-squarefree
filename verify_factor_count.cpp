// Minimum number of prime factors of the squarefree remainder, 3 <= n <= 2,000,000.
//
// Build: c++ -std=c++17 -O2 -Wall -Wextra -pedantic verify_factor_count.cpp -o verify_factor_count
// Run:   ./verify_factor_count
//
// Minimize omega(m) over n = p + m, where p is prime, m and m+1 are positive
// and squarefree, and 2*p <= n. For 3, 5, 6, 14, 22 and 30, use p < n
// instead. Count distinct prime factors, with omega(1) = 0.
// Expected counts for minima 0, 1, 2, 3: 4, 1,055,645, 944,348, 1.
// The only n with minimum 3 is 73. No n has a larger minimum.
// The program returns a nonzero exit status if verification fails.

#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <vector>

constexpr int limit = 2'000'000;
constexpr std::array<int, 6> exceptions{3, 5, 6, 14, 22, 30};
constexpr int no_witness = std::numeric_limits<int>::max();

struct Sieve {
    std::vector<int> primes;
    std::vector<unsigned char> omega;
    std::vector<bool> squarefree;

    explicit Sieve(int top) : omega(top + 1), squarefree(top + 1, true) {
        squarefree[0] = false;
        for (int q = 2; q <= top; ++q) {
            if (omega[q] != 0) continue;  // A smaller prime divides q.
            primes.push_back(q);
            for (int multiple = q; multiple <= top; multiple += q) {
                ++omega[multiple];
            }
            const std::int64_t square = std::int64_t(q) * q;
            for (std::int64_t multiple = square; multiple <= top; multiple += square) {
                squarefree[multiple] = false;
            }
        }
    }

    bool is_prime(int n) const {
        return std::binary_search(primes.begin(), primes.end(), n);
    }

    bool is_pair(int m) const {
        return squarefree[m] && squarefree[m + 1];
    }
};

int minimum_factors(int n, int prime_bound, const Sieve& sieve) {
    // The unique candidate with zero prime factors is m = 1.
    if (n - 1 <= prime_bound && sieve.is_prime(n - 1)) return 0;

    int lower_bound = 1;
    if (n % 2 == 1) {
        // One prime factor would make m prime, since m is squarefree.
        // If n is odd and p,m are primes, one of them must equal 2.
        if (2 <= prime_bound && sieve.is_prime(n - 2) && sieve.is_pair(n - 2)) return 1;
        if (n - 2 <= prime_bound && sieve.is_prime(n - 2)) return 1;  // m = 2
        lower_bound = 2;
    }

    int best = no_witness;
    for (int p : sieve.primes) {
        if (p > prime_bound) break;
        const int m = n - p;
        if (!sieve.is_pair(m)) continue;
        best = std::min(best, static_cast<int>(sieve.omega[m]));
        if (best == lower_bound) break;
    }
    return best;
}

int main() {
    const Sieve sieve(limit);
    std::map<int, int> histogram;
    std::vector<int> three_or_more;
    for (int n = 3; n <= limit; ++n) {
        const bool unrestricted = std::binary_search(exceptions.begin(), exceptions.end(), n);
        const int prime_bound = unrestricted ? n - 1 : n / 2;
        const int rank = minimum_factors(n, prime_bound, sieve);
        if (rank == no_witness) {
            std::cerr << "No admissible representation for " << n << '\n';
            return 1;
        }
        ++histogram[rank];
        if (rank >= 3) three_or_more.push_back(n);
    }

    for (const auto& [rank, count] : histogram) {
        std::cout << "minimum " << rank << ": " << count << '\n';
    }
    std::cout << "n with minimum >= 3:";
    for (int n : three_or_more) std::cout << ' ' << n;
    std::cout << '\n';

    const std::map<int, int> expected{{0, 4}, {1, 1'055'645}, {2, 944'348}, {3, 1}};
    if (histogram != expected || three_or_more != std::vector<int>{73}) {
        std::cerr << "The computed results differ from the reference values.\n";
        return 1;
    }
    return 0;
}
