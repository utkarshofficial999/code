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
 * During decoding we read the length, skip the separator, and extract exactly that many characters – this works for any possible characters inside the original strings.
 *
 * --- Approach ---
 * 1. **Encoding**
 * * For every string `str` in the input vector, append `len(str)` (as decimal), a delimiter `'/'`, and then `str` itself to the result string.
 * * The delimiter is safe because the length part contains only digits, never `'/'`.
 * 
 * 2. **Decoding**
 * * Scan the encoded string from left to right.
 * * Locate the next delimiter `'/'`; the substring before it is the length `L`.
 * * Convert `L` to an integer (`long long` to avoid overflow).
 * * The next `L` characters form the original string – push it into the answer vector.
 * * Move the cursor past those `L` characters and repeat until the end of the encoded string.
 * 
 * 3. **Edge Cases**
 * * Empty input vector → encoded string is empty, decoding returns an empty vector.
 * * Empty strings inside the vector are encoded as `"0/"` and decoded correctly.
 * * All characters (including `'/'`) are allowed inside the original strings because we rely on the length prefix, not on escaping the delimiter.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (each character is visited a constant number of times).
 * Space Complexity: O(N) for the encoded string and the decoded vector (output size).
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
                         + strs.size()*5 ); // rough reserve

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
        size_t i = 0, n = s.size();

        while (i < n) {
            // find delimiter '/'
            size_t slashPos = s.find('/', i);
            // safety check (should never happen for a valid encoding)
            if (slashPos == string::npos) break;

            // length of the next string
            long long len = stoll(s.substr(i, slashPos - i));
            i = slashPos + 1; // move past '/'

            // extract the string of length 'len'
            result.emplace_back(s.substr(i, (size_t)len));
            i += (size_t)len;
        }
        return result;
    }
};
