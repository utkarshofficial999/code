/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing its length followed by a delimiter that never appears in the length representation (e.g., ‘/’). While decoding we read the length up to the delimiter, then extract exactly that many characters. This makes the process deterministic for any possible characters inside the original strings.
 *
 * --- Approach ---
 * 1. **Encode**
 * * Iterate over the input vector `strs`.
 * * For each string `s`, append `to_string(s.size()) + '/' + s` to the result string.
 * * Return the concatenated result.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * Locate the next ‘/’, convert the preceding substring to an integer `len`.
 * * The next `len` characters form the original string – push it into the answer vector.
 * * Move the cursor past those `len` characters and repeat until the end of the encoded string.
 * 
 * 3. Handle corner cases automatically:
 * * Empty input vector → empty encoded string.
 * * Empty strings inside the vector → encoded as `"0/"` and decoded correctly.
 *
 * --- Complexity ---
 * Time Complexity:  O(total_characters) – each character is visited a constant number of times during encoding and decoding.
 * Space Complexity: O(total_characters) – the encoded string and the output vector together store all characters of the original data.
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
        encoded.reserve( // optional reservation to avoid many reallocations
            accumulate(strs.begin(), strs.end(), 0ULL,
                       [](size_t sum, const string& s) { return sum + s.size() + 20; }));
        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';
            encoded += s;
        }
        return encoded;
    }

    // Decode a single string back to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> result;
        size_t i = 0, n = s.size();

        while (i < n) {
            // Find delimiter '/' that separates length and string.
            size_t slashPos = s.find('/', i);
            // Convert length substring to integer.
            size_t len = stoull(s.substr(i, slashPos - i));
            i = slashPos + 1;                     // move past '/'
            result.emplace_back(s.substr(i, len)); // extract original string
            i += len;                             // skip over extracted string
        }
        return result;
    }
};
