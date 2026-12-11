/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing its length and a special separator (e.g., ‘/’). The separator never appears inside the length field, so during decoding we can read the length, jump over the separator, and extract exactly that many characters for the original string. This works for any characters, including empty strings.
 *
 * --- Approach ---
 * 1. **Encode**
 * - Iterate over the input vector `strs`.
 * - For each string `s`, append `to_string(s.size())`, then a delimiter `'/'`, then the string itself to the result.
 * - The concatenated result is the encoded single string.
 * 
 * 2. **Decode**
 * - Scan the encoded string from left to right.
 * - Locate the next delimiter `'/'`; the substring before it is the length `len`.
 * - Convert `len` to an integer (`size_t`).
 * - The next `len` characters form the original string; push it into the answer vector.
 * - Move the cursor past those `len` characters and repeat until the end of the encoded string.
 * 
 * 3. **Correctness Guarantees**
 * - The delimiter separates the length from the payload, never colliding with the numeric length field.
 * - Length `0` correctly encodes empty strings.
 * - Using `size_t` (or `unsigned long long`) avoids overflow for any realistic input size.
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
        encoded.reserve(strs.size() * 10); // small reservation, grows as needed
        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';          // delimiter separating length and content
            encoded += s;
        }
        return encoded;
    }

    // Decode a single string back to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> result;
        size_t i = 0;
        const size_t n = s.size();

        while (i < n) {
            // Find the delimiter that ends the length field
            size_t slashPos = s.find('/', i);
            // If delimiter not found, the input is malformed; break safely
            if (slashPos == string::npos) break;

            // Extract length substring and convert to integer
            size_t len = 0;
            // manual conversion avoids extra string allocation
            for (size_t j = i; j < slashPos; ++j) {
                len = len * 10 + (s[j] - '0');
            }

            // Move cursor to the start of the actual string content
            i = slashPos + 1;
            // Extract the original string of length 'len'
            result.emplace_back(s.substr(i, len));
            // Advance cursor past the extracted string
            i += len;
        }
        return result;
    }
};
