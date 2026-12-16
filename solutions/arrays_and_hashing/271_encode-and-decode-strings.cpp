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
 * Since the length is read first, the separator can appear anywhere inside the original string without ambiguity.
 *
 * --- Approach ---
 * 1. **Encode**
 * * For every string `str` in the input vector, append `to_string(str.size())`, a delimiter (e.g., '`/`'), and then `str` itself to the result string.
 * * The delimiter is guaranteed not to be part of the length representation, so the decoding step can reliably locate the boundary.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * Find the next delimiter '`/`' – the substring before it is the length `len`.
 * * Convert `len` to an integer, then take the next `len` characters as the original string.
 * * Advance the cursor past the extracted part and repeat until the whole encoded string is processed.
 * 
 * 3. **Edge Cases**
 * * Empty input vector → returns an empty string.
 * * Empty strings inside the vector are encoded as "`0/`" and correctly decoded.
 * * All characters (including the delimiter) are allowed inside the original strings because the delimiter is only examined after the length has been parsed.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (both encoding and decoding scan each character once).
 * Space Complexity: O(N) for the output string / decoded vector (aside from the input).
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
#include <cstdlib>   // for std::stoll
#include <cstddef>   // for std::size_t

class Solution {
public:
    // Encodes a list of strings to a single string.
    std::string encode(const std::vector<std::string>& strs) {
        std::string encoded;
        encoded.reserve( (size_t)std::accumulate(strs.begin(), strs.end(), 0LL,
                         [](long long sum, const std::string& s){ return sum + s.size(); })
                         + strs.size() * 5 ); // rough reservation

        for (const auto& s : strs) {
            encoded += std::to_string(s.size());
            encoded += '/';          // delimiter
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    std::vector<std::string> decode(const std::string& s) {
        std::vector<std::string> result;
        std::size_t i = 0;
        while (i < s.size()) {
            // locate delimiter
            std::size_t slashPos = s.find('/', i);
            // safety check (should never happen for valid input)
            if (slashPos == std::string::npos) break;

            // length substring -> integer
            std::string lenStr = s.substr(i, slashPos - i);
            long long len = std::stoll(lenStr);   // length fits in long long

            // extract the actual string
            std::size_t start = slashPos + 1;
            std::string cur = s.substr(start, static_cast<std::size_t>(len));
            result.push_back(std::move(cur));

            // move cursor forward
            i = start + static_cast<std::size_t>(len);
        }
        return result;
    }
};
