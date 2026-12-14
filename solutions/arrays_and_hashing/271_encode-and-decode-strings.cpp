/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a special separator. The separator never appears inside the length representation, so during decoding we can read the length, skip the separator, and extract exactly that many characters. This makes the process linear in the total number of characters and works for any possible string content (including empty strings and strings that contain the separator).
 *
 * --- Approach ---
 * 1. **Encoding**
 * * Iterate over the input vector `strs`.
 * * For each string `s`, append `to_string(s.size())`, then a delimiter (choose `'#'`), then `s` itself to the result string.
 * * Return the concatenated result.
 * 
 * 2. **Decoding**
 * * Scan the encoded string `s` from left to right.
 * * For each token, read characters until the delimiter `'#'` is found – this substring is the length `len`.
 * * Convert `len` to an integer, then take the next `len` characters as the original string and push it into the answer vector.
 * * Move the cursor past the extracted part and repeat until the end of `s`.
 * 
 * 3. **Correctness Guarantees**
 * * The delimiter is placed **after** the length, never inside it, so the parser can always locate the boundary.
 * * Length is stored as decimal digits, which are never `'#'`, guaranteeing an unambiguous split.
 * * Empty strings are encoded as `"0#"` and decoded correctly.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (including the extra characters for lengths and delimiters).
 * Space Complexity: O(N) for the encoded string and the vector produced by decoding (output space does not count as extra auxiliary space).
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
    // Encode a list of strings to a single string.
    string encode(const vector<string>& strs) {
        string encoded;
        encoded.reserve(strs.size() * 10); // rough reservation
        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '#';          // delimiter
            encoded += s;
        }
        return encoded;
    }

    // Decode a single string to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> result;
        size_t i = 0;
        const size_t n = s.size();

        while (i < n) {
            // find delimiter '#'
            size_t delimPos = s.find('#', i);
            // delimiter must exist in a valid encoding
            if (delimPos == string::npos) break; // malformed input, stop

            // extract length
            size_t len = 0;
            // manual conversion to avoid overflow issues with very large lengths
            for (size_t j = i; j < delimPos; ++j) {
                len = len * 10 + (s[j] - '0');
            }

            // move cursor to the start of the actual string
            i = delimPos + 1;
            // extract the string of length 'len'
            string cur = s.substr(i, len);
            result.push_back(std::move(cur));

            // advance cursor past the extracted string
            i += len;
        }
        return result;
    }
};
