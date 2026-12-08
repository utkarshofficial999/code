/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a delimiter that never appears in the length itself. During decoding we read the length, skip the delimiter, and extract exactly that many characters – this works for any possible characters inside the original strings, including empty strings.
 *
 * --- Approach ---
 * 1. **Encoding**
 * * Iterate over the input vector `strs`.
 * * For each string `s`, append `to_string(s.size())`, then a special delimiter (e.g., `'#'`), then the string itself to the result.
 * * The delimiter is chosen because it never occurs in the numeric length representation, guaranteeing an unambiguous split.
 * 
 * 2. **Decoding**
 * * Scan the encoded string `s` from left to right.
 * * Read characters until the delimiter `'#'` is found – this substring is the length `len`.
 * * Convert `len` to an integer, then take the next `len` characters as the original string.
 * * Advance the pointer past the extracted string and repeat until the whole encoded string is processed.
 * 
 * 3. **Edge Cases**
 * * Empty input vector → returns an empty string.
 * * Empty strings inside the vector → encoded as `"0#"` and correctly decoded back to `""`.
 * * Strings containing any characters (including `'#'`) are safe because the delimiter separates the length from the payload, not the payload itself.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (both encoding and decoding scan each character once).
 * Space Complexity: O(N) for the encoded string and the vector produced by decoding (output space).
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
            encoded += '#';               // delimiter between length and string
            encoded += s;                 // the actual string (may be empty)
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> result;
        size_t i = 0, n = s.size();

        while (i < n) {
            // find delimiter '#'
            size_t delimPos = s.find('#', i);
            // delimiter must exist in a valid encoding
            if (delimPos == string::npos) break; // malformed input, stop

            // length substring [i, delimPos)
            size_t len = 0;
            // manual conversion to avoid extra overhead
            for (size_t j = i; j < delimPos; ++j) {
                len = len * 10 + (s[j] - '0');
            }

            // extract the string of length 'len' after the delimiter
            size_t start = delimPos + 1;
            string cur = s.substr(start, len);
            result.push_back(std::move(cur));

            // move i to the start of the next encoded block
            i = start + len;
        }
        return result;
    }
};
