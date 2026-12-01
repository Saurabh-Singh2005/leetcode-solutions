#include <numeric>

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;
        long long ab = std::lcm(la, lb);
        long long bc = std::lcm(lb, lc);
        long long ac = std::lcm(la, lc);
        long long abc = std::lcm(ab, lc);

        long long low = 1, high = 2e9;
        while (low < high) {
            long long mid = low + (high - low) / 2;
            long long count = (mid / la) + (mid / lb) + (mid / lc)
                            - (mid / ab) - (mid / bc) - (mid / ac)
                            + (mid / abc);
            if (count < n) {
                low = mid + 1;
            } else {
                high = mid;
            }
        }
        return static_cast<int>(low);
    }
};