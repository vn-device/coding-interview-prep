#include <vector>
#include <climits>

bool increasingTriplet(const std::vector<int>& nums)
{
    const int n = static_cast<int>(nums.size());
    int first = INT_MAX;
    int second = INT_MAX;

    for (int i = 0; i < n; ++i)
    {
        int num = nums[i];

        if (num <= first)
        {
            first = num;
        }
        else if (num <= second)
        {
            second = num;
        }
        else if (num > second)
        {
            return true;
        }
    }

    return false;
}