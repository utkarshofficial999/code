/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string with its length followed by a unique separator (e.g., ‘/’).
 * During decoding we read the length, skip the separator, and extract exactly that many characters – this works for any possible characters inside the original strings.
 *
 * --- Approach ---
 * 1. **Encode**
 * * For every string `str` in the input vector, append `to_string(str.size())`, then a separator `'/'`, then the string itself to the result.
 * * The concatenated result is the encoded single string.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * Locate the next separator `'/'`; the substring before it is the length `len` of the next original string.
 * * Convert `len` to an integer, move past the separator, take the next `len` characters as one decoded string, and continue until the whole encoded string is processed.
 * 
 * 3. **Edge‑case handling**
 * * Empty input vector → encoded string is empty.
 * * Empty strings inside the vector are encoded as `"0/"` and decoded correctly.
 * * Use `size_t`/`stoull` to avoid overflow for very long strings.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (both encoding and decoding scan each character once).
 * Space Complexity: O(N) for the output (encoded string or decoded vector).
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
#include <cstdlib>   // for std::stoull

class Solution {
public:
    // Encodes a list of strings to a single string.
    std::string encode(const std::vector<std::string>& strs) {
        std::string encoded;
        encoded.reserve( // optional reservation to reduce reallocations
            std::accumulate(strs.begin(), strs.end(), static_cast<std::size_t>(0),
                            [](std::size_t sum, const std::string& s){ return sum + s.size() + 20; }));
        for (const std::string& s : strs) {
            encoded += std::to_string(s.size());
            encoded += '/';
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    std::vector<std::string> decode(const std::string& s) {
        std::vector<std::string> result;
        std::size_t i = 0;
        while (i < s.size()) {
            // find the separator that ends the length field
            std::size_t slashPos = s.find('/', i);
            // malformed input guard (should not happen in LeetCode tests)
            if (slashPos == std::string::npos) break;

            // length of the next original string
            std::size_t len = static_cast<std::size_t>(std::stoull(s.substr(i, slashPos - i)));
            i = slashPos + 1;                     // move past the separator
            result.emplace_back(s.substr(i, len)); // extract the original string
            i += len;                             // advance to the start of the next length field
        }
        return result;
    }
};
