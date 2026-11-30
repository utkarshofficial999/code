/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a delimiter.
 * During decoding we read the length, skip the delimiter, and extract exactly that many characters – this works for any possible characters inside the original strings.
 *
 * --- Approach ---
 * 1. **Encode**
 * * Iterate over the input vector `strs`.
 * * For each string `s` append `to_string(s.size())`, a delimiter `':'`, and the string itself to the result.
 * * The delimiter is safe because the length tells us exactly where the next string starts, regardless of the characters inside `s`.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * Read characters until the delimiter `':'` to obtain the length `len`.
 * * Convert the collected digits to an integer.
 * * Take the next `len` characters as the original string, push it into the answer vector, and continue from the position after those characters.
 * 
 * Both functions run in linear time with respect to the total number of characters.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters in all strings combined (including the length prefixes).
 * Space Complexity: O(N) for the encoded string and the vector returned by decode (no extra auxiliary structures beyond the output).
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
            encoded += ':';          // delimiter
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(const string& data) {
        vector<string> result;
        size_t i = 0, n = data.size();

        while (i < n) {
            // read length
            size_t j = i;
            while (j < n && data[j] != ':') ++j;
            // j now points to ':'
            size_t len = 0;
            // convert substring [i, j) to integer
            for (size_t k = i; k < j; ++k) {
                len = len * 10 + (data[k] - '0');
            }
            i = j + 1; // skip ':'

            // extract the string of length len
            result.emplace_back(data.substr(i, len));
            i += len;
        }
        return result;
    }
};
