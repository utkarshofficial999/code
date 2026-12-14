/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing its length and a special separator (e.g., ‘#’). Because the length is known, the decoder can read exactly that many characters regardless of the string’s content, so any character (including the separator) is safely handled.
 *
 * --- Approach ---
 * 1. **Encode**
 * * Iterate over the input vector `words`.
 * * For each word `w`, append `w.size()` followed by a delimiter `'#'` and then the word itself to the result string.
 * * The delimiter separates the length field from the actual data; the length tells the decoder where the next word starts.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * Read characters until the delimiter `'#'` to obtain the length `len` of the next word.
 * * Convert `len` to an integer, then take the next `len` characters as the original word and push it into the answer vector.
 * * Continue until the whole string is processed.
 * 
 * Both operations run in linear time with respect to the total number of characters.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters in all strings combined (including the added length fields).
 * Space Complexity: O(N) for the encoded string and the vector produced by decode.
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
        encoded.reserve(strs.size() * 10); // rough reservation
        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '#';          // delimiter separating length and data
            encoded += s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(const string& s) {
        vector<string> result;
        size_t i = 0, n = s.size();
        while (i < n) {
            // read length
            size_t j = i;
            while (j < n && s[j] != '#') ++j;
            // safety: malformed input (should not happen in LeetCode)
            if (j == n) break;
            size_t len = stoull(s.substr(i, j - i));
            i = j + 1; // skip '#'
            // extract the word
            result.emplace_back(s.substr(i, len));
            i += len;
        }
        return result;
    }
};
