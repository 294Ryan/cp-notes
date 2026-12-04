#include <vector>
using namespace std;

class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        vector<vector<int>> tree;
        for (int i = 0; i < 2 && i < numRows; i++){
            if (i == 0) tree.push_back({1});
            if (i == 1) tree.push_back({1, 1});
        }
        for (int i = 2; i < numRows; i++){
            tree.push_back({1});
            for (int j = 1; j < i; j++){
                tree[i].push_back(tree[i-1][j-1] + tree[i-1][j]);
            }
            tree[i].push_back(1);
        }
        return tree;
    }
};
