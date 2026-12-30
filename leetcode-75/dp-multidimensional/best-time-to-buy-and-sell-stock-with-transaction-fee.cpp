#include <vector>
#include <algorithm>
#include <climits>

int maxProfit(std::vector<int> &prices, int fee)
{
    int buy = INT_MIN;
    int sell = 0;

    for (int price : prices)
    {
        buy = std::max(buy, sell - price);
        sell = std::max(sell, buy + price - fee);
    }

    return sell;
}