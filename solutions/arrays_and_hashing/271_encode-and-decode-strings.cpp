/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a delimiter that never appears in the length itself. During decoding we read the length, skip the delimiter, and extract exactly that many characters – this works for any possible characters inside the original strings.
 *
 * --- Approach ---
 * 1. **Encoding**
 * * For every string `s` in the input vector, append `to_string(s.size())`, a special delimiter `'/'`, and then `s` itself to the result string.
 * * The delimiter is chosen because it never occurs inside the numeric length representation.
 * 
 * 2. **Decoding**
 * * Scan the encoded string from left to right.
 * * Locate the next delimiter `'/'` to obtain the substring that represents the length. Convert it to an integer `len`.
 * * The next `len` characters after the delimiter form the original string – copy them to the output vector.
 * * Move the cursor past those `len` characters and repeat until the whole encoded string is processed.
 * 
 * 3. **Edge Cases**
 * * Empty input vector → encoded string is empty, decoding returns an empty vector.
 * * Empty strings inside the vector → length `0` is encoded as `"0/"` and correctly decoded.
 * * Very long strings → use `size_t`/`stoul` to avoid overflow; total work is linear in the total number of characters.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (both encoding and decoding scan each character once).
 * Space Complexity: O(N) for the output (encoded string or decoded vector). No extra auxiliary structures beyond a few indices.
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
        encoded.reserve( // optional reservation to reduce reallocations
            accumulate(strs.begin(), strs.end(), 0ULL,
                       [](size_t sum, const string& s) { return sum + s.size() + 20; }));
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
        while (i < s.size()) {
            // Find delimiter that ends the length field
            size_t slashPos = s.find('/', i);
            // Defensive check – malformed input would break the loop
            if (slashPos == string::npos) break;

            // Extract length
            size_t len = stoul(s.substr(i, slashPos - i));
            i = slashPos + 1;               // move past delimiter

            // Extract the original string of length 'len'
            result.emplace_back(s.substr(i, len));
            i += len;                       // advance to the start of next encoded block
        }
        return result;
    }
};
