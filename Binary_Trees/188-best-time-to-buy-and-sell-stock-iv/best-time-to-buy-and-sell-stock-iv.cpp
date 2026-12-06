class Solution {
public:
    int maxProfit(int k, vector<int>& prices) {
        int n = prices.size();
        vector<vector<int>> after(2, vector<int>(k+1, 0));
        vector<vector<int>> curr(2, vector<int>(k+1, 0));

        for (int index = n - 1; index >= 0; index--) {
            for (int canBuy = 0; canBuy <= 1; canBuy++) {
                for (int transactionsLeft = 1; transactionsLeft <= k; transactionsLeft++) {
                    if (canBuy) {
                        // Option to buy or skip
                        curr[canBuy][transactionsLeft] = max(-prices[index] + after[0][transactionsLeft],
                                                              after[1][transactionsLeft]);
                    } else {
                        // Option to sell or skip
                        curr[canBuy][transactionsLeft] = max(prices[index] + after[1][transactionsLeft - 1],
                                                              after[0][transactionsLeft]);
                    }
                }
            }

            after = curr;
        }

        return after[1][k];
    }
};