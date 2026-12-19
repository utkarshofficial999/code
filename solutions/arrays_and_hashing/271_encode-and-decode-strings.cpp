/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing its length followed by a unique separator (e.g., ‘/’). Knowing the length lets us extract the original string without any ambiguity, even if the string itself contains the separator.
 *
 * --- Approach ---
 * 1. **Encode**
 * - Iterate over the input vector.
 * - For each string `s`, append `to_string(s.size())`, then a separator `'/'`, then the string itself to the result.
 * - The concatenated result is the encoded single string.
 * 
 * 2. **Decode**
 * - Scan the encoded string from left to right.
 * - Locate the next separator `'/'`; the substring before it is the length `len`.
 * - Convert `len` to an integer (`unsigned long long`).
 * - The next `len` characters form the original string; add it to the output vector.
 * - Move the cursor past those `len` characters and repeat until the end of the encoded string.
 * 
 * 3. **Edge Cases**
 * - Empty input vector → returns an empty string.
 * - Empty encoded string → returns an empty vector.
 * - Strings may be empty; they are encoded as `"0/"`.
 * - Lengths can be larger than 2³¹; we use `unsigned long long` to avoid overflow.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (each character is visited a constant number of times during encode and decode).
 * Space Complexity: O(N) for the output of both functions (the encoded string or the decoded vector).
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
                         + strs.size() * 5 ); // rough reservation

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
        const size_t n = s.size();

        while (i < n) {
            // find the separator that ends the length field
            size_t slashPos = s.find('/', i);
            if (slashPos == string::npos) break; // malformed input, stop

            // parse length
            unsigned long long len = 0;
            // manual conversion avoids extra substr allocation
            for (size_t p = i; p < slashPos; ++p) {
                len = len * 10 + (s[p] - '0');
            }

            i = slashPos + 1; // start of the actual string
            // extract the string of length 'len'
            result.emplace_back(s.substr(i, static_cast<size_t>(len)));
            i += static_cast<size_t>(len);
        }
        return result;
    }
};
