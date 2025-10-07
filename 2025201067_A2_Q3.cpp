#include<iostream>
#include <cstdint>
#include <climits>
#include <functional> // Required for std::function
#include <cmath>      // Required for std::abs

using namespace std;
typedef long long ll;

const int MAXN = 85;
const ll INF = (ll)4e18;
ll F[MAXN];
ll dp_part3[MAXN][MAXN][MAXN][3];

// Part 1: Optimal Binary Search Tree
void obst()
{
    int n;
    cin >> n;
    long long arr[n];
    for(int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }
    
    long long prefix_sum[n+1];
    prefix_sum[0] = 0;
    for(int i = 1; i <= n; i++)
    {
        prefix_sum[i] = prefix_sum[i-1] + arr[i-1];
    }
    
    long long dp[n][n];
    int optimal_root[n][n];
    
    auto range_sum = [&](int l, int r) {
        return prefix_sum[r+1] - prefix_sum[l];
    };
    
    for(int i = 0; i < n; i++)
    {
        dp[i][i] = arr[i];
        optimal_root[i][i] = i;
    }
    
    // Knuth optimization
    for(int len = 2; len <= n; len++)
    {
        for(int i = 0; i < n - len + 1; i++)
        {
            int j = i + len - 1;
            dp[i][j] = LLONG_MAX;
            int l = optimal_root[i][j-1];
            int r = optimal_root[i+1][j];
            
            for(int k = l; k <= r; k++)
            {
                long long lc = (i < k) ? dp[i][k-1] : 0;
                long long rc = (k < j) ? dp[k+1][j] : 0;
                long long cost = lc + rc + range_sum(i, j);
                
                if(cost < dp[i][j])
                {
                    dp[i][j] = cost;
                    optimal_root[i][j] = k;
                }
            }
        }
    }
    
    cout << dp[0][n-1] << endl;
}

// Part 2: Basic Robot Costs (Replaced with new logic)
void basic_robot_costs()
{
    int n;
    cin >> n;
    ll F[n];
    for(int i=0; i<n; i++)
    {
        cin >> F[i];
    }
    
    // Prefix sums for frequencies (for O(1) range sum queries)
    ll prefix_sum[n + 1];
    prefix_sum[0] = 0;
    for (int i = 1; i <= n; i++)
    {
        prefix_sum[i] = prefix_sum[i - 1] + F[i - 1];
    }

    auto range_sum = [&](int l, int r) -> ll {
        if (l > r) return 0;
        return prefix_sum[r + 1] - prefix_sum[l];
    };
    
    ll dp[MAXN][MAXN][MAXN];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k <= n; k++) {
                dp[i][j][k] = -1; // Use -1 to mark as uncomputed
            }
        }
    }
    
    // Recursive solver with memoization
    function<ll(int, int, int)> solve = 
        [&](int i, int j, int start_pos) -> ll {
        
        if (i > j) {
            return 0;
        }
        if (dp[i][j][start_pos] != -1) {
            return dp[i][j][start_pos];
        }

        ll min_cost = INF;
        ll current_sum_freq = range_sum(i, j);

        // Iterate through each item 'k' in the range [i, j] as the root/first check
        for (int k = i; k <= j; k++) {
            // The bin position for item 'k' (0-indexed) is (k + 1)
            ll move_cost = abs(start_pos - (k + 1));
            
            // Cost for this step: move cost * sum of frequencies of all items in the current subproblem
            ll current_cost = current_sum_freq * move_cost;
            
            // Add costs from subproblems. The new starting position is the current root's bin (k + 1).
            current_cost += solve(i, k - 1, k + 1); // Left subtree
            current_cost += solve(k + 1, j, k + 1); // Right subtree
            
            // Update the minimum cost for the state (i, j, start_pos)
            if(current_cost < min_cost) {
                min_cost = current_cost;
            }
        }
        return dp[i][j][start_pos] = min_cost;
    };
    // The initial call starts from the charger (position 0) for the full range of items [0, n-1]
    cout << solve(0, n - 1, 0) << endl;
}

// Part 3: Full Realistic Model
void full_realistic_model()
{
    int n;
    cin >> n;
    for(int i = 1; i <= n; i++) cin >> F[i]; // Reads into the global F array
    
    ll alpha, beta, gamma;
    cin >> alpha >> beta >> gamma;

    ll prefix_sum[MAXN];
    prefix_sum[0] = 0;
    for (int i = 1; i <= n; i++) {
        prefix_sum[i] = prefix_sum[i - 1] + F[i];
    }
    auto range_sum = [&](int l, int r) -> ll {
        if (l > r) return 0;
        return prefix_sum[r] - prefix_sum[l - 1];
    };

    const int DIR_LEFT = 0;
    const int DIR_RIGHT = 1;
    const int DIR_INITIAL = 2;

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= n; j++) {
            for (int k = 0; k <= n; k++) {
                for (int d = 0; d < 3; d++) {
                    dp_part3[i][j][k][d] = -1; // Uses the global dp array
                }
            }
        }
    }

    function<ll(int, int, int, int)> solve_subproblem = 
        [&](int i, int j, int start_pos, int parent_dir) -> ll {
        
        if (i > j) {
            return 0;
        }
        if (dp_part3[i][j][start_pos][parent_dir] != -1) {
            return dp_part3[i][j][start_pos][parent_dir];
        }

        ll min_cost = INF;
        ll current_sum_freq = range_sum(i, j);

        for (int k = i; k <= j; k++) {
            ll dist = abs(start_pos - k);
            ll reversal_cost = 0;
            int current_dir = (k < start_pos) ? DIR_LEFT : DIR_RIGHT;
            
            if (parent_dir != DIR_INITIAL && parent_dir != current_dir) {
                reversal_cost = gamma;
            }
            
            ll cost_per_visit = alpha * dist + beta + reversal_cost;
            ll total_cost_for_k = current_sum_freq * cost_per_visit;
            
            total_cost_for_k += solve_subproblem(i, k - 1, k, current_dir);
            total_cost_for_k += solve_subproblem(k + 1, j, k, current_dir);

            if (total_cost_for_k < min_cost) {
                min_cost = total_cost_for_k;
            }
        }
        
        return dp_part3[i][j][start_pos][parent_dir] = min_cost;
    };
    
    ll min_total_cost = INF;

    for (int k = 1; k <= n; k++) {
        ll move_to_k = alpha * k;
        ll scan_at_k = beta;
        ll return_from_k = alpha * k;
        ll cost_for_root_k_found = F[k] * (move_to_k + scan_at_k + return_from_k);

        ll left_subtree_cost = solve_subproblem(1, k - 1, k, DIR_LEFT);
        ll right_subtree_cost = solve_subproblem(k + 1, n, k, DIR_RIGHT);

        ll current_total_cost = cost_for_root_k_found + left_subtree_cost + right_subtree_cost;

        if (current_total_cost < min_total_cost) {
            min_total_cost = current_total_cost;
        }
    }

    cout << min_total_cost << endl;
}

int main()
{
    int type;
    cin >> type;
    
    if(type == 1)
    {
        obst();
    }
    else if(type == 2)
    {
        basic_robot_costs();
    }
    else if(type == 3)
    {
        full_realistic_model();
    }
    else
    {
        cout << "Invalid Input" << endl;
    }
    
    return 0;
}