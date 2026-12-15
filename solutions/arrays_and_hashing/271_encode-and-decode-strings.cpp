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
 * During decoding we can read the length, skip the separator, and extract exactly that many characters – no matter what characters the original string contains.
 *
 * --- Approach ---
 * 1. **Encode**
 * * For every string `str` in the input vector, append `to_string(str.size())`, then a delimiter `'/'`, then `str` itself to the result string.
 * * The delimiter is guaranteed not to be part of the length representation, so the decoding process can reliably locate it.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * Find the next `'/'` – the characters before it form the length `len`.
 * * Convert `len` to an integer, then take the next `len` characters as the original string.
 * * Advance the pointer past the extracted part and repeat until the whole encoded string is processed.
 * 
 * 3. Return the reconstructed vector of strings.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (both encoding and decoding scan each character once).
 * Space Complexity: O(N) for the output (the encoded string or the decoded vector). No extra auxiliary structures beyond a few indices.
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
#include <sstream>
#include <cstdlib>

class Solution {
public:
    // Encodes a list of strings to a single string.
    std::string encode(const std::vector<std::string>& strs) {
        std::string encoded;
        for (const auto& s : strs) {
            encoded += std::to_string(s.size());
            encoded += '/';               // delimiter separating length and content
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    std::vector<std::string> decode(const std::string& s) {
        std::vector<std::string> result;
        size_t i = 0;
        while (i < s.size()) {
            // locate delimiter '/'
            size_t slashPos = s.find('/', i);
            // safety check (should never happen for a valid encoding)
            if (slashPos == std::string::npos) break;

            // length substring -> integer
            std::string lenStr = s.substr(i, slashPos - i);
            size_t len = std::stoull(lenStr);   // use unsigned long long to avoid overflow

            // extract the original string of length 'len'
            size_t start = slashPos + 1;
            std::string word = s.substr(start, len);
            result.push_back(std::move(word));

            // move index to the beginning of the next encoded block
            i = start + len;
        }
        return result;
    }
};
