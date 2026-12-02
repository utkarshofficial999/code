/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a special separator.
 * During decoding we can read the length up to the separator, then extract exactly that many characters – this works for any possible characters inside the original strings.
 *
 * --- Approach ---
 * 1. **Encoding**
 * * Initialise an empty `std::string ans`.
 * * For every string `s` in the input vector:
 * – Append `std::to_string(s.size())`.
 * – Append a delimiter that never appears in the length representation, e.g. `'#'`.
 * – Append the string `s` itself.
 * * Return the concatenated result.
 * 
 * 2. **Decoding**
 * * Scan the encoded string from left to right.
 * * For each token:
 * – Read characters until the delimiter `'#'` to obtain the length `len`.
 * – Convert the collected characters to an integer.
 * – Take the next `len` characters as the original string and push it into the answer vector.
 * * Continue until the whole encoded string is consumed.
 * 
 * 3. **Correctness Guarantees**
 * * The delimiter separates the length from the payload, so the payload may contain any character (including `'#'`) without ambiguity.
 * * Length‑prefix ensures we know exactly where each original string ends, even when it is empty.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (including the extra characters for lengths and delimiters).
 * Space Complexity: O(N) for the encoded string and the vector produced by decoding.
 */

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <stack>
#include <algorithm>
#include <cmath>
using namespace std;

#include <string>
#include <vector>
#include <cstddef>   // for size_t
#include <stdexcept> // for std::invalid_argument

class Solution {
public:
    // Encode a list of strings to a single string.
    std::string encode(const std::vector<std::string>& strs) {
        std::string encoded;
        encoded.reserve(estimateSize(strs)); // optional reservation for speed

        for (const auto& s : strs) {
            encoded += std::to_string(s.size());
            encoded += '#';               // delimiter
            encoded += s;                 // actual string (may be empty)
        }
        return encoded;
    }

    // Decode a single string back to a list of strings.
    std::vector<std::string> decode(const std::string& s) {
        std::vector<std::string> result;
        std::size_t i = 0;
        const std::size_t n = s.size();

        while (i < n) {
            // 1) read length
            std::size_t j = i;
            while (j < n && s[j] != '#') ++j;
            if (j == n) throw std::invalid_argument("Invalid encoded string: missing delimiter");

            std::size_t len = 0;
            // convert substring [i, j) to integer
            for (std::size_t k = i; k < j; ++k) {
                char c = s[k];
                if (c < '0' || c > '9')
                    throw std::invalid_argument("Invalid encoded string: non‑digit in length");
                len = len * 10 + (c - '0');
            }

            // 2) extract the actual string of length 'len'
            std::size_t start = j + 1; // character after '#'
            if (start + len > n) throw std::invalid_argument("Invalid encoded string: length exceeds data");

            result.emplace_back(s.substr(start, len));
            i = start + len; // move to next encoded block
        }
        return result;
    }

private:
    // Helper to roughly estimate needed capacity for the encoded string.
    static std::size_t estimateSize(const std::vector<std::string>& strs) {
        std::size_t total = 0;
        for (const auto& s : strs) {
            // digits of length + 1 delimiter + actual characters
            total += numDigits(s.size()) + 1 + s.size();
        }
        return total;
    }

    static std::size_t numDigits(std::size_t x) {
        if (x == 0) return 1;
        std::size_t cnt = 0;
        while (x) {
            ++cnt;
            x /= 10;
        }
        return cnt;
    }
};
