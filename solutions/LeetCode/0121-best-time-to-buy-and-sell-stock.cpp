#include <vector>
using namespace std;
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int minPrice = 10000;
        int profit = 0;
        for (int priceNow: prices){
            if (priceNow < minPrice) minPrice = priceNow;
            if (priceNow - minPrice > profit) profit = priceNow - minPrice;
        }
        return profit;
    }
};