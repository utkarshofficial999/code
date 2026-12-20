/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string with its length followed by a separator. Knowing the length lets us read the exact number of characters for the original string, so the separator can appear inside the string without ambiguity.
 *
 * --- Approach ---
 * 1. **Encode**
 * * For every string `str` in the input vector, append `len(str)`, a special separator (e.g., '`/`'), and then `str` itself to a result string.
 * * The separator is only used to locate where the length token ends; the actual string is taken by its length, so any character may appear inside the original string.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * Read characters until the separator '`/`' – this forms the length `L`.
 * * Convert `L` to an integer, then take the next `L` characters as the original string and store it.
 * * Continue until the whole encoded string is processed.
 * 
 * 3. Handle corner cases: empty input vector → empty encoded string; empty strings inside the vector are encoded as `0/` and decoded correctly.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters in all strings (both encoding and decoding scan each character once).
 * Space Complexity: O(N) for the output (encoded string or decoded vector).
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
        for (const string& s : strs) {
            encoded += to_string(s.size());
            encoded += '/';               // separator between length and string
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
            while (j < n && s[j] != '/') ++j;
            // j now points to the separator
            string lenStr = s.substr(i, j - i);
            int len = stoi(lenStr);
            // move past separator
            i = j + 1;
            // extract the original string of length 'len'
            result.emplace_back(s.substr(i, len));
            i += len;
        }
        return result;
    }
};
