/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a delimiter that never appears inside the length field. While decoding we can read the length, skip the delimiter, and extract exactly that many characters – guaranteeing a loss‑less round‑trip even when the original strings contain any possible characters.
 *
 * --- Approach ---
 * 1. **Encoding**
 * * For every string `str` in the input vector, append `to_string(str.size())`, a single delimiter `'/'`, and then the string itself to the result.
 * * The delimiter separates the length field from the actual data; the length tells us precisely where the next encoded block starts.
 * 
 * 2. **Decoding**
 * * Scan the encoded string from left to right.
 * * Locate the next `'/'` to obtain the length field, convert it to an integer (`size_t`).
 * * The following `len` characters form the original string – copy them into the output vector.
 * * Advance the cursor past the extracted string and repeat until the whole encoded string is consumed.
 * 
 * 3. **Edge Cases**
 * * Empty input vector → encoded string is empty.
 * * Empty encoded string → decoded vector is empty.
 * * Strings may contain any characters (including digits and `'/'`); they are never confused with the length delimiter because the delimiter appears **only** after the length field.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (both encoding and decoding scan each character once).
 * Space Complexity: O(N) for the output (encoded string or decoded vector). The algorithm uses only a few extra variables (O(1) auxiliary space).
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
        encoded.reserve( (size_t)accumulate(strs.begin(), strs.end(), (size_t)0,
                                            [](size_t sum, const string& s){ return sum + s.size(); })
                         + strs.size()*5 ); // rough reserve

        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';          // delimiter separating length and data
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
            // find delimiter '/'
            size_t delim = i;
            while (delim < n && s[delim] != '/') ++delim;
            // length substring is [i, delim)
            size_t len = 0;
            // manual conversion to avoid overflow and extra allocations
            for (size_t k = i; k < delim; ++k) {
                len = len * 10 + (s[k] - '0');
            }
            i = delim + 1; // skip delimiter

            // extract the original string of length 'len'
            result.emplace_back(s.substr(i, len));
            i += len;
        }
        return result;
    }
};
