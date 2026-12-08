/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a separator that never appears in the length itself. During decoding we can read the length, skip the separator, and extract exactly that many characters – this makes the process deterministic and O(total characters).
 *
 * --- Approach ---
 * 1. **Encoding**
 * * For every string `str` in the input vector, append `to_string(str.size())`, a special separator `'/'`, and then `str` itself to the result string.
 * * The separator is a single character that cannot be part of the numeric length, so parsing is unambiguous.
 * 
 * 2. **Decoding**
 * * Scan the encoded string from left to right.
 * * Read characters until the separator `'/'` – this substring is the length `len`.
 * * Convert `len` to an integer, then take the next `len` characters as the original string and store it.
 * * Move the cursor past the extracted part and repeat until the whole encoded string is processed.
 * 
 * 3. **Edge Cases**
 * * Empty input vector → encode returns an empty string, decode of an empty string returns an empty vector.
 * * Strings may be empty (`""`). Their length is `0`, so we encode as `"0/"` and decode correctly.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (both encode and decode scan each character once).
 * Space Complexity: O(N) for the encoded string and the output vector (no extra auxiliary structures beyond the result).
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

/*
 * LeetCode 271 – Encode and Decode Strings
 * The class name must be `Codec` as required by the judge.
 */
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
            encoded += '/';          // separator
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
            i = j + 1; // skip separator

            // extract the original string of length `len`
            result.emplace_back(s.substr(i, len));
            i += len;
        }
        return result;
    }
};
