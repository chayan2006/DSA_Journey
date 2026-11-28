class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int maxFactor = 0;
        long long minPrice = 2e9;
        
        for (const auto& item : items) {
            maxFactor = max(maxFactor, item[0]);
            minPrice = min(minPrice, (long long)item[1]);
        }
        
        // Count frequency of each factor
        vector<int> freq(maxFactor + 1, 0);
        for (const auto& item : items) {
            freq[item[0]]++;
        }
        
        // Precompute number of multiples (including self) for each factor
        // Complexity: O(M log M) where M = maxFactor
        vector<int> multCount(maxFactor + 1, 0);
        for (int f = 1; f <= maxFactor; ++f) {
            if (freq[f] == 0) continue;
            for (int m = f; m <= maxFactor; m += f) {
                multCount[f] += freq[m];
            }
        }
        
        // Sort items by price ascending for the greedy step
        sort(items.begin(), items.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });
        
        long long remBudget = budget;
        long long totalItems = 0;
        
        for (const auto& item : items) {
            int f = item[0];
            long long p = item[1];
            
            // Only buy boosted pairs (1 bought + 1 free) if cheaper than buying minPrice twice
            if (p >= 2 * minPrice) break;
            
            // Distinct items j != i where factor_i divides factor_j
            long long maxBoosted = multCount[f] - 1;
            if (maxBoosted <= 0) continue;
            
            long long canBuy = min(maxBoosted, remBudget / p);
            totalItems += canBuy * 2;
            remBudget -= canBuy * p;
        }
        
        // Spend all remaining budget on the cheapest item (1 item per copy)
        totalItems += remBudget / minPrice;
        
        return (int)totalItems;
    }
};