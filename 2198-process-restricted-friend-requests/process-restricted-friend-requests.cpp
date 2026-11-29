class Solution {
public:
    vector<int> parent;
    vector<int> rank;

    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }

    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            if (rank[root_i] < rank[root_j]) {
                parent[root_i] = root_j;
            } else if (rank[root_i] > rank[root_j]) {
                parent[root_j] = root_i;
            } else {
                parent[root_j] = root_i;
                rank[root_i]++;
            }
        }
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }

        vector<bool> result;
        result.reserve(requests.size());

        for (const auto& req : requests) {
            int u = req[0];
            int v = req[1];
            int root_u = find(u);
            int root_v = find(v);

            if (root_u == root_v) {
                result.push_back(true);
                continue;
            }

            bool can_connect = true;
            for (const auto& res : restrictions) {
                int x = find(res[0]);
                int y = find(res[1]);

                if ((x == root_u && y == root_v) || (x == root_v && y == root_u)) {
                    can_connect = false;
                    break;
                }
            }

            if (can_connect) {
                unite(root_u, root_v);
                result.push_back(true);
            } else {
                result.push_back(false);
            }
        }

        return result;
    }
};