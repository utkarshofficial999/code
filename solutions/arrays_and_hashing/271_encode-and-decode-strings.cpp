/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a special separator (e.g., ‘/’).
 * During decoding we read the length, skip the separator, and extract exactly that many characters – this works for any possible characters inside the original strings.
 *
 * --- Approach ---
 * 1. **Encode**
 * * Iterate over the input vector `strs`.
 * * For each string `s` append `to_string(s.size())`, then a delimiter `'/'`, then `s` itself to the result string.
 * * The delimiter is guaranteed not to be part of the length representation, so the format is unambiguous.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * Locate the next delimiter `'/'` to obtain the length of the next original string.
 * * Convert the length substring to an integer `len`.
 * * The original string occupies the next `len` characters; extract it and push it into the answer vector.
 * * Move the cursor past the extracted part and repeat until the whole encoded string is processed.
 * 
 * 3. The algorithm works for empty input, empty strings, and strings containing any characters (including the delimiter) because the delimiter only separates the length field, not the payload.
 *
 * --- Complexity ---
 * Time Complexity:  O(total_chars) – each character of the input appears a constant number of times in encoding/decoding.
 * Space Complexity: O(total_chars) – the encoded string and the output vector together store all characters.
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
        encoded.reserve(strs.size() * 10); // rough reservation
        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';          // delimiter between length and content
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> result;
        size_t i = 0, n = s.size();
        while (i < n) {
            // find delimiter that ends the length field
            size_t slashPos = s.find('/', i);
            // safety check (should never happen for a valid encoding)
            if (slashPos == string::npos) break;

            // parse length
            size_t len = 0;
            for (size_t j = i; j < slashPos; ++j) {
                len = len * 10 + (s[j] - '0');
            }

            // extract the original string
            size_t start = slashPos + 1;
            result.emplace_back(s.substr(start, len));

            // move cursor to the start of the next length field
            i = start + len;
        }
        return result;
    }
};
