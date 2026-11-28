class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int max_f = 0;
        long long min_price = LLONG_MAX;
        for (const auto& item : items) {
            max_f = max(max_f, item[0]);
            min_price = min(min_price, (long long)item[1]);
        }
        
        vector<int> freq(max_f + 1, 0);
        for (const auto& item : items) {
            freq[item[0]]++;
        }
        
        vector<long long> multiples(max_f + 1, 0);
        for (int f = 1; f <= max_f; ++f) {
            if (freq[f] == 0) continue;
            for (int m = f; m <= max_f; m += f) {
                multiples[f] += freq[m];
            }
        }
        
        vector<pair<long long, long long>> batches;
        for (const auto& item : items) {
            long long price = item[1];
            long long gain = multiples[item[0]] - 1;
            if (gain > 0 && price < 2 * min_price) {
                batches.push_back({price, gain});
            }
        }
        
        sort(batches.begin(), batches.end());
        
        long long total = 0;
        long long rem = budget;
        
        for (const auto& [price, gain] : batches) {
            if (rem < price) break;
            long long buy = min(gain, rem / price);
            total += buy * 2;
            rem -= buy * price;
        }
        
        total += rem / min_price;
        
        return total;
    }
};