#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <string_view>
#include <vector>

struct Bits {
    std::vector<std::uint64_t> words;
    explicit Bits(std::size_t size) : words((size + 63) / 64) {}
    bool get(int k) const { return (words[k / 64] >> (k % 64)) & 1U; }
    void set(int k) { words[k / 64] |= std::uint64_t(1) << (k % 64); }
    void clear(int k) { words[k / 64] &= ~(std::uint64_t(1) << (k % 64)); }
};

int main(int argc, char** argv) {
    const bool parity = argc == 2 && std::string_view(argv[1]) == "--parity";
    if (argc != 1 && !parity) {
        std::cerr << "Usage: products [--parity]\n";
        return 4;
    }
    constexpr int limit = 1'000'000'000;
    Bits eligible(limit + 1);
    Bits three_factors(parity ? limit + 1 : 0);
    std::vector<int> primes;
    primes.reserve(27'000'000);
    primes.push_back(2);
    eligible.set(1);
    eligible.set(2);
    {
        // Store the composite flag for odd n at index n/2.
        Bits composite(limit / 2 + 1);
        for (int p = 3; p <= limit / p; p += 2) {
            if (composite.get(p / 2)) continue;
            for (int k = p * p; k <= limit; k += 2 * p) composite.set(k / 2);
        }
        for (int n = 3; n <= limit; n += 2) {
            if (composite.get(n / 2)) continue;
            eligible.set(n);
            // Every prime in a product of two or three primes is <= limit/2.
            if (n <= limit / 2) primes.push_back(n);
        }
    }
    // The remaining squarefree integers with at most three factors are
    // products p*q (p<q) or p*q*r (p<q<r).
    for (std::size_t i = 0; primes[i] <= limit / primes[i]; ++i) {
        const int p = primes[i], max_q = limit / p;
        for (auto q = primes.begin() + i + 1; q != primes.end() && *q <= max_q; ++q)
            eligible.set(p * (*q));
        for (auto q = primes.begin() + i + 1; q != primes.end() && *q <= max_q / (*q); ++q) {
            const int product = p * (*q), max_r = limit / product;
            for (auto r = q + 1; r != primes.end() && *r <= max_r; ++r) {
                const int m = product * (*r);
                eligible.set(m);
                if (parity) three_factors.set(m);
            }
        }
    }
    for (std::int64_t p : primes) {
        const std::int64_t square = p * p;
        if (square > limit + 1) break;
        for (std::int64_t m = square - 1; m <= limit; m += square) eligible.clear(m);
    }

    const auto last = std::upper_bound(primes.begin(), primes.end(), 2'000);
    const std::array<int, 6> exceptions{3, 5, 6, 14, 22, 30};
    std::vector<int> missing;
    std::uint64_t sum = 0, checksum = 14695981039346656037ULL;
    int largest = 0, first_largest = 0;
    for (int n = 3; n <= limit; ++n) {
        const bool exclude_triples = parity && n % 2 == 0;
        auto find_witness = [&](int bound) {
            for (auto p = primes.begin(); p != last && *p <= bound; ++p) {
                const int m = n - *p;
                if (eligible.get(m) && (!exclude_triples || !three_factors.get(m))) return *p;
            }
            return 0;
        };
        int witness = find_witness(n / 2);
        if (witness == 0) {
            missing.push_back(n);
            if (!std::binary_search(exceptions.begin(), exceptions.end(), n)) {
                std::cerr << "No half-range witness found for " << n << '\n';
                return 1;
            }
            witness = find_witness(n - 1);
            if (witness == 0) {
                std::cerr << "No unrestricted witness for " << n << '\n';
                return 2;
            }
        }
        sum += witness;
        checksum = (checksum ^ static_cast<unsigned>(witness)) * 1099511628211ULL;
        if (witness > largest) {
            largest = witness;
            first_largest = n;
        }
        if (n == 10'000'000 || n == 100'000'000 || n == limit) {
            std::cout << "up to " << n << " witness sum " << sum
                      << " checksum64 " << std::hex << checksum << std::dec
                      << " maximum witness " << largest << " first at " << first_largest << '\n';
        }
    }
    std::cout << "half-range exceptions:";
    for (int n : missing) std::cout << ' ' << n;
    std::cout << '\n';
    return std::equal(missing.begin(), missing.end(), exceptions.begin(), exceptions.end()) ? 0 : 3;
}
