/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a special separator.
 * During decoding we can read the length, skip the separator, and extract exactly that many characters – this works for any possible characters inside the original strings.
 *
 * --- Approach ---
 * 1. **Encoding**
 * * Initialise an empty `result` string.
 * * For every string `str` in the input vector:
 * – Append `to_string(str.size())` (the length).
 * – Append a delimiter that never appears in the numeric length, e.g. `'/'`.
 * – Append the original string `str`.
 * * Return the concatenated `result`.
 * 
 * 2. **Decoding**
 * * Scan the encoded string from left to right.
 * * For each segment:
 * – Read characters until the delimiter `'/'` to obtain the length `len`.
 * – Convert the collected digits to an integer.
 * – Take the next `len` characters as one decoded string and push it into the answer vector.
 * – Move the cursor past those `len` characters and repeat until the end of the encoded string.
 * 
 * 3. The algorithm works for empty input, empty strings, and strings containing any characters (including the delimiter) because the delimiter separates the *length* from the data, not the data itself.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (each character is visited a constant number of times).
 * Space Complexity: O(N) for the output string in encode and for the vector of strings in decode.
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
        encoded.reserve( (size_t)accumulate(strs.begin(), strs.end(), 0LL,
                                           [](long long sum, const string& s){ return sum + s.size(); })
                         + strs.size() * 5 ); // rough reservation

        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';          // delimiter between length and string
            encoded += s;
        }
        return encoded;
    }

    // Decode a single string to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> decoded;
        size_t i = 0, n = s.size();

        while (i < n) {
            // read length
            size_t j = i;
            while (j < n && s[j] != '/') ++j;
            // j now points to the delimiter
            long long len = 0;
            for (size_t k = i; k < j; ++k) {
                len = len * 10 + (s[k] - '0');
            }
            i = j + 1; // skip delimiter

            // extract the string of length 'len'
            decoded.emplace_back(s.substr(i, (size_t)len));
            i += (size_t)len;
        }
        return decoded;
    }
};
