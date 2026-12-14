/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing its length and a special separator (e.g., ‘/’). During decoding we read the length, skip the separator and extract exactly that many characters. Because the length tells us where a string ends, the original content can contain any character, including the separator itself.
 *
 * --- Approach ---
 * 1. **Encoding**
 * * Initialise an empty result string.
 * * For every string `s` in the input vector, append `to_string(s.size())`, then a delimiter `'/'`, then the string `s` itself.
 * * Return the concatenated result.
 * 
 * 2. **Decoding**
 * * Scan the encoded string from left to right.
 * * Locate the next delimiter `'/'`; the substring before it is the decimal representation of the next string’s length.
 * * Convert that length to an integer (`stoll` → `size_t`).
 * * The following `len` characters form the original string; push it into the answer vector.
 * * Move the cursor past the extracted part and repeat until the whole encoded string is processed.
 * * Return the reconstructed vector.
 * 
 * 3. **Edge Cases**
 * * Empty input vector → encode returns an empty string; decode of an empty string returns an empty vector.
 * * Strings may be empty; they are encoded as `"0/"`.
 * * Lengths can be large; we use `long long` for conversion and `size_t` for indexing to avoid overflow.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (each character is visited a constant number of times).
 * Space Complexity: O(N) for the output of both encode and decode (the encoded string and the reconstructed vector).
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

class Codec {
public:
    // Encodes a list of strings to a single string.
    string encode(const vector<string>& strs) {
        string encoded;
        encoded.reserve( (size_t)accumulate(strs.begin(), strs.end(), 0LL,
                                            [](long long sum, const string& s){ return sum + s.size(); })
                         + strs.size()*5 ); // rough reservation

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
            size_t j = i;
            while (j < n && s[j] != '/') ++j;
            // length substring [i, j)
            long long len_ll = stoll(s.substr(i, j - i));
            size_t len = static_cast<size_t>(len_ll);
            // extract the string after the delimiter
            size_t start = j + 1;
            result.emplace_back(s.substr(start, len));
            i = start + len;
        }
        return result;
    }
};
