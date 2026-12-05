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
 * During decoding we first read the length (stopping at the separator), then take exactly that many characters as the original string. This makes the process independent of the characters that appear inside the strings.
 *
 * --- Approach ---
 * 1. **Encode**
 * * Initialise an empty `std::string ans`.
 * * For every string `w` in the input vector:
 * – Append `std::to_string(w.size())`, then a delimiter (e.g., '`/`'), then the string itself.
 * * Return the concatenated result.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * While the scan index `i` is less than `s.size()`:
 * – Read characters until the delimiter '`/`' to obtain the length `len`.
 * – Convert the collected digits to an integer.
 * – The next `len` characters (starting after the delimiter) form the original string; push it into the answer vector.
 * – Move the scan index past those `len` characters and repeat.
 * 
 * 3. The delimiter is only used to separate the length from the string; the actual string may contain any characters, including the delimiter, because we never rely on it after the length has been parsed.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters in all strings combined (both for encoding and decoding).
 * Space Complexity: O(N) for the output string in encode and for the resulting vector in decode.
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
        encoded.reserve( (size_t)1e6 ); // optional reservation for speed
        for (const auto& w : strs) {
            encoded += std::to_string(w.size());
            encoded += '/';               // delimiter between length and string
            encoded += w;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    std::vector<std::string> decode(const std::string& s) {
        std::vector<std::string> decoded;
        std::size_t i = 0, n = s.size();

        while (i < n) {
            // read length
            std::size_t len = 0;
            while (i < n && s[i] != '/') {
                len = len * 10 + (s[i] - '0');
                ++i;
            }
            ++i; // skip the delimiter '/'

            // extract the string of length 'len'
            decoded.emplace_back(s.substr(i, len));
            i += len;
        }
        return decoded;
    }
};
