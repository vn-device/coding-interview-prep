#include <vector>

int largestAltitude(const std::vector<int>& gain)
{
    int highest = 0;
    int runningAltitude = 0;

    for (int delta : gain)
    {
        runningAltitude += delta;

        if (runningAltitude > highest)
        {
            highest = runningAltitude;
        }
    }

    return highest;
}