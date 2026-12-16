/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing its length and a special separator (e.g., ‘#’). Because the length tells us exactly how many characters belong to the current string, the separator itself can appear inside the string without ambiguity.
 *
 * --- Approach ---
 * 1. **Encode**
 * * Iterate over the input vector `strs`.
 * * For each string `s`, append `to_string(s.size())`, then a delimiter `'#'`, then the string itself to the result.
 * * The final concatenated string represents the whole list.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * Read characters until the delimiter `'#'` to obtain the length `len`.
 * * Convert `len` to an integer, then take the next `len` characters as the original string and push it into the answer vector.
 * * Continue until the end of the encoded string.
 * 
 * Both steps run in linear time with respect to the total number of characters.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the sum of lengths of all strings (including delimiters).
 * Space Complexity: O(N) for the encoded string and the decoded vector.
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
#include <stdexcept> // for std::invalid_argument

class Solution {
public:
    // Encodes a list of strings to a single string.
    std::string encode(const std::vector<std::string>& strs) {
        std::string encoded;
        // Reserve an approximate size to reduce reallocations.
        size_t total_len = 0;
        for (const auto& s : strs) total_len += s.size() + 20; // extra for length+delimiter
        encoded.reserve(total_len);

        for (const auto& s : strs) {
            encoded.append(std::to_string(s.size()));
            encoded.push_back('#');          // delimiter
            encoded.append(s);
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    std::vector<std::string> decode(const std::string& s) {
        std::vector<std::string> result;
        size_t i = 0;
        const size_t n = s.size();

        while (i < n) {
            // Find delimiter '#'
            size_t delim = s.find('#', i);
            if (delim == std::string::npos) {
                throw std::invalid_argument("Invalid encoded string: missing delimiter");
            }

            // Extract length
            std::string len_str = s.substr(i, delim - i);
            size_t len = 0;
            // Manual conversion to avoid overflow issues with stoi on huge numbers
            for (char c : len_str) {
                if (c < '0' || c > '9')
                    throw std::invalid_argument("Invalid length field in encoded string");
                len = len * 10 + (c - '0');
            }

            // Move index past delimiter
            i = delim + 1;

            // Extract the original string of length 'len'
            if (i + len > n) {
                throw std::invalid_argument("Encoded string is truncated");
            }
            result.emplace_back(s.substr(i, len));
            i += len;
        }
        return result;
    }
};
