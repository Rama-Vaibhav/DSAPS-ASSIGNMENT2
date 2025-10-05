#include<iostream>
#include <cstdint>
#include <climits>
using namespace std;
typedef long long ll;

const int MAXN = 85;
const ll INF = (ll)4e18;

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

// Part 2: Basic Robot Costs
void basic_robot_costs()
{
    int n;
    cin >> n;
    ll F[n];
    for(int i=0;i<n;i++)
    {
        cin>>F[i];
        F[i]=F[i]*1LL*(i+1);
    }
    ll sum=0;
    for(int i=0;i<n;i++)
    {
        sum+=F[i];
    }
    cout<<sum<<endl;
    
}

// Part 3: Full Realistic Model
void full_realistic_model()
{
    int n;
    cin >> n;
    ll F[MAXN];
    for(int i = 1; i <= n; i++) cin >> F[i];
    
    ll alpha, beta, gamma;
    cin >> alpha >> beta >> gamma;
    
    // dp[i][j][dir] = min cost to search interval [i,j]
    // dir = 0: last move was left, dir = 1: last move was right
    ll dp[MAXN][MAXN][2];
    
    for(int i = 0; i <= n; i++)
        for(int j = 0; j <= n; j++)
            dp[i][j][0] = dp[i][j][1] = INF;
    
    // Sum of frequencies
    auto freq_sum = [&](int l, int r) -> ll {
        ll sum = 0;
        for(int i = l; i <= r; i++) sum += F[i];
        return sum;
    };
    
    // Base cases: single element
    for(int i = 1; i <= n; i++)
    {
        // Cost: move to i, scan, return
        ll cost = alpha * i + beta + alpha * i;
        dp[i][i][0] = dp[i][i][1] = cost * F[i];
    }
    
    // Fill DP
    for(int len = 2; len <= n; len++)
    {
        for(int i = 1; i <= n - len + 1; i++)
        {
            int j = i + len - 1;
            
            // Try each k as root
            for(int k = i; k <= j; k++)
            {
                // Cost to reach k, scan it, and return
                ll root_cost = alpha * k + beta + alpha * k;
                root_cost *= F[k];
                
                ll left_freq = (k > i) ? freq_sum(i, k-1) : 0;
                ll right_freq = (k < j) ? freq_sum(k+1, j) : 0;
                
                // Case 1: Go left first, then right
                if(k > i && k < j)
                {
                    // Left subtree: going left
                    ll left_cost = dp[i][k-1][0];
                    // Add movement cost from k
                    left_cost += left_freq * (alpha + beta);
                    
                    // Right subtree: going right (reversal!)
                    ll right_cost = dp[k+1][j][1];
                    // Add movement + reversal cost
                    right_cost += right_freq * (alpha + beta + gamma);
                    
                    ll total = root_cost + left_cost + right_cost;
                    dp[i][j][0] = min(dp[i][j][0], total);
                }
                else if(k > i) // Only left
                {
                    ll left_cost = dp[i][k-1][0];
                    left_cost += left_freq * (alpha + beta);
                    dp[i][j][0] = min(dp[i][j][0], root_cost + left_cost);
                }
                else if(k < j) // Only right
                {
                    ll right_cost = dp[k+1][j][1];
                    right_cost += right_freq * (alpha + beta);
                    dp[i][j][1] = min(dp[i][j][1], root_cost + right_cost);
                }
                
                // Case 2: Go right first, then left
                if(k > i && k < j)
                {
                    // Right subtree: going right
                    ll right_cost = dp[k+1][j][1];
                    right_cost += right_freq * (alpha + beta);
                    
                    // Left subtree: going left (reversal!)
                    ll left_cost = dp[i][k-1][0];
                    left_cost += left_freq * (alpha + beta + gamma);
                    
                    ll total = root_cost + left_cost + right_cost;
                    dp[i][j][1] = min(dp[i][j][1], total);
                }
            }
        }
    }
    
    cout << min(dp[1][n][0], dp[1][n][1]) << endl;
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