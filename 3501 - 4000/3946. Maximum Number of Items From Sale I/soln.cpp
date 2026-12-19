#include <vector>
#include <algorithm>
using namespace std;


class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        const int MAXF = 1500;

        // cntFactor[f] = number of items whose factor is exactly f.
        vector<int> cntFactor(MAXF + 1, 0);
        for (const auto& item : items) {
            cntFactor[item[0]]++;
        }

        // cntDiv[f] = number of items whose factor is divisible by f.
        vector<int> cntDiv(MAXF + 1, 0);
        for (int f = 1; f <= MAXF; f++) {
            if (cntFactor[f] == 0) continue;
            for (int multiple = f; multiple <= MAXF; multiple += f) {
                cntDiv[f] += cntFactor[multiple];
            }
        }

        // dp[b] = maximum copies obtainable with cost at most b.
        vector<int> dp(budget + 1, 0);

        for (const auto& item : items) {
            int factor = item[0];
            int price = item[1];
            if (price > budget) continue;

            // First copy: the purchased copy plus one free copy of every
            // other item whose factor is divisible by `factor`.
            // cntDiv[factor] includes the item itself, which cancels out:
            // 1 purchased + (cntDiv[factor] - 1) free = cntDiv[factor].
            int firstCopyValue = cntDiv[factor];

            // 0/1 knapsack: take the first copy (with its bonus) at most once.
            for (int b = budget; b >= price; b--) {
                dp[b] = max(dp[b], dp[b - price] + firstCopyValue);
            }

            // Unbounded knapsack: every further copy only adds one copy.
            for (int b = price; b <= budget; b++) {
                dp[b] = max(dp[b], dp[b - price] + 1);
            }
        }

        return dp[budget];
    }
};
