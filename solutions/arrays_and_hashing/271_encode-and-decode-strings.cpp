/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing its length and a delimiter that never appears in the length representation (e.g., ‘#’). During decoding we read the length, skip the delimiter, and extract exactly that many characters. This makes the process linear and immune to any characters that may be inside the original strings.
 *
 * --- Approach ---
 * 1. **Encoding**
 * - Iterate over the input vector `strs`.
 * - For each string `s`, append `to_string(s.size())`, then a delimiter `'#'`, then the string itself to the result.
 * - The concatenated result is the encoded single string.
 * 
 * 2. **Decoding**
 * - Scan the encoded string from left to right.
 * - Locate the next delimiter `'#'` to obtain the length substring, convert it to an integer (`size_t`).
 * - Move past the delimiter and take the next `len` characters as one original string.
 * - Continue until the whole encoded string is consumed.
 * 
 * 3. **Edge Cases**
 * - Empty input vector → encode returns an empty string; decode of an empty string returns an empty vector.
 * - Strings may contain any characters, including ‘#’; the delimiter is safe because it separates the length (which never contains ‘#’) from the actual data.
 * - Use `unsigned long long` (or `size_t`) for length to avoid overflow on very long strings.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (both encode and decode scan each character once).
 * Space Complexity: O(N) for the encoded string and the vector produced by decoding (output space).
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

class Solution {
public:
    // Encodes a list of strings to a single string.
    std::string encode(const std::vector<std::string>& strs) {
        std::string encoded;
        encoded.reserve( /* rough reservation */ 0 );
        for (const std::string& s : strs) {
            encoded += std::to_string(s.size());
            encoded += '#';               // delimiter between length and data
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    std::vector<std::string> decode(const std::string& s) {
        std::vector<std::string> result;
        std::size_t i = 0;
        while (i < s.size()) {
            // find delimiter '#'
            std::size_t j = i;
            while (j < s.size() && s[j] != '#') ++j;
            // length substring is s[i .. j-1]
            unsigned long long len = std::stoull(s.substr(i, j - i));
            i = j + 1;                     // skip '#'
            result.emplace_back(s.substr(i, static_cast<std::size_t>(len)));
            i += static_cast<std::size_t>(len);
        }
        return result;
    }
};
