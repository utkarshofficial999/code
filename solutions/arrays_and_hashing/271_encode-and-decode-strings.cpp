/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a delimiter that never appears in the length itself. While decoding we read the length, skip the delimiter and extract exactly that many characters. This makes the process linear and works for any possible characters inside the original strings.
 *
 * --- Approach ---
 * 1. **Encoding**
 * * For every string `s` in the input vector, append `to_string(s.size())`, a chosen delimiter (e.g., '`/`'), and then `s` itself to the result string.
 * * The delimiter separates the length field from the actual data; the length tells us exactly where the next string starts, regardless of the characters contained in `s`.
 * 
 * 2. **Decoding**
 * * Scan the encoded string from left to right.
 * * Locate the next delimiter '`/`' to obtain the length field, convert it to an integer (`size_t`).
 * * Move past the delimiter and take the next `len` characters as one decoded string.
 * * Continue until the whole encoded string is consumed.
 * 
 * 3. **Edge Cases**
 * * Empty input vector → encoded string is empty.
 * * Empty encoded string → decoded vector is empty.
 * * Very long strings → use `size_t`/`stoull` to avoid overflow.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (both encoding and decoding scan each character once).
 * Space Complexity: O(N) for the output (encoded string or decoded vector). No extra auxiliary space beyond the output.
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
        encoded.reserve( /* rough reservation */ 0 );
        for (const auto& s : strs) {
            encoded += std::to_string(s.size());
            encoded += '/';               // delimiter
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    std::vector<std::string> decode(const std::string& s) {
        std::vector<std::string> result;
        std::size_t i = 0;
        while (i < s.size()) {
            // find delimiter that ends the length field
            std::size_t delimPos = s.find('/', i);
            // length field must exist; if not, malformed input (not expected in LeetCode)
            std::size_t len = static_cast<std::size_t>(std::stoull(s.substr(i, delimPos - i)));
            i = delimPos + 1;                     // move past delimiter
            result.emplace_back(s.substr(i, len));
            i += len;                             // skip the extracted string
        }
        return result;
    }
};
