/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a special separator (e.g., ‘#’).
 * During decoding we read the length up to the separator, then take exactly that many characters as the original string. This works for any possible characters inside the strings because the separator is read **after** the length, not searched inside the string.
 *
 * --- Approach ---
 * 1. **Encode**
 * * Iterate over the input vector `strs`.
 * * For each string `s`, append `to_string(s.size())`, then a delimiter `'#'`, then `s` itself to the result string.
 * * Return the concatenated result.
 * 
 * 2. **Decode**
 * * Scan the encoded string `s` from left to right.
 * * For each token:
 * a. Find the position of the next delimiter `'#'`.
 * b. Convert the substring before the delimiter to an integer `len`.
 * c. The original string starts right after the delimiter and spans `len` characters.
 * d. Append that substring to the answer vector and move the cursor past it.
 * * Continue until the whole encoded string is processed.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters in all strings combined (each character is visited a constant number of times).
 * Space Complexity: O(N) for the encoded string and the vector returned by decode (output space).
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
        encoded.reserve( (size_t) accumulate(strs.begin(), strs.end(), 0LL,
                                            [](long long sum, const string& s){ return sum + s.size(); })
                         + strs.size()*5 ); // rough reserve
        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '#';
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> decoded;
        size_t i = 0, n = s.size();
        while (i < n) {
            // find delimiter '#'
            size_t delim = s.find('#', i);
            // safety check (should never happen for valid input)
            if (delim == string::npos) break;
            // length of the next string
            size_t len = stoull(s.substr(i, delim - i));
            // extract the string
            size_t start = delim + 1;
            decoded.emplace_back(s.substr(start, len));
            // move cursor forward
            i = start + len;
        }
        return decoded;
    }
};
