class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        // Store all words in a set for O(1) lookups and deletions
        unordered_set<string> wordSet(wordList.begin(), wordList.end());
        
        // If endWord is not in the dictionary, no valid transformation exists
        if (wordSet.find(endWord) == wordSet.end()) {
            return 0;
        }
        
        // Queue stores pairs of {current_word, current_transformation_length}
        queue<pair<string, int>> q;
        q.push({beginWord, 1});
        
        // Remove beginWord if it exists in the set to avoid revisiting
        wordSet.erase(beginWord);
        
        while (!q.empty()) {
            string word = q.front().first;
            int steps = q.front().second;
            q.pop();
            
            // Return the length as soon as we reach endWord (BFS guarantees shortest path)
            if (word == endWord) {
                return steps;
            }
            
            // Try changing every character of the current word from 'a' to 'z'
            for (int i = 0; i < word.length(); i++) {
                char originalChar = word[i];
                for (char ch = 'a'; ch <= 'z'; ch++) {
                    if (ch == originalChar) continue;
                    
                    word[i] = ch;
                    
                    // If the transformed word exists in the set
                    if (wordSet.find(word) != wordSet.end()) {
                        q.push({word, steps + 1});
                        // Erase from set immediately to mark as visited
                        wordSet.erase(word); 
                    }
                }
                
                // Restore the original character before moving to the next index
                word[i] = originalChar;
            }
        }
        
        return 0;
    }
};