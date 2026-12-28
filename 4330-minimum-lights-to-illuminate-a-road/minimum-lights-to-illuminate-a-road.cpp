
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();

        vector<int> diff(n + 1, 0);

        // Mark coverage of existing bulbs
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        // Build visibility array
        vector<bool> visible(n, false);
        int active = 0;

        for (int i = 0; i < n; i++) {
            active += diff[i];
            visible[i] = (active > 0);
        }

        // Greedy: cover the leftmost invisible position
        int ans = 0;
        int i = 0;

        while (i < n) {
            if (visible[i]) {
                i++;
            }
            else {
                int pos = min(i + 1, n - 1);

                int l = max(0, pos - 1);
                int r = min(n - 1, pos + 1);

                for (int j = l; j <= r; j++) {
                    visible[j] = true;
                }

                ans++;
            }
        }

        return ans;
    }
};

