#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <string_view>
#include <vector>

constexpr int limit = 1'000'000'000;
constexpr int witness_cutoff = 2'000;
constexpr int block_length = 500'000;
constexpr std::array<int, 6> exceptions{3, 5, 6, 14, 22, 30};

std::vector<int> make_primes(int upper) {
    std::vector<int> primes;
    for (int k = 2; k <= upper; ++k) {
        bool prime = true;
        for (int p : primes) {
            if (p * p > k) break;
            if (k % p == 0) {
                prime = false;
                break;
            }
        }
        if (prime) primes.push_back(k);
    }
    return primes;
}

struct Segment {
    int first;
    std::vector<unsigned char> factors, squarefree;

    Segment(int low, int high, const std::vector<int>& primes)
        : first(low), factors(high - low + 1), squarefree(high - low + 1, true) {
        const int length = high - low + 1;
        std::vector<int> residual(length);
        std::iota(residual.begin(), residual.end(), low);
        for (int p : primes) {
            const std::int64_t square = std::int64_t(p) * p;
            if (square > high) break;
            for (int j = (p - low % p) % p; j < length; j += p) {
                residual[j] /= p;
                ++factors[j];
            }
            for (std::int64_t j = (square - low % square) % square; j < length; j += square)
                squarefree[j] = false;
        }
        // On squarefree inputs the remaining cofactor is either 1 or a prime.
        for (int j = 0; j < length; ++j)
            if (residual[j] > 1) ++factors[j];
    }

    bool admissible(int m, int max_factors) const {
        const int i = m - first;
        return squarefree[i] && squarefree[i + 1] && factors[i] <= max_factors;
    }
};

int main(int argc, char** argv) {
    const bool parity = argc == 2 && std::string_view(argv[1]) == "--parity";
    if (argc != 1 && !parity) {
        std::cerr << "Usage: segmented [--parity]\n";
        return 4;
    }
    const auto primes = make_primes(32'000);  // exceeds sqrt(limit)
    std::vector<int> small, by_residue[4];
    for (int p : primes) {
        if (p > witness_cutoff) break;
        small.push_back(p);
        if (p > 2) by_residue[p % 4].push_back(p);
    }
    std::vector<int> failures;
    std::uint64_t sum = 0, checksum = 14695981039346656037ULL;
    int largest = 0, first_largest = 0;
    for (int low = 3; low <= limit; low += block_length) {
        const int high = std::min(limit, low + block_length - 1);
        Segment segment(std::max(1, low - witness_cutoff), high, primes);
        // For n in this block, m+1 <= high-1 and m >= first.
        for (int n = low; n <= high; ++n) {
            const int bound = n / 2;
            const int max_factors = parity && n % 2 == 0 ? 2 : 3;
            int witness = 0;
            if (bound >= 2 && segment.admissible(n - 2, max_factors)) {
                witness = 2;
            } else {
                // Among odd primes exactly one class modulo 4 can survive.
                const int residue = n % 4 < 2 ? 3 : 1;
                for (int p : by_residue[residue]) {
                    if (p > bound) break;
                    if (segment.admissible(n - p, max_factors)) {
                        witness = p;
                        break;
                    }
                }
            }
            if (witness == 0) {
                failures.push_back(n);
                if (!std::binary_search(exceptions.begin(), exceptions.end(), n)) {
                    std::cerr << "No half-range witness found for " << n << '\n';
                    return 1;
                }
                // For the six exceptions, n-1 is below the search cutoff.
                for (int p : small) {
                    if (p >= n) break;
                    if (segment.admissible(n - p, max_factors)) {
                        witness = p;
                        break;
                    }
                }
                if (witness == 0) {
                    std::cerr << "No unrestricted witness for " << n << '\n';
                    return 2;
                }
            }
            if (witness > largest) {
                largest = witness;
                first_largest = n;
            }
            sum += witness;
            checksum = (checksum ^ static_cast<unsigned>(witness)) * 1099511628211ULL;
            if (n == 10'000'000 || n == 100'000'000 || n == limit) {
                std::cout << "up to " << n << " witness sum " << sum
                          << " checksum64 " << std::hex << checksum << std::dec
                          << " maximum witness " << largest << " first at " << first_largest << '\n';
            }
        }
    }
    std::cout << "half-range exceptions:";
    for (int n : failures) std::cout << ' ' << n;
    std::cout << '\n';
    return std::equal(failures.begin(), failures.end(), exceptions.begin(), exceptions.end()) ? 0 : 3;
}
