class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
         int n = items.size();

        // Step 1: Find minimum price and maximum factor
        long long minPrice = LLONG_MAX;
        int maxFactor = 0;

        vector<int> freq(n + 1, 0);

        for (auto& item : items) {
            int factor = item[0];
            int price = item[1];

            freq[factor]++;
            minPrice = min(minPrice, (long long)price);
            maxFactor = max(maxFactor, factor);
        }

        // Step 2: Calculate total items divisible by each factor
        vector<int> gain(maxFactor + 1, 0);

        for (int f = 1; f <= maxFactor; f++) {
            for (int multiple = f; multiple <= maxFactor;
                 multiple += f) {
                gain[f] += freq[multiple];
            }

            // Exclude the item itself
            gain[f]--;
        }

        // Step 3: Sort items by price
        sort(items.begin(), items.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 return a[1] < b[1];
             });

        long long remaining = budget;
        long long ans = 0;

        // Step 4: Buy value-2 copies greedily
        for (auto& item : items) {
            long long price = item[1];
            int factor = item[0];

            // Value-2 copies are not beneficial anymore
            if (price >= 2 * minPrice)
                break;

            int available = gain[factor];

            if (available <= 0)
                continue;

            // Maximum bonus copies we can afford
            long long take = min(
                (long long)available,
                remaining / price
            );

            ans += 2 * take;
            remaining -= take * price;
        }

        // Step 5: Buy remaining value-1 copies
        ans += remaining / minPrice;

        return (int)ans;
        
    }
};