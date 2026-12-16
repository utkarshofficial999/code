/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a non‑numeric separator.
 * During decoding we can read the length, skip the separator and extract exactly that many characters – no character of the original strings can be mistaken for a delimiter.
 *
 * --- Approach ---
 * 1. **Encode**
 * * For every string `str` in the input vector:
 * – Append `to_string(str.size())` (its length).
 * – Append a special separator character, e.g. `'/'`.
 * – Append the string itself.
 * * Concatenate all parts into one big string and return it.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * Locate the next separator `'/'` to obtain the length substring.
 * * Convert that substring to an integer `len`.
 * * The next `len` characters form the original string – push it into the result vector.
 * * Move the cursor past the extracted part and repeat until the end of the encoded string.
 * 
 * 3. The separator `'/'` is safe because the length part consists only of digits, so the separator can never be confused with a digit of the length.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters in all strings combined (both encode and decode scan each character once).
 * Space Complexity: O(N) for the encoded string and the output vector (no extra auxiliary structures).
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
        encoded.reserve( (size_t)accumulate(strs.begin(), strs.end(), 0LL,
                                            [](long long sum, const string& s){ return sum + s.size(); })
                         + strs.size()*5 ); // rough reservation

        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';          // separator between length and content
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> result;
        size_t i = 0, n = s.size();

        while (i < n) {
            // find the separator that ends the length field
            size_t slashPos = s.find('/', i);
            // safety check (should never happen for a valid encoding)
            if (slashPos == string::npos) break;

            // extract length
            size_t len = stoull(s.substr(i, slashPos - i));

            // extract the actual string of length 'len'
            size_t start = slashPos + 1;
            result.emplace_back(s.substr(start, len));

            // move cursor forward
            i = start + len;
        }
        return result;
    }
};
