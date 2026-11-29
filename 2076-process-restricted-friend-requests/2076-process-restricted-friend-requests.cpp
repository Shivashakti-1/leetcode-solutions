
class DSU {
public:
    vector<int> parent, sz;

    DSU(int n) {
        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int u, int v) {
        u = find(u);
        v = find(v);

        if (u == v)
            return;

        // Union by size
        if (sz[u] < sz[v])
            swap(u, v);

        parent[v] = u;
        sz[u] += sz[v];
    }
};

class Solution {
public:
    vector<bool> friendRequests(
        int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests
    ) {
        DSU dsu(n);

        vector<bool> ans;

        for (auto& req : requests) {
            int u = req[0];
            int v = req[1];

            int rootU = dsu.find(u);
            int rootV = dsu.find(v);

            // Already in the same component
            if (rootU == rootV) {
                ans.push_back(true);
                continue;
            }

            bool valid = true;

            // Check all restrictions
            for (auto& r : restrictions) {
                int x = dsu.find(r[0]);
                int y = dsu.find(r[1]);

                // Would merging these components
                // violate this restriction?
                if ((x == rootU && y == rootV) ||
                    (x == rootV && y == rootU)) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                dsu.unite(rootU, rootV);
                ans.push_back(true);
            } else {
                ans.push_back(false);
            }
        }

        return ans;
    }
};
