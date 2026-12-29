#include <vector>
#include <string>
#include <unordered_map>

void backtrack(
    const std::string &digits,
    int idx,
    std::string comb,
    std::vector<std::string> &v,
    const std::unordered_map<char, std::string> &m)
{
    if (idx == digits.length())
    {
        v.push_back(comb);
        return;
    }

    std::string letters = m.at(digits[idx]);

    for (char c : letters)
    {
        backtrack(digits, idx + 1, comb + c, v, m);
    }
}

std::vector<std::string> letterCombinations(std::string &digits)
{
    if (digits.empty())
    {
        return {};
    }

    std::vector<std::string> result;
    std::unordered_map<char, std::string> table = {
        {'2', "abc"},
        {'3', "def"},
        {'4', "ghi"},
        {'5', "jkl"},
        {'6', "mno"},
        {'7', "pqrs"},
        {'8', "tuv"},
        {'9', "wxyz"}};

    backtrack(digits, 0, "", result, table);

    return result;
}