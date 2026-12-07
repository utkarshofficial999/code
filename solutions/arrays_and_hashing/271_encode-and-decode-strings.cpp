/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a special separator that never appears in the numeric length. During decoding we can read the length, skip the separator, and extract exactly that many characters – this works for any possible characters inside the original strings, including empty strings.
 *
 * --- Approach ---
 * 1. **Encoding**
 * * Iterate over the input vector `strs`.
 * * For each string `t`, append `to_string(t.size())`, then a delimiter (choose `'#'`), then `t` itself to the result string.
 * * The delimiter is safe because it never occurs inside the decimal representation of the length.
 * 
 * 2. **Decoding**
 * * Scan the encoded string `s` from left to right.
 * * Read characters until the delimiter `'#'` – this substring is the length `len`.
 * * Convert `len` to an integer, then take the next `len` characters as the original string and push it into the answer vector.
 * * Move the cursor past the extracted part and repeat until the whole encoded string is processed.
 * 
 * 3. **Edge Cases**
 * * Empty input vector → encoded string is empty, decoding an empty string yields an empty vector.
 * * Empty strings inside the vector are handled because their length is `0` (encoded as `"0#"`).
 * * All possible characters (including `'#'`) are allowed inside the original strings because we never rely on the delimiter inside the string body – we only look for the delimiter after the length field.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (each character is visited a constant number of times during encode and decode).
 * Space Complexity: O(N) for the output string and the decoded vector (no extra auxiliary structures beyond the result).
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
                         + strs.size()*5 ); // rough reservation

        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '#';               // delimiter after length
            encoded += s;                 // actual string (may be empty)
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
            // safety: delimPos must exist (input is guaranteed to be produced by encode)
            size_t len = stoull(s.substr(i, delimPos - i));
            i = delimPos + 1; // move past '#'
            result.emplace_back(s.substr(i, len));
            i += len; // move to start of next length field
        }
        return result;
    }
};
