## Approach: Two Largest Absolute Values

### Intuition

We must replace **exactly one** element with any value in `[-10^5, 10^5]`, then pick **three** elements at distinct indices and maximize their product.

The replacement value is fully under our control, including its sign. So once we choose two elements `nums[i]` and `nums[j]`, we can replace a third element `k` (distinct from `i` and `j`) with either `+10^5` or `-10^5` to make the overall product positive:

```
product = nums[i] * nums[j] * (±10^5) = |nums[i] * nums[j]| * 10^5
```

Since the sign can always be fixed, only the **magnitude** of `nums[i] * nums[j]` matters. To maximize `|nums[i] * nums[j]|`, pick the two elements with the **largest absolute values**. Let them be `a` (largest) and `b` (second largest). The answer is simply `a * b * 10^5`.

Because `nums.length >= 3`, there is always a third distinct index available to replace.

**Implementation**

We find the two largest absolute values in a single pass using two variables.

```cpp
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long a = 0, b = 0;  // the largest and the second largest |x|
        for (int x : nums) {
            x = abs(x);
            if (x > a) {
                b = a;
                a = x;
            }
            else if (x > b) b = x;
        }
        return a * b * 100'000;
    }
};
```

### Complexity Analysis
Let `n` be the length of the array `nums`.

- Time complexity: O(n).
- Space complexity: O(1).
