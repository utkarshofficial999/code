/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a separator that can never appear in the length representation (e.g., ‘/’). During decoding we read the length, skip the separator, and extract exactly that many characters – this works for any possible characters inside the original strings, including empty strings.
 *
 * --- Approach ---
 * 1. **Encode**
 * * Initialise an empty `std::string ans`.
 * * For every string `str` in the input vector:
 * – Append `std::to_string(str.size())`, then a single separator `'/'`, then the string itself.
 * * Return the concatenated result.
 * 
 * 2. **Decode**
 * * Initialise an empty `std::vector<std::string> res` and an index `i = 0`.
 * * While `i` is less than the encoded string length:
 * – Find the next separator `'/'` starting from `i`. The substring `[i, pos)` is the length of the next original string.
 * – Convert that substring to an integer `len`.
 * – The original string starts at `pos + 1` and spans `len` characters. Extract it and push into `res`.
 * – Move `i` to `pos + 1 + len` and repeat.
 * * Return `res`.
 * 
 * 3. The separator `'/'` is safe because the length part consists only of digits, never the separator.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (both encoding and decoding scan each character once).
 * Space Complexity: O(N) for the output string / vector (aside from the input).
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
                         + strs.size()*5 ); // rough reservation
        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';          // separator
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> decoded;
        size_t i = 0, n = s.size();
        while (i < n) {
            // locate separator
            size_t sep = s.find('/', i);
            // length substring is [i, sep)
            int len = stoi(s.substr(i, sep - i));
            // extract the actual string
            string cur = s.substr(sep + 1, len);
            decoded.push_back(std::move(cur));
            i = sep + 1 + len;
        }
        return decoded;
    }
};
