/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing its length and a separator that never appears in the length representation. During decoding we read the length, skip the separator and extract exactly that many characters. This makes the process deterministic for any possible characters inside the original strings.
 *
 * --- Approach ---
 * 1. **Encoding**
 * * Iterate over the input vector `strs`.
 * * For each string `s`, append `to_string(s.size())`, a special separator (e.g., `'#'`), and then `s` itself to the result string.
 * * The separator is chosen because it never occurs in the decimal representation of the length, guaranteeing an unambiguous split.
 * 
 * 2. **Decoding**
 * * Scan the encoded string from left to right.
 * * For each segment, read characters until the separator `'#'` is found – this substring is the length `len`.
 * * Convert `len` to an integer, then take the next `len` characters as the original string and push it into the answer vector.
 * * Move the cursor past the extracted string and repeat until the whole encoded string is processed.
 * 
 * 3. **Edge Cases**
 * * Empty input vector → encode returns an empty string, decode returns an empty vector.
 * * Strings may be empty, contain digits, the separator character, or any other ASCII/Unicode symbol – the length‑prefix scheme handles all of them.
 *
 * --- Complexity ---
 * Time Complexity:  O(total length of all strings) for both encode and decode.
 * Space Complexity: O(total length of all strings) for the encoded string and the resulting vector.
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
            encoded += '#';               // separator
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> result;
        size_t i = 0, n = s.size();

        while (i < n) {
            // find separator '#'
            size_t sep = s.find('#', i);
            // separator must exist in a valid encoding
            if (sep == string::npos) break; // malformed input, but we stop gracefully

            // length substring [i, sep)
            size_t len = 0;
            for (size_t j = i; j < sep; ++j) {
                len = len * 10 + (s[j] - '0');
            }

            // extract the string of length 'len' after the separator
            size_t start = sep + 1;
            string cur = s.substr(start, len);
            result.push_back(std::move(cur));

            // move i to the beginning of the next encoded block
            i = start + len;
        }
        return result;
    }
};
