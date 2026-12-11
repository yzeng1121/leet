#include <unordered_set>
#include <vector>

using namespace std;

class Solution {
public:
    int firstDayBeenInAllRooms(vector<int>& nextVisit) {
        long long MOD = 1e9 + 7;
        long long n = nextVisit.size();
        vector<long long> dp(n, 0);

        // even case moves us "forward"
        // odd case always moves "back" or "stay" where we are

        // 0: room 0 (1)
        // 1: room 0 (2)
        // 2: room (0 + 1) % 3 = 1 (1)
        // 3: room 0 (3)
        // 4: room 0 (4)
        // 5: room (0 + 1) % 3 = 1 (2)
        // 6: room (1 + 1) % 3 = 2 (1)

        // dp[i]: number of days to first reach ith room 
        // dp[i] = dp[i - 1] + 1 + (climb back up to room i - 1) + 1
        // dp[1] = dp[0] + 1 + (dp[0] - dp[nextVisit[1] OR 0]) + 1 = 2
        // dp[2] = dp[1] + 1 + (dp[1] - dp[nextVisit[1] OR 0]) + 1 = 6
        // dp[3] = dp[2] + 1 + (dp[2] - dp[nextVisit[2] OR 0]) + 1 = 13

        for (long long i = 1; i < n; i++) {
            int j = nextVisit[i - 1];
            dp[i] = ((2 * dp[i - 1]) - dp[j] + 2 + MOD) % MOD;
        }
        return dp[n - 1];
    }
};