/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a separator that cannot appear in the length itself.
 * During decoding we read the length, skip the separator, and extract exactly that many characters – this works for any possible characters inside the original strings, including the separator.
 *
 * --- Approach ---
 * 1. **Encoding**
 * * For every string `str` in the input vector, append `str.length()` converted to a decimal string, then a special delimiter (e.g., '`/`'), then the string itself.
 * * Concatenate all such blocks into one big string and return it.
 * 
 * 2. **Decoding**
 * * Scan the encoded string from left to right.
 * * Locate the next delimiter '`/`' – the characters before it represent the length `len`.
 * * Convert `len` to an integer, move past the delimiter, take the next `len` characters as one original string, and store it.
 * * Continue until the whole encoded string is processed.
 * 
 * 3. **Edge Cases**
 * * Empty input vector → returns an empty string.
 * * Strings that are empty (`""`) → encoded as `"0/"` and correctly decoded back to `""`.
 * * Very long strings – we use `size_t`/`stoull` to avoid overflow.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (each character is visited a constant number of times during encode and decode).
 * Space Complexity: O(N) for the output string and the vector produced by decoding.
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
        encoded.reserve( (size_t)accumulate(strs.begin(), strs.end(), 0ULL,
                                            [](unsigned long long sum, const string& s){ return sum + s.size(); })
                         + strs.size()*5 ); // rough reserve

        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';               // delimiter that never appears in the length part
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> result;
        size_t i = 0, n = s.size();

        while (i < n) {
            // find delimiter '/'
            size_t slashPos = s.find('/', i);
            // It must exist in a valid encoding
            if (slashPos == string::npos) break; // malformed input, but we stop gracefully

            // length of the next string
            unsigned long long len = 0;
            // manual conversion to avoid overflow and extra allocations
            for (size_t p = i; p < slashPos; ++p) {
                len = len * 10 + (s[p] - '0');
            }

            i = slashPos + 1; // move past '/'

            // extract the string of length 'len'
            result.emplace_back(s.substr(i, static_cast<size_t>(len)));
            i += static_cast<size_t>(len);
        }
        return result;
    }
};
