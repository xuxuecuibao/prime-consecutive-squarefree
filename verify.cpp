// Verify that n - p and n - p + 1 are both squarefree for 3 <= n <= 2000000.
// An optional output path receives W(n), the least witnessing prime, one per line.
#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>

int main(int argc, char** argv) {
    if (argc > 2) {
        std::cerr << "Usage: verify [witness-file]\n";
        return 2;
    }
    constexpr int limit = 2'000'000;
    std::vector<bool> is_prime(limit + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int d = 2; d <= limit / d; ++d) {
        if (is_prime[d]) {
            for (int k = d * d; k <= limit; k += d) is_prime[k] = false;
        }
    }
    std::vector<int> primes;
    std::vector<bool> squarefree(limit + 1, true);
    squarefree[0] = false;
    for (int p = 2; p <= limit; ++p) {
        if (!is_prime[p]) continue;
        primes.push_back(p);
        if (p <= limit / p) {
            const int square = p * p;
            for (int k = square; k <= limit; k += square) squarefree[k] = false;
        }
    }

    std::ofstream witnesses;
    if (argc == 2) {
        witnesses.open(argv[1], std::ios::binary);
        if (!witnesses) {
            std::cerr << "Cannot open witness file\n";
            return 2;
        }
    }
    int unrestricted_failures = 0, half_failures = 0;
    int half_successes[2] = {};
    int largest_witness = 0, first_largest = 0;
    std::int64_t witness_sum = 0;
    std::cout << "range 3 " << limit << '\n';
    for (int n = 3; n <= limit; ++n) {
        int least = 0;
        for (int p : primes) {
            if (p >= n) break;
            const int m = n - p;
            if (squarefree[m] && squarefree[m + 1]) {
                least = p;
                break;
            }
        }
        if (argc == 2) witnesses << least << '\n';
        if (least == 0) ++unrestricted_failures;
        if (least == 0 || least > n / 2) {
            ++half_failures;
            std::cout << "exception " << n << " least_prime " << least << '\n';
        } else {
            ++half_successes[n % 2];
        }
        witness_sum += least;
        if (least > largest_witness) {
            largest_witness = least;
            first_largest = n;
        }
    }
    if (argc == 2) {
        witnesses.close();
        if (!witnesses) {
            std::cerr << "Error writing witness file\n";
            return 2;
        }
    }
    std::cout << "integers_checked " << limit - 2 << '\n'
              << "unrestricted_failures " << unrestricted_failures << '\n'
              << "half_failures " << half_failures << '\n'
              << "half_successes_even " << half_successes[0] << '\n'
              << "half_successes_odd " << half_successes[1] << '\n'
              << "sum_of_least_primes " << witness_sum << '\n'
              << "largest_least_prime " << largest_witness << '\n'
              << "first_n_attaining_largest " << first_largest << '\n';
    return 0;
}
