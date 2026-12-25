class Solution {
public:
    bool isVowel(char c) {
        return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
    }

    int maxVowels(string s, int k) {
        int current = 0;

        // Count vowels in the initial window of size k
        for (int i = 0; i < k; i++) {
            if (isVowel(s[i])) {
                current++;
            }
        }

        int maxCount = current;
        if (maxCount == k) return k;

        // Slide the window across the rest of the string
        for (int i = k; i < s.size(); i++) {
            if (isVowel(s[i])) current++;
            if (isVowel(s[i - k])) current--;
            maxCount = max(maxCount, current);
            if (maxCount == k) return k;
        }

        return maxCount;
    }
};