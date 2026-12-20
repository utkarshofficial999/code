/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a delimiter that never appears in the length itself.
 * During decoding we read the length, skip the delimiter, and extract exactly that many characters – this works for any possible characters inside the original strings, including empty strings.
 *
 * --- Approach ---
 * 1. **Encoding**
 * * Initialise an empty `result` string.
 * * For every string `str` in the input vector:
 * – Append `to_string(str.size())` (its length).
 * – Append a single special character `'/'` as a delimiter.
 * – Append the string `str` itself.
 * * Return the concatenated `result`.
 * 
 * 2. **Decoding**
 * * Iterate over the encoded string `s` with an index `i`.
 * * Locate the next `'/'` to obtain the length substring `lenStr`.
 * * Convert `lenStr` to an integer `len`.
 * * The original string starts at `i = slashPos + 1` and spans `len` characters.
 * * Extract this substring, push it into the answer vector, and move the index past the extracted part.
 * * Repeat until the whole encoded string is processed.
 * 
 * 3. **Correctness for Edge Cases**
 * * Empty input vector → encoded string is empty, decoding yields an empty vector.
 * * Empty strings inside the vector → encoded as `"0/"` and decoded back as `""`.
 * * Strings containing `'/'` or any other character are safe because the delimiter is read **after** the length, not searched inside the payload.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (each character is visited a constant number of times).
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
    string encode(vector<string>& strs) {
        string encoded;
        encoded.reserve( (size_t)accumulate(strs.begin(), strs.end(), 0LL,
                                            [](long long sum, const string& s){ return sum + s.size(); })
                         + strs.size()*5 ); // rough reservation

        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';          // delimiter between length and content
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(string s) {
        vector<string> decoded;
        size_t i = 0;
        while (i < s.size()) {
            // find delimiter '/'
            size_t slashPos = s.find('/', i);
            // length substring is [i, slashPos)
            int len = stoi(s.substr(i, slashPos - i));
            // content starts after the slash
            size_t start = slashPos + 1;
            decoded.emplace_back(s.substr(start, len));
            i = start + len; // move to next encoded block
        }
        return decoded;
    }
};
