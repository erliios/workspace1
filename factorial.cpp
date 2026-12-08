// factorial.cpp
// Calculates the factorial of a non-negative integer.
//
// Build: g++ -std=c++17 -Wall -Wextra -O2 factorial.cpp -o factorial
// Usage: ./factorial            (prompts for a number)
//        ./factorial 10         (number given as an argument)

#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

// Largest n whose factorial fits in an unsigned 64-bit integer (20! = 2432902008176640000).
constexpr unsigned int kMaxN = 20;

std::uint64_t factorial(unsigned int n) {
    if (n > kMaxN) {
        throw std::overflow_error("factorial(" + std::to_string(n) +
                                  ") does not fit in 64 bits (max n = " +
                                  std::to_string(kMaxN) + ")");
    }
    std::uint64_t result = 1;
    for (unsigned int i = 2; i <= n; ++i) {
        result *= i;
    }
    return result;
}

// Parses a non-negative integer, rejecting signs, junk and out-of-range values.
bool parseNumber(const std::string& text, unsigned int& out) {
    if (text.empty()) return false;
    for (char c : text) {
        if (c < '0' || c > '9') return false;
    }
    try {
        unsigned long value = std::stoul(text);
        if (value > std::numeric_limits<unsigned int>::max()) return false;
        out = static_cast<unsigned int>(value);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

int main(int argc, char* argv[]) {
    std::string input;
    if (argc > 1) {
        input = argv[1];
    } else {
        std::cout << "Enter a non-negative integer (0-" << kMaxN << "): ";
        if (!(std::cin >> input)) {
            std::cerr << "Error: no input received.\n";
            return 1;
        }
    }

    unsigned int n = 0;
    if (!parseNumber(input, n)) {
        std::cerr << "Error: '" << input << "' is not a valid non-negative integer.\n";
        return 1;
    }

    try {
        const std::uint64_t result = factorial(n);
        std::cout << n << "! = " << result << '\n';
    } catch (const std::overflow_error& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
