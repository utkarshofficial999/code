/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a special separator (e.g., ‘/’).
 * During decoding we read the length, skip the separator, and extract exactly that many characters – this works for any characters inside the original strings, including the separator itself.
 *
 * --- Approach ---
 * 1. **Encode**
 * * Iterate over the input vector `strs`.
 * * For each string `s` append `to_string(s.size())`, a separator `'/'`, and the string itself to the result.
 * * The concatenated result is the encoded single string.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * Locate the next separator `'/'` to obtain the decimal length `len`.
 * * Convert the substring before the separator to an integer (`unsigned long long`).
 * * The next `len` characters form the original string – push it to the answer vector.
 * * Move the cursor past the extracted part and repeat until the whole encoded string is processed.
 * 
 * 3. Use `size_t` / `unsigned long long` for lengths to avoid overflow even for very long strings.
 *
 * --- Complexity ---
 * Time Complexity:  
 * Space Complexity: 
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
#include <cstdlib>   // for stoull
#include <stdexcept>

class Solution {
public:
    // Encodes a list of strings to a single string.
    std::string encode(const std::vector<std::string>& strs) {
        std::string encoded;
        encoded.reserve( /* rough reservation */ 0 );
        for (const auto& s : strs) {
            encoded += std::to_string(s.size());
            encoded += '/';               // separator that never appears in the length field
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    std::vector<std::string> decode(const std::string& s) {
        std::vector<std::string> result;
        std::size_t i = 0;
        const std::size_t n = s.size();

        while (i < n) {
            // find the separator that ends the length field
            std::size_t sep = i;
            while (sep < n && s[sep] != '/') ++sep;
            if (sep == n) throw std::invalid_argument("Malformed encoded string");

            // length of the next original string
            unsigned long long len = 0;
            // manual conversion avoids extra string allocation
            for (std::size_t p = i; p < sep; ++p) {
                char c = s[p];
                if (c < '0' || c > '9')
                    throw std::invalid_argument("Non‑digit in length field");
                len = len * 10 + (c - '0');
            }

            // extract the string of length 'len'
            std::size_t start = sep + 1;               // first character after '/'
            std::size_t end   = start + static_cast<std::size_t>(len);
            if (end > n) throw std::invalid_argument("Length exceeds encoded string size");

            result.emplace_back(s.substr(start, static_cast<std::size_t>(len)));
            i = end;                                   // move to the next encoded block
        }
        return result;
    }
};
