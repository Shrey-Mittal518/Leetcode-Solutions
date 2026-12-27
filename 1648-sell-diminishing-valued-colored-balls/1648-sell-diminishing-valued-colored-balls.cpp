class Solution {
public:
    int maxProfit(vector<int>& inventory, int orders) {
        const long long MOD = 1e9 + 7;
        sort(inventory.rbegin(), inventory.rend());
        inventory.push_back(0);

        long long ans = 0, ord = orders;
        int n = inventory.size() - 1;

        for (int i = 0; i < n && ord > 0; i++) {
            long long cur = inventory[i], nxt = inventory[i + 1];
            long long cnt = i + 1;
            long long diff = cur - nxt;

            if (cnt * diff <= ord) {
                // poora level becho
                long long perColor = (cur + nxt + 1) * diff / 2;
                ans = (ans + perColor % MOD * cnt) % MOD;
                ord -= cnt * diff;
            } else {
                // partial level
                long long full = ord / cnt;
                long long rem  = ord % cnt;

                long long low = cur - full;               // full rows ka last value + 0
                long long perColor = (cur + low + 1) * full / 2;
                ans = (ans + perColor % MOD * cnt) % MOD;
                ans = (ans + rem * low) % MOD;            // rem extra balls ki value = cur - full
                ord = 0;
            }
        }
        return ans;
    }
};