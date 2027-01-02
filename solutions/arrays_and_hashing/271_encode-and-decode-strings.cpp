/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string with its length followed by a special separator. Knowing the length lets us read the exact number of characters for every original string, so any character (including the separator) can appear inside the strings safely.
 *
 * --- Approach ---
 * 1. **Encode**
 * * For every string `str` in the input vector, append `len(str)`, a delimiter (choose `'#'`), and then `str` itself to the result string.
 * * The delimiter is guaranteed to appear only between the length field and the actual data, never inside the length field.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * Read characters until the delimiter `'#'` to obtain the length `L`.
 * * Convert the collected digits to an integer, then take the next `L` characters as the original string.
 * * Advance the pointer past those `L` characters and repeat until the end of the encoded string.
 * 
 * 3. Return the reconstructed vector of strings.
 *
 * --- Complexity ---
 * Time Complexity:  O(total_characters) – each character of the input and the encoded string is processed a constant number of times.
 * Space Complexity: O(total_characters) – the encoded string stores all characters plus a small overhead for lengths.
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
            encoded += '#';               // delimiter between length and data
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
            // j now points to delimiter
            string lenStr = s.substr(i, j - i);
            size_t len = stoull(lenStr);   // length of the next word
            i = j + 1;                     // move past '#'

            // extract the word
            result.emplace_back(s.substr(i, len));
            i += len;                      // move to start of next length field
        }
        return result;
    }
};
