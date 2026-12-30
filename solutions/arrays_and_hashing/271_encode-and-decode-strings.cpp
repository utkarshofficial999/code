/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string with its length followed by a delimiter that never appears in the length itself.
 * During decoding we read the length, skip the delimiter, and extract exactly that many characters – this works even if the original strings contain any characters (including the delimiter).
 *
 * --- Approach ---
 * 1. **Encoding**
 * * For every string `s` in the input vector, append `to_string(s.size())`, a special separator (e.g., '`/`'), and then `s` itself to the result string.
 * * The separator is safe because the length is represented only by digits, never the separator.
 * 
 * 2. **Decoding**
 * * Scan the encoded string from left to right.
 * * Locate the next separator '`/`' – the substring before it is the length `len`.
 * * Convert `len` to an integer (`stoll` to avoid overflow).
 * * The next `len` characters form the original string; push it into the answer vector.
 * * Move the cursor past those `len` characters and repeat until the whole encoded string is processed.
 * 
 * 3. **Edge Cases**
 * * Empty input list → encode returns an empty string; decode of an empty string returns an empty vector.
 * * Empty strings inside the list are handled naturally because their length is `0`.
 * * Very long strings are supported because we use `size_t`/`long long` for lengths and never copy more than necessary.
 *
 * --- Complexity ---
 * Time Complexity:  O(total_characters) – each character of the original data is visited a constant number of times during encoding and decoding.
 * Space Complexity: O(total_characters) – the encoded string stores all characters plus a small overhead for the length fields.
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
        encoded.reserve( // reserve a reasonable amount to avoid many reallocations
            accumulate(strs.begin(), strs.end(), 0LL,
                       [](long long sum, const string& s) { return sum + s.size() + 20; })
        );

        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';               // delimiter between length and content
            encoded += s;
        }
        return encoded;
    }

    // Decode a single string back to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> decoded;
        size_t i = 0, n = s.size();

        while (i < n) {
            // find the delimiter that ends the length field
            size_t delim = s.find('/', i);
            // length field must exist; if not, the input is malformed (LeetCode guarantees well‑formed)
            long long len = stoll(s.substr(i, delim - i));
            i = delim + 1;                // position of the first character of the actual string
            decoded.emplace_back(s.substr(i, static_cast<size_t>(len)));
            i += static_cast<size_t>(len); // move to the start of the next length field
        }
        return decoded;
    }
};
