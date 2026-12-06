/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string with its length followed by a unique separator (e.g., ‘/’). Knowing the length lets us extract the original string unambiguously, even if the string itself contains the separator.
 *
 * --- Approach ---
 * 1. **Encode**
 * - Iterate over the input vector.
 * - For each string `s`, append `to_string(s.size())`, then a separator `'/'`, then `s` itself to the result string.
 * - The concatenation of all such blocks forms the encoded representation.
 * 
 * 2. **Decode**
 * - Scan the encoded string from left to right.
 * - Locate the next separator `'/'` to read the length prefix.
 * - Convert the length substring to an integer `len`.
 * - The next `len` characters form the original string; push it into the answer vector.
 * - Move the cursor past the extracted string and repeat until the end of the encoded string.
 * 
 * Both operations run in linear time relative to the total number of characters.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (including length prefixes).
 * Space Complexity: O(N) for the encoded string and the decoded vector (output space).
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
            // find separator '/'
            size_t slashPos = s.find('/', i);
            // length substring is [i, slashPos)
            size_t len = stoull(s.substr(i, slashPos - i));
            i = slashPos + 1;                     // move past '/'
            result.emplace_back(s.substr(i, len));
            i += len;                             // skip the extracted string
        }
        return result;
    }
};
