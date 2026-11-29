class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int mx = n;

        vector<int> freq(mx + 1, 0);

        for (auto& item : items) {
            freq[item[0]]++;
        }

        vector<pair<int, long long>> premium;
        int minPrice = INT_MAX;

        for (auto& item : items) {
            int factor = item[0];
            int price = item[1];

            minPrice = min(minPrice, price);

            long long freeCount = -1;

            for (int j = factor; j <= mx; j += factor) {
                freeCount += freq[j];
            }

            if (price <= 2LL * minPrice) {
                premium.push_back({price, freeCount});
            }
        }

        sort(premium.begin(), premium.end());

        long long remaining = budget;
        long long ans = 0;

        for (auto [price, count] : premium) {
            if (price > 2LL * minPrice)
                break;

            long long take = min(count, remaining / price);

            ans += 2 * take;
            remaining -= take * price;
        }

        ans += remaining / minPrice;

        return (int)ans;
    }
};