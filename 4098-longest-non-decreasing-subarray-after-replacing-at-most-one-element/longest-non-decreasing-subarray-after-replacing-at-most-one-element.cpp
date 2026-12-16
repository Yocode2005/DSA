class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 1), right(n, 1);

        // Calculate non-decreasing subarray length ending at i
        for (int i = 1; i < n; i++) {
            if (nums[i - 1] <= nums[i]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Calculate non-decreasing subarray length starting at i
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int result = 1;

        for (int i = 0; i < n; i++) {

            // Case 1: Modify current element and extend left
            result = max(result, (i > 0 ? left[i - 1] : 0) + 1);

            // Case 2: Modify current element and extend right
            result = max(result, 1 + (i + 1 < n ? right[i + 1] : 0));

            // Case 3: Modify current element to merge both sides
            if (i > 0 && i + 1 < n &&
                nums[i - 1] <= nums[i + 1]) {

                result = max(result,
                    left[i - 1] + 1 + right[i + 1]);
            }
        }

        return min(result, n);
    }
};