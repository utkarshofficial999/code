/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing its length and a special separator (e.g., ‘/’). While decoding we read the length, skip the separator, and extract exactly that many characters. Because the length tells us where a string ends, the actual content can contain any character, including the separator itself.
 *
 * --- Approach ---
 * 1. **Encode**
 * * Iterate over the input vector `strs`.
 * * For each string `s`, append `to_string(s.size())`, then a delimiter `'/'`, then `s` itself to the result string.
 * * Return the concatenated result.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * For each segment, read characters until the delimiter `'/'` to obtain the length `len`.
 * * Convert `len` to an integer (`size_t`).
 * * The next `len` characters form the original string; push it into the answer vector.
 * * Move the cursor past the extracted string and repeat until the end of the encoded string.
 * 
 * 3. Use `size_t` (or `uint64_t`) for lengths to avoid overflow on very long strings.
 *
 * --- Complexity ---
 * Time Complexity:  O(total_characters) – each character of the input is processed a constant number of times during encoding and decoding.
 * Space Complexity: O(total_characters) – the encoded string stores all characters plus a small constant‑size prefix for each original string.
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

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Encodes a list of strings to a single string.
    string encode(const vector<string>& strs) {
        string encoded;
        // Reserve approximate size to reduce reallocations
        size_t total_len = 0;
        for (const auto& s : strs) total_len += s.size() + 20; // extra for length and delimiter
        encoded.reserve(total_len);

        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';          // delimiter separating length and content
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(const string& data) {
        vector<string> result;
        size_t i = 0, n = data.size();

        while (i < n) {
            // read length
            size_t j = i;
            while (j < n && data[j] != '/') ++j;
            // j now points to delimiter; substring [i, j) is the length
            size_t len = 0;
            // manual conversion to avoid stoi overhead and handle large numbers
            for (size_t k = i; k < j; ++k) {
                len = len * 10 + (data[k] - '0');
            }
            // move past delimiter
            i = j + 1;
            // extract the string of length 'len'
            result.emplace_back(data.substr(i, len));
            i += len; // advance to next encoded block
        }
        return result;
    }
};
