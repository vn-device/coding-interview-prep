#include <unordered_set>
#include <string>

/*
 * Code Flow & Execution Pipeline: Implement Trie (LC 208 - Hash Set Brute Force)
 *
 * 1. Storage Member (`m_Seen`):
 *    - Uses `std::unordered_set<std::string>` to store complete inserted words as flat
 *      hash-table entries rather than sharing common prefix nodes in a tree.
 *
 * 2. Word Insertion (`insert(word)`):
 *    - Hashes `word` and inserts it into `m_Seen` in O(L) average time (where L is the
 *      word length), deduplicating identical strings automatically.
 *
 * 3. Exact Word Lookup (`search(word)`):
 *    - Queries `m_Seen.find(word)` in O(L) average time and returns `true` only if the
 *      full string exists as a standalone entry in the set.
 *
 * 4. Prefix Scan (`startsWith(prefix)`):
 *    - Iterates linearly across every stored `key` in `m_Seen`.
 *    - Length Guard (`prefixLen <= keyLen`): Skips keys shorter than `prefix` before
 *      allocating any substring.
 *    - Substring Comparison (`key.substr(0, prefixLen) == prefix`): Extracts a temporary
 *      prefix copy of length `prefixLen` and compares it against `prefix`, returning `true`
 *      on the first match or `false` after exhausting all N entries.
 *
 * 5. Complexity:
 *    - Time Complexity: O(L) average for `insert` and `search`; O(N * L) worst-case for
 *      `startsWith` across N stored words of average length L (due to full-set iteration
 *      and `substr` allocation).
 *    - Auxiliary Space: O(N * L) — stores every inserted word independently without
 *      compressing shared prefixes.
 */
class Trie
{
private:
    std::unordered_set<std::string> m_Seen;

public:
    Trie() = default;
    
    void insert(const std::string& word)
    {
        m_Seen.insert(word);    
    }
    
    bool search(const std::string& word) const
    {
        auto iter = m_Seen.find(word);
        return iter != m_Seen.end();
    }
    
    bool startsWith(const std::string& prefix) const
    {
        const int prefixLen = static_cast<int>(prefix.length());

        for (const std::string& key : m_Seen)
        {
            const int keyLen = static_cast<int>(key.length());

            if (prefixLen <= keyLen)
            {
                std::string sub = key.substr(0, prefixLen);

                if (prefix == sub)
                {
                    return true;
                }
            }
        }

        return false;
    }
};