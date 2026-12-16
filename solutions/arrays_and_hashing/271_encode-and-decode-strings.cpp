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
 * During decoding we read the length, skip the separator, and extract exactly that many characters – this works for any possible characters inside the original strings, including the separator itself.
 *
 * --- Approach ---
 * 1. **Encode**
 * * Initialise an empty `result` string.
 * * For every string `s` in the input vector:
 * * Append `to_string(s.size())`, then a single separator `'/'`, then the string `s` itself.
 * * Return the concatenated `result`.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * For each token:
 * * Read characters until the separator `'/'` – this substring is the decimal length `len`.
 * * Convert `len` to an integer.
 * * Take the next `len` characters as the original string and push it into the answer vector.
 * * Move the cursor past those `len` characters and repeat until the end of the encoded string.
 * 
 * Both steps run in linear time with respect to the total number of characters.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (including the added length fields).
 * Space Complexity: O(N) for the output of encode and for the vector returned by decode (the algorithm itself uses only O(1) auxiliary space).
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
        encoded.reserve(strs.size() * 10); // rough reservation
        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';          // separator that never appears in the length field
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> result;
        size_t i = 0, n = s.size();
        while (i < n) {
            // find separator '/'
            size_t slashPos = s.find('/', i);
            // safety check (should never happen for valid input)
            if (slashPos == string::npos) break;
            // length of the next string
            size_t len = stoull(s.substr(i, slashPos - i));
            // extract the string of that length
            size_t start = slashPos + 1;
            result.emplace_back(s.substr(start, len));
            // move cursor forward
            i = start + len;
        }
        return result;
    }
};
