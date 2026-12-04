class Solution {
public:
    int maxArea(vector<int>& height) {
        int best = 0;
        int l = 0;
        int r = height.size() - 1;
        while (l < r){
            best = max(best, (r-l)*min(height[l], height[r]));
            if (height[l] > height[r]){
                r--;
            }else{
                l++;
            }
        }
        return best;
    }
};
