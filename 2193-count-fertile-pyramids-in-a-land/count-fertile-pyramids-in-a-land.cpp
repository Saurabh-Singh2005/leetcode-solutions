class Solution {
public:
    
    int countInvertedPyramids(vector<vector<int>> grid) {
        int row = grid.size();
        int col = grid[0].size();
        int result = 0;
        for (int i = 1; i < row; i++) {
            for (int j = 1; j < col - 1; j++) {
                if (grid[i][j] && grid[i - 1][j]) {
                    grid[i][j] = min(grid[i - 1][j - 1], grid[i - 1][j + 1]) + 1;
                    result += grid[i][j] - 1;
                }
            }
        }
        return result;
    }

    int countPyramids(vector<vector<int>>& grid) {
        int result = countInvertedPyramids(grid);
        reverse(begin(grid), end(grid));
        result += countInvertedPyramids(grid);
        return result;
    }
};