class Solution {
    vector<int> parent, rank;

    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }

    void unite(int i, int j) {
        int rootI = find(i);
        int rootJ = find(j);
        if (rootI != rootJ) {
            if (rank[rootI] < rank[rootJ]) {
                parent[rootI] = rootJ;
            } else if (rank[rootI] > rank[rootJ]) {
                parent[rootJ] = rootI;
            } else {
                parent[rootJ] = rootI;
                rank[rootI]++;
            }
        }
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        rank.assign(n, 0);
        iota(parent.begin(), parent.end(), 0);

        vector<bool> result;
        result.reserve(requests.size());

        for (const auto& req : requests) {
            int rootU = find(req[0]);
            int rootV = find(req[1]);

            if (rootU == rootV) {
                result.push_back(true);
                continue;
            }

            bool possible = true;
            for (const auto& res : restrictions) {
                int rootX = find(res[0]);
                int rootY = find(res[1]);

                if ((rootX == rootU && rootY == rootV) || 
                    (rootX == rootV && rootY == rootU)) {
                    possible = false;
                    break;
                }
            }

            if (possible) {
                unite(rootU, rootV);
                result.push_back(true);
            } else {
                result.push_back(false);
            }
        }

        return result;
    }
};