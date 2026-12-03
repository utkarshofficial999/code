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
 * During decoding we read the length, skip the separator, and extract exactly that many characters – this works even if the original strings contain any possible characters.
 *
 * --- Approach ---
 * 1. **Encoding**
 * * Initialise an empty `result` string.
 * * For every string `str` in the input vector:
 * – Append `to_string(str.size())` (its length).
 * – Append a delimiter that never appears in the length representation, e.g. `'/'`.
 * – Append the original string `str`.
 * * Return the concatenated `result`.
 * 
 * 2. **Decoding**
 * * Scan the encoded string from left to right.
 * * Locate the next delimiter `'/'`; the substring before it is the decimal length `len`.
 * * Convert `len` to an integer (`size_t`).
 * * The next `len` characters form the original string – push it into the answer vector.
 * * Move the cursor past the extracted string and repeat until the end of the encoded data.
 * 
 * 3. **Correctness Guarantees**
 * * The length prefix uniquely determines where each original string ends, so any character (including `'/'`) inside the original strings does not interfere.
 * * Handles empty strings (`len = 0`) and an empty input list naturally.
 *
 * --- Complexity ---
 * Time Complexity:  O(total_characters) – each character is visited a constant number of times during encoding and decoding.
 * Space Complexity: O(total_characters) – the encoded string and the output vector together store all characters once.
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
        encoded.reserve(strs.size() * 10); // rough reservation
        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';          // delimiter separating length and content
            encoded += s;
        }
        return encoded;
    }

    // Decode a single string back to a list of strings.
    vector<string> decode(const string& data) {
        vector<string> result;
        size_t i = 0, n = data.size();

        while (i < n) {
            // find delimiter that ends the length field
            size_t slashPos = data.find('/', i);
            // safety check (should never happen for valid input)
            if (slashPos == string::npos) break;

            // extract length
            size_t len = stoull(data.substr(i, slashPos - i));

            // move cursor to the start of the actual string
            i = slashPos + 1;

            // extract the string of length 'len'
            result.emplace_back(data.substr(i, len));

            // advance cursor past the extracted string
            i += len;
        }
        return result;
    }
};
