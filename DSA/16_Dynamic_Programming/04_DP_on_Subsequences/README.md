# DP on Subsequences - Complete Implementation

This section contains comprehensive implementations of all Dynamic Programming problems related to subsequences, following the TakeUForward A2Z DSA Course structure.

## Problems Implemented (10/10) ✅

### 1. Subset Sum Equal to Target (DP-14)
**File:** `01_subset_sum_equal_to_target.cpp`
- **Concept:** Foundation problem for subsequence DP
- **Key Insight:** 0/1 choice for each element (include/exclude)
- **Approaches:** 6 different implementations including bitset optimization
- **Applications:** Base for partition problems, knapsack variants

### 2. Partition Equal Subset Sum (DP-15)
**File:** `02_partition_equal_subset_sum.cpp`
- **Concept:** Direct application of subset sum with target = totalSum/2
- **Key Insight:** Equal partition exists iff subset with sum = totalSum/2 exists
- **Mathematical Transformation:** Reduces to subset sum problem
- **Edge Cases:** Handles odd sums, impossible partitions

### 3. Partition Array to Minimize Sum Difference (DP-16)
**File:** `03_partition_array_minimize_sum_difference.cpp`
- **Concept:** Find partition that minimizes |S1 - S2|
- **Key Insight:** Minimize |2*S1 - totalSum| by finding largest S1 ≤ totalSum/2
- **Mathematical Approach:** Transform to "find closest sum to totalSum/2"
- **Optimization:** Multiple approaches including bitset and set-based

### 4. Count Subsets with Sum K (DP-17)
**File:** `04_count_subsets_with_sum_k.cpp`
- **Concept:** Counting variant of subset sum
- **Key Insight:** Count ways instead of boolean existence
- **Recurrence:** dp[i][j] = dp[i-1][j] + dp[i-1][j-nums[i-1]]
- **Special Handling:** Zero elements, modular arithmetic

### 5. Count Partitions with Given Difference (DP-18)
**File:** `05_count_partitions_with_given_difference.cpp`
- **Concept:** Count ways to partition with specific difference D
- **Mathematical Transformation:** S1 = (totalSum + D)/2, reduces to count subsets
- **System of Equations:** S1 + S2 = totalSum, S1 - S2 = D
- **Edge Cases:** Impossible differences, even/odd constraints

### 6. 0/1 Knapsack (DP-19)
**File:** `06_01_knapsack.cpp`
- **Concept:** Classic optimization problem - foundation of many DP problems
- **Key Insight:** Each item used at most once, maximize value within weight limit
- **Recurrence:** dp[i][w] = max(dp[i-1][w], dp[i-1][w-weight] + value)
- **Advanced Features:** Item tracking, value-based DP, multiple variations

### 7. Minimum Coins (DP-20)
**File:** `07_minimum_coins.cpp`
- **Concept:** Unbounded knapsack for minimization
- **Key Insight:** Each coin can be used unlimited times, minimize count
- **Alternative Approaches:** BFS perspective, coin reconstruction
- **Applications:** Change making, resource optimization

### 8. Target Sum (DP-21)
**File:** `08_target_sum.cpp`
- **Concept:** Assign +/- signs to achieve target sum
- **Mathematical Transformation:** Reduces to count subsets with sum = (total+target)/2
- **Key Insight:** P - N = target, P + N = total → P = (total+target)/2
- **Multiple Approaches:** 2D DP with offset, elegant subset sum transformation

### 9. Coin Change II (DP-22)
**File:** `09_coin_change_2.cpp`
- **Concept:** Count combinations (not permutations) to make amount
- **Critical Insight:** Process COINS first, then AMOUNTS to avoid counting permutations
- **Loop Order:** Coin-first prevents counting [1,2] and [2,1] separately
- **Unbounded Pattern:** Each coin can be used unlimited times

### 10. Unbounded Knapsack (DP-23)
**File:** `10_unbounded_knapsack.cpp`
- **Concept:** Each item can be used unlimited times
- **Key Difference:** dp[i][w] uses dp[i][w-weight] not dp[i-1][w-weight]
- **Applications:** Rod cutting, resource allocation, investment problems
- **Optimizations:** Value/weight ratio sorting, space optimization

## Key Patterns and Insights

### 1. **0/1 vs Unbounded Patterns**
```cpp
// 0/1 Knapsack (each item once)
dp[i][w] = max(dp[i-1][w], dp[i-1][w-weight] + value)

// Unbounded Knapsack (unlimited use)
dp[i][w] = max(dp[i-1][w], dp[i][w-weight] + value)
```

### 2. **Mathematical Transformations**
- **Partition Problems:** Often reduce to subset sum
- **Sign Assignment:** Transform to partition with difference
- **Optimization:** Convert constraints to simpler problems

### 3. **Space Optimization Techniques**
```cpp
// 2D to 1D optimization
for(int item : items) {
    for(int j = target; j >= item; j--) {  // Reverse traversal
        dp[j] = dp[j] || dp[j - item];
    }
}
```

### 4. **Counting vs Boolean vs Optimization**
- **Boolean:** Can we achieve target? (subset sum)
- **Counting:** How many ways? (count subsets)
- **Optimization:** What's the best value? (knapsack)

## Complexity Analysis Summary

| Problem | Time Complexity | Space Complexity | Optimization Level |
|---------|----------------|------------------|-------------------|
| Subset Sum | O(n × sum) | O(sum) | Bitset O(sum/64) |
| Partition Equal | O(n × sum) | O(sum) | Mathematical reduction |
| Min Difference | O(n × sum) | O(sum) | Multiple approaches |
| Count Subsets | O(n × sum) | O(sum) | Zero handling |
| Count Partitions | O(n × sum) | O(sum) | System of equations |
| 0/1 Knapsack | O(n × W) | O(W) | Value-based DP |
| Min Coins | O(amount × coins) | O(amount) | BFS alternative |
| Target Sum | O(n × sum) | O(sum) | Elegant transformation |
| Coin Change II | O(amount × coins) | O(amount) | Loop order critical |
| Unbounded Knapsack | O(W × n) | O(W) | Ratio optimization |

## Interview Preparation Guide

### **Must-Know Problems (High Priority)**
1. **0/1 Knapsack** - Foundation of optimization DP
2. **Subset Sum** - Foundation of subsequence DP
3. **Coin Change I & II** - Unbounded knapsack variants
4. **Target Sum** - Mathematical transformation skills

### **Advanced Problems (Medium Priority)**
1. **Partition Problems** - Mathematical insight
2. **Count Variants** - Counting DP patterns
3. **Unbounded Knapsack** - Unlimited use patterns

### **Key Interview Points**
1. **Pattern Recognition:** Identify 0/1 vs unbounded patterns
2. **Space Optimization:** Always discuss O(n×m) → O(m) optimization
3. **Mathematical Insight:** Show ability to transform problems
4. **Edge Cases:** Handle zeros, impossible cases, overflow
5. **Multiple Approaches:** Demonstrate recursive → memoization → tabulation progression

## Code Structure Features

### **Comprehensive Implementation**
- Multiple approaches per problem (6-8 different methods)
- Detailed complexity analysis with reasoning
- Extensive test cases covering edge cases
- Interview-ready code with proper comments

### **Educational Value**
- Step-by-step progression from naive to optimized
- Mathematical insights and transformations
- Pattern recognition and related problems
- Common mistakes and optimization techniques

### **Production Ready**
- Error handling and edge case management
- Modular arithmetic for large results
- Space and time optimizations
- Clean, readable code structure

## Usage Examples

```cpp
// Basic usage
Solution sol;
vector<int> nums = {1, 2, 3, 4};
int target = 5;
bool canAchieve = sol.subsetSumSpaceOptimized(nums, target);

// With optimizations
int ways = sol.countSubsetsWithZeros(nums, target);  // Handles zeros
auto result = sol.knapsackWithItems(weights, values, W);  // Item tracking
```

## Related Concepts
- **Knapsack Variants:** 0/1, Unbounded, Bounded, Multi-dimensional
- **Partition Problems:** Equal sum, given difference, minimize difference
- **Counting DP:** Combinations vs permutations
- **Mathematical DP:** System of equations, transformations
- **Optimization DP:** Maximize/minimize with constraints

This implementation serves as a comprehensive resource for understanding subsequence DP patterns and preparing for technical interviews.
