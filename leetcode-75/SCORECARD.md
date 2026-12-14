| Domain | Problem | Time Complexity | Space Complexity | Core Concept |
| :--- | :--- | :--- | :--- | :--- |
| Hash Map / Set | Find the Difference of Two Arrays | $O(N + M)$ | $O(N + M)$ | Range-constructed `std::unordered_set` deduplication with $O(1)$ complement lookups and move-transferred output buffers. |
| Hash Map / Set | Unique Number of Occurrences | $O(N)$ | $O(N)$ | Frequency aggregation followed by single-pass collision detection `std::unordered_set::insert` status. |
| Hash Map / Set | Determine if Two Strings Are Close | $O(N)$ | $O(1)$ | Zero-initialized stack frequency tables `std::array<int, 26>` with alphabet presence parity check and constant-time frequency multiset sort. |