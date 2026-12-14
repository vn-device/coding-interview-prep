| Domain | Problem | Time Complexity | Space Complexity | Core Concept |
| :--- | :--- | :--- | :--- | :--- |
| Hash Map / Set | Find the Difference of Two Arrays | $O(N + M)$ | $O(N + M)$ | Range-constructed `std::unordered_set` deduplication with $O(1)$ complement lookups and move-transferred output buffers. |
| Hash Map / Set | Unique Number of Occurrences | $O(N)$ | $O(N)$ | Frequency aggregation followed by single-pass collision detection `std::unordered_set::insert` status. |