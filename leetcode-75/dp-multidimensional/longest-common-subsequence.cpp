#include <string>
#include <vector>
#include <algorithm>

int longestCommonSubsequence(std::string &text1, std::string &text2)
{
    const int len1 = text1.length();
    int longest = 0;

    std::vector<int> dp(len1, 0);

    for (char c : text2)
    {
        int currLen = 0;

        for (int i = 0; i < len1; ++i)
        {
            if (currLen < dp[i])
            {
                currLen = dp[i];
            }
            else if (c == text1[i])
            {
                dp[i] = currLen + 1;
                longest = std::max(longest, dp[i]);
            }
        }
    }

    return longest;
}