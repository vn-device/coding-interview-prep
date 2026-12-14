#include <vector>
#include <unordered_map>
#include <string>

/*
 * Architectural & Performance Comparison: Initial O(N^3) vs. Delimited String Serialization O(N^2)
 *
 * 1. Asymptotic Complexity Reduction (O(N^3) -> O(N^2) Expected):
 *    - Initial: Keying `std::unordered_map<int, std::vector<int>>` by row index required
 *      iterating across all N map entries for every column and comparing N-element vectors
 *      on each check (N columns * N rows * N comparisons = O(N^3) worst-case time).
 *    - Optimized: Keying `std::unordered_map<std::string, int>` directly by the serialized
 *      sequence aggregates identical rows into frequency counts and resolves each column
 *      via a single O(1) expected hash bucket lookup + O(N) string verification (O(N^2) total).
 *
 * 2. Built-In Standard Library Hashing Without Custom Functors:
 *    - C++ does not define a default `std::hash<std::vector<int>>` specialization. Converting
 *      each integer sequence into a canonical `std::string` via `std::to_string` allows direct
 *      use of `std::unordered_map<std::string, int>` without writing custom hash boilerplate
 *      or using raw pointer casting (`std::memcpy` / `reinterpret_cast`).
 *
 * 3. Delimiter-Enforced Key Uniqueness:
 *    - Appending an explicit separator (',') after every formatted integer prevents boundary
 *      ambiguity between multi-digit values (e.g., distinguishing `[1, 23]` -> "1,23," from
 *      `[12, 3]` -> "12,3,").
 *
 * 4. Bucket Pre-Reservation (`reserve()`):
 *    - Pre-allocating `rowCounts.reserve(n)` sized to the grid dimension avoids incremental
 *      hash bucket rehashes while inserting the N serialized row keys.
 */
int equalPairs(const std::vector<std::vector<int>>& grid)
{
    const int n = static_cast<int>(grid.size());
    std::unordered_map<std::string, int> rowCounts;
    rowCounts.reserve(n);

    // Serialize each row into a comma-delimited string
    for (int row = 0; row < n; ++row)
    {
        std::string key;
        for (int col = 0; col < n; ++col)
        {
            key += std::to_string(grid[row][col]);
            key += ',';
        }
        ++rowCounts[key];
    }

    // Serialize each column with the exact same format and query the map
    int pairs = 0;
    for (int col = 0; col < n; ++col)
    {
        std::string key;
        for (int row = 0; row < n; ++row)
        {
            key += std::to_string(grid[row][col]);
            key += ',';
        }

        const auto it = rowCounts.find(key);
        if (it != rowCounts.end())
        {
            pairs += it->second;
        }
    }

    return pairs;
}

// int equalPairs(std::vector<std::vector<int>>& grid)
// {
//     const int dimension = static_cast<int>(grid.size());
//     std::unordered_map<int, std::vector<int>> seen;

//     // Go through each row and pass into hash table
//     for (int row = 0; row < dimension; ++row)
//     {
//         seen[row] = grid[row];
//     }

//     // Go through each column and check hash table
//     int pairs = 0;
//     for (int col = 0; col < dimension; ++col)
//     {
//         std::vector<int> column;
//         column.reserve(dimension);

//         for (int row = 0; row < dimension; ++row)
//         {
//             column.push_back(grid[row][col]);
//         }

//         for (auto& [row, sequence] : seen)
//         {
//             if (sequence == column)
//             {
//                 ++pairs;
//             }
//         }
//     }

//     return pairs;
// }