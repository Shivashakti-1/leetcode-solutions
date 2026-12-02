
class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int u, int v) {
        int pu = find(u);
        int pv = find(v);

        if (pu == pv) return;

        if (sz[pu] < sz[pv])
            swap(pu, pv);

        parent[pv] = pu;
        sz[pu] += sz[pv];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        // Step 1: Connect all given pairs
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Step 2: Group characters by their components
        unordered_map<int, vector<int>> groups;

        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        // Step 3: Sort characters in each component
        for (auto &it : groups) {
            vector<int>& indices = it.second;

            string chars;

            for (int idx : indices) {
                chars += s[idx];
            }

            sort(chars.begin(), chars.end());

            // Step 4: Put sorted characters back
            sort(indices.begin(), indices.end());

            for (int i = 0; i < indices.size(); i++) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};
