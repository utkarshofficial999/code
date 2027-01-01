/**
 * NeetCode 250 - Arrays & Hashing
 * Problem: Encode and Decode Strings (LeetCode #271)
 * Difficulty: Medium
 * LeetCode URL: https://leetcode.com/problems/encode-and-decode-strings/
 * NeetCode URL: https://neetcode.io/problems/string-encode-and-decode?list=neetcode250
 * Status: Submission Failed (HTTP 403) (Runtime: N/A, Memory: N/A)
 *
 * --- Intuition ---
 * Encode each string by prefixing it with its length and a special separator (e.g., ‘/’). The separator guarantees that the decoder knows exactly where the length ends, no matter what characters appear inside the original strings.
 *
 * --- Approach ---
 * 1. **Encode**
 * * For every string `s` in the input vector, append `to_string(s.size())`, then a separator `'/'`, then the string itself.
 * * Concatenate all such blocks into one result string.
 * 
 * 2. **Decode**
 * * Scan the encoded string from left to right.
 * * Locate the next separator `'/'` to obtain the length field, convert it to an integer (`size_t`).
 * * The following `len` characters form the original string – extract them and store them in the answer vector.
 * * Move the cursor past the processed block and repeat until the whole encoded string is consumed.
 * 
 * 3. **Edge‑case handling**
 * * Empty input vector → returns an empty string.
 * * Empty strings inside the vector are encoded as `"0/"` and correctly decoded.
 * * Use `size_t`/`stoull` to avoid overflow for very long strings.
 *
 * --- Complexity ---
 * Time Complexity:  O(N) where N is the total number of characters across all strings (both encode and decode scan each character once).
 * Space Complexity: O(N) for the output string (encode) and for the resulting vector (decode).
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

#include <string>
#include <vector>
#include <cstddef>   // for size_t
#include <cstdlib>   // for std::stoull

class Solution {
public:
    // Encodes a list of strings to a single string.
    std::string encode(const std::vector<std::string>& strs) {
        std::string encoded;
        encoded.reserve(estimateSize(strs));   // optional reservation for speed
        for (const auto& s : strs) {
            encoded.append(std::to_string(s.size()));
            encoded.push_back('/');            // separator
            encoded.append(s);
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    std::vector<std::string> decode(const std::string& s) {
        std::vector<std::string> result;
        size_t i = 0;
        const size_t n = s.size();

        while (i < n) {
            // find the separator that ends the length field
            size_t slashPos = s.find('/', i);
            // The problem guarantees a valid encoding, so slashPos will be found.
            std::string lenStr = s.substr(i, slashPos - i);
            size_t len = std::stoull(lenStr);   // convert length to integer

            // extract the actual string of length 'len'
            size_t start = slashPos + 1;
            result.emplace_back(s.substr(start, len));

            // move i to the beginning of the next block
            i = start + len;
        }
        return result;
    }

private:
    // Helper to roughly estimate final size for reservation (optional)
    static size_t estimateSize(const std::vector<std::string>& strs) {
        size_t total = 0;
        for (const auto& s : strs) {
            total += std::to_string(s.size()).size(); // digits of length
            total += 1;                               // separator
            total += s.size();                        // actual characters
        }
        return total;
    }
};
