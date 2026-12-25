/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each original string by prefixing it with its length and a special separator (e.g., ‘/’).
 * During decoding we can read the length, skip the separator, and extract exactly that many characters – this works for any possible characters inside the original strings, including the separator itself.
 *
 * --- Approach ---
 * 1. **Encode**
 * * Iterate over the input vector `strs`.
 * * For each string `s`, append `to_string(s.size())`, then a delimiter `'/'`, then `s` itself to the result string.
 * * The delimiter is guaranteed to appear **after** the length, so the length can be parsed unambiguously.
 * 
 * 2. **Decode**
 * * Scan the encoded string `s` from left to right.
 * * For each token, read characters until the delimiter `'/'` to obtain the length `len`.
 * * Convert `len` to an integer, then take the next `len` characters as the original string and push it into the answer vector.
 * * Move the cursor past the extracted substring and repeat until the whole encoded string is consumed.
 * 
 * 3. The algorithm works for empty strings (`len = 0`) and for strings containing any characters, because the delimiter is never part of the length field.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters in all strings combined (each character is visited a constant number of times).
 * Space Complexity: O(N) for the output of encode and for the vector returned by decode (the algorithm uses only a few extra variables besides the required output).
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
        // Reserve approximate size to avoid many reallocations
        size_t total = 0;
        for (const auto& s : strs) total += s.size() + 10; // extra for length and delimiter
        encoded.reserve(total);

        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';          // delimiter separating length and content
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> result;
        size_t i = 0;
        const size_t n = s.size();

        while (i < n) {
            // Find delimiter to extract length
            size_t slashPos = s.find('/', i);
            // Defensive check – should never happen for a valid encoding
            if (slashPos == string::npos) break;

            // Parse length
            size_t len = 0;
            // manual conversion avoids extra string allocation
            for (size_t j = i; j < slashPos; ++j) {
                len = len * 10 + (s[j] - '0');
            }

            // Extract the original string
            size_t start = slashPos + 1;
            result.emplace_back(s.substr(start, len));

            // Move cursor to the next encoded segment
            i = start + len;
        }
        return result;
    }
};
