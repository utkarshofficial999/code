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
 * During decoding we can read the length first, then exactly that many characters, guaranteeing an unambiguous reconstruction even when the original strings contain any possible characters.
 *
 * --- Approach ---
 * 1. **Encoding**
 * * Initialise an empty result string `enc`.
 * * For every string `s` in the input vector:
 * * Append `to_string(s.size())`, then a delimiter (choose `'/'` which never appears in the numeric length), then the string `s` itself.
 * * Return the concatenated `enc`.
 * 
 * 2. **Decoding**
 * * Scan the encoded string from left to right.
 * * For each token:
 * * Read characters until the delimiter `'/'` to obtain the length `len`.
 * * Convert `len` to an integer.
 * * Extract the next `len` characters as the original string and push it into the answer vector.
 * * Continue until the whole encoded string is consumed.
 * 
 * 3. **Correctness Guarantees**
 * * The delimiter separates the numeric length from the payload, so the payload may contain any character (including `'/'`).
 * * Length `0` correctly encodes empty strings (`"0/"`).
 * * An empty input vector yields an empty encoded string, and decoding an empty string yields an empty vector.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (each character is visited a constant number of times during encode and decode).
 * Space Complexity: O(N) for the encoded string and the output vector (no extra auxiliary structures beyond the output).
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
                         + strs.size()*5 ); // rough reserve

        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';          // delimiter between length and string
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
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
            i = j + 1; // move past '/'

            // extract the string of length 'len'
            decoded.emplace_back(s.substr(i, (size_t)len));
            i += (size_t)len;
        }
        return decoded;
    }
};
