/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string with its length followed by a special separator (e.g., ‘/’). The length tells us exactly where a string ends, so the original content can contain any character, including the separator itself.
 *
 * --- Approach ---
 * 1. **Encode**
 * * Iterate over the input vector `strs`.
 * * For each string `t`, append `to_string(t.size())`, then a delimiter `'/'`, then the string itself to a result string `res`.
 * * Return `res`.
 * 
 * 2. **Decode**
 * * Scan the encoded string `s` from left to right.
 * * Read characters until the delimiter `'/'` to obtain the length `len` of the next original string.
 * * Convert `len` to an integer, then take the next `len` characters as the original string and push it into the answer vector.
 * * Continue until the whole encoded string is processed.
 * 
 * Both steps run in linear time with respect to the total number of characters.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters in all strings combined.
 * Space Complexity: O(N) for the encoded string (and for the output vector during decoding).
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
        // Reserve approximate size to avoid many reallocations
        size_t total_len = 0;
        for (const auto& s : strs) total_len += s.size() + 10; // extra for length and delimiter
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
        size_t i = 0, n = s.size();

        while (i < n) {
            // Find delimiter '/'
            size_t slash = i;
            while (slash < n && s[slash] != '/') ++slash;
            // Extract length
            size_t len = std::stoul(s.substr(i, slash - i));
            // Extract the actual string
            size_t start = slash + 1;
            result.emplace_back(s.substr(start, len));
            // Move to the next encoded segment
            i = start + len;
        }
        return result;
    }
};
