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
 * During decoding we can read the length, skip the separator, and extract exactly that many characters – this works for any possible characters inside the original strings (including the separator itself).
 *
 * --- Approach ---
 * 1. **Encoding**
 * * Initialise an empty result string `enc`.
 * * For every string `s` in the input vector:
 * - Append `to_string(s.size())` (the length).
 * - Append a delimiter character that never appears in the length representation, e.g. `'/'`.
 * - Append the original string `s`.
 * * Return `enc`.
 * 
 * 2. **Decoding**
 * * Scan the encoded string from left to right.
 * * For each token:
 * - Find the position of the next delimiter `'/'`.
 * - Convert the substring before the delimiter to an integer `len`.
 * - The next `len` characters after the delimiter form the original string; push it to the answer vector.
 * - Move the scanning index past the extracted string and repeat until the end of the encoded string.
 * 
 * 3. **Edge Cases**
 * * Empty input vector → encoded string is empty, decoding returns an empty vector.
 * * Empty strings inside the vector are handled because their length is `0`.
 * * All characters (including `'/'`) are allowed inside the original strings because we rely on the length prefix, not on escaping the delimiter.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (each character is visited a constant number of times).
 * Space Complexity: O(N) for the encoded string and the decoded vector (output space).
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
            encoded += '/';               // delimiter between length and content
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> decoded;
        size_t i = 0;
        while (i < s.size()) {
            // locate delimiter that ends the length field
            size_t slashPos = s.find('/', i);
            // safety check (should never happen for a valid encoding)
            if (slashPos == string::npos) break;

            // extract length
            size_t len = stoull(s.substr(i, slashPos - i));

            // extract the actual string of length 'len'
            size_t start = slashPos + 1;
            decoded.emplace_back(s.substr(start, len));

            // move index to the start of the next token
            i = start + len;
        }
        return decoded;
    }
};
