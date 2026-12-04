// Greedy
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int profit = 0;
        int priceYesterday = 10000;
        for(int priceNow: prices){
            if (priceNow > priceYesterday){
                profit += priceNow - priceYesterday;
            }
            priceYesterday = priceNow;
        }
        return profit;
    }
};