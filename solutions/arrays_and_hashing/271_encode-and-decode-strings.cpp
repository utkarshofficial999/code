/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a special separator (e.g., ‘/’). Because the length tells us exactly how many characters belong to the original string, the separator can never be ambiguous, even if the original string itself contains ‘/’.
 *
 * --- Approach ---
 * 1. **Encode**
 * * For every string `str` in the input vector:
 * – Compute its length `len`.
 * – Append `len`, a separator `'/'`, and then `str` to the result string.
 * * The concatenation of all such blocks is the encoded representation.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * Read characters until the separator `'/'` to obtain the length `len` of the next original string.
 * * Convert the collected digits to an integer.
 * * Extract the next `len` characters as the original string and push it into the answer vector.
 * * Continue until the whole encoded string is processed.
 * 
 * 3. The algorithm works for empty strings (length = 0) and for any characters inside the original strings because the separator is only interpreted **after** the length field.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters in all strings combined (both encoding and decoding scan each character once).
 * Space Complexity: O(N) for the output string (encoding) or the output vector (decoding). No extra auxiliary space proportional to N is used besides the result.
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
#include <cstdlib>   // for std::stoll
#include <stdexcept>

class Solution {
public:
    // Encodes a list of strings to a single string.
    std::string encode(const std::vector<std::string>& strs) {
        std::string encoded;
        // Reserve an estimate to reduce reallocations (optional)
        size_t total_len = 0;
        for (const auto& s : strs) total_len += s.size() + 20; // extra for length and '/'
        encoded.reserve(total_len);

        for (const auto& s : strs) {
            encoded += std::to_string(s.size());
            encoded += '/';
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    std::vector<std::string> decode(const std::string& s) {
        std::vector<std::string> result;
        size_t i = 0;
        const size_t n = s.size();

        while (i < n) {
            // read length
            size_t j = i;
            while (j < n && s[j] != '/') ++j;
            if (j == n) throw std::invalid_argument("Invalid encoded string");

            // substring [i, j) holds the length in decimal
            std::string len_str = s.substr(i, j - i);
            // use stoll to safely handle large lengths
            long long len = std::stoll(len_str);
            if (len < 0) throw std::invalid_argument("Negative length in encoded string");

            i = j + 1; // move past '/'

            // extract the original string of length 'len'
            if (i + static_cast<size_t>(len) > n)
                throw std::invalid_argument("Encoded string truncated");

            result.emplace_back(s.substr(i, static_cast<size_t>(len)));
            i += static_cast<size_t>(len);
        }
        return result;
    }
};
