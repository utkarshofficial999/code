/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string as **`<length>#<string>`** and concatenate them.
 * During decoding we read the length up to the separator `#`, then extract exactly that many characters – this works for any possible characters inside the original strings.
 *
 * --- Approach ---
 * 1. **Encode**
 * * Iterate over the input vector `strs`.
 * * For each string `w` append `to_string(w.size())`, a special separator `'#'`, and the string itself to the result.
 * * The separator is a single character that never appears in the numeric length, so parsing is unambiguous.
 * 
 * 2. **Decode**
 * * Scan the encoded string `s` from left to right.
 * * For each token:
 * a. Read characters until `'#'` – this substring is the length `len`.
 * b. Convert `len` to an integer (`size_t`).
 * c. Take the next `len` characters as the original string and push it into the answer vector.
 * d. Move the cursor past the extracted part and repeat until the end of `s`.
 * 
 * 3. Use `size_t` (or `uint64_t`) for lengths to avoid overflow on very long strings.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters in all strings combined (each character is processed a constant number of times).
 * Space Complexity: O(N) for the encoded string (and O(N) for the decoded vector, which is required output).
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
        for (const string& w : strs) {
            encoded += to_string(w.size());
            encoded += '#';               // separator between length and content
            encoded += w;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> decoded;
        size_t i = 0, n = s.size();
        while (i < n) {
            // find separator '#'
            size_t sep = s.find('#', i);
            // safety check (should never happen for valid input)
            if (sep == string::npos) break;
            // length substring
            size_t len = stoull(s.substr(i, sep - i));
            i = sep + 1; // move past '#'
            decoded.emplace_back(s.substr(i, len));
            i += len;    // move to start of next length field
        }
        return decoded;
    }
};
