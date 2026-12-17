/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length followed by a delimiter that never appears in the length itself (a non‑digit character). During decoding we can read the length up to the delimiter, then extract exactly that many characters for the original string. This makes the process deterministic and works for any possible characters inside the strings, including empty strings.
 *
 * --- Approach ---
 * 1. **Encoding**
 * * Initialise an empty `std::string ans`.
 * * For every string `s` in the input vector:
 * * Append `std::to_string(s.size())` (the length).
 * * Append a delimiter, e.g. `'#'`.
 * * Append the string `s` itself.
 * * Return the concatenated result.
 * 
 * 2. **Decoding**
 * * Iterate over the encoded string with an index `i`.
 * * Read characters until the delimiter `'#'` to obtain the length `len`.
 * * Convert the collected digits to an integer.
 * * Extract the next `len` characters as the original string and push it into the answer vector.
 * * Move the index past the extracted part and repeat until the end of the encoded string.
 * 
 * Both functions run in linear time with respect to the total number of characters processed.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters in all strings combined (including the delimiters added during encoding).
 * Space Complexity: O(N) for the encoded string and the vector returned by decode.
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
#include <cstddef>

class Solution {
public:
    // Encodes a list of strings to a single string.
    std::string encode(const std::vector<std::string>& strs) {
        std::string encoded;
        encoded.reserve(strs.size() * 10); // rough reservation, grows as needed
        for (const auto& s : strs) {
            encoded += std::to_string(s.size());
            encoded += '#';               // delimiter that never appears in the length part
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    std::vector<std::string> decode(const std::string& s) {
        std::vector<std::string> decoded;
        std::size_t i = 0;
        const std::size_t n = s.size();

        while (i < n) {
            // read length
            std::size_t len = 0;
            while (i < n && s[i] != '#') {
                len = len * 10 + (s[i] - '0');
                ++i;
            }
            ++i; // skip the delimiter '#'

            // extract the string of length 'len'
            decoded.emplace_back(s.substr(i, len));
            i += len;
        }
        return decoded;
    }
};
