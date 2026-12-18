/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a delimiter that never appears in the length representation (e.g., ‘/’). While decoding, read the length up to the delimiter, then extract exactly that many characters. This makes the process linear and works for any possible characters inside the original strings, including empty strings.
 *
 * --- Approach ---
 * 1. **Encode**
 * * Iterate over the input vector `strs`.
 * * For each string `s`, append `to_string(s.size())`, then a single delimiter `'/'`, then the string itself to the result.
 * * The concatenated result is the encoded single string.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * Locate the next delimiter `'/'`; the substring before it is the decimal length `len`.
 * * Convert `len` to an integer (`size_t`).
 * * The next `len` characters after the delimiter form the original string – push it into the answer vector.
 * * Move the cursor past the extracted part and repeat until the whole encoded string is processed.
 * 
 * 3. **Edge Cases**
 * * Empty input list → encoded string is empty.
 * * Empty strings inside the list → encoded as `"0/"`, correctly decoded back to `""`.
 * * All characters (including `'/'`) are allowed inside the original strings because the delimiter is read **after** the length, so the parser knows exactly where the string ends.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (both encoding and decoding scan each character once).
 * Space Complexity: O(N) for the output (encoded string or decoded vector). No extra auxiliary structures beyond a few indices.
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
        encoded.reserve( // optional reservation to avoid many reallocations
            accumulate(strs.begin(), strs.end(), 0ULL,
                       [](size_t sum, const string& s) { return sum + s.size() + 20; }));
        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> result;
        size_t i = 0;
        while (i < s.size()) {
            // find delimiter '/'
            size_t delim = s.find('/', i);
            // length substring is [i, delim)
            size_t len = stoul(s.substr(i, delim - i));
            // actual string starts after delimiter
            size_t start = delim + 1;
            result.emplace_back(s.substr(start, len));
            i = start + len;
        }
        return result;
    }
};
