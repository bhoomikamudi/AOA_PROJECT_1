// quadtree.cpp
// Compile: g++ -O2 -std=c++17 quadtree.cpp -o quadtree
// Usage:   ./quadtree
#include <bits/stdc++.h>
using namespace std;
using clk = chrono::high_resolution_clock;

static inline int sum_region(const vector<vector<int>>& ps,
                             int x, int y, int n) {
    // ps is (N+1)x(N+1) prefix sums, 1-based
    int x2 = x + n, y2 = y + n;
    return ps[x2][y2] - ps[x][y2] - ps[x2][y] + ps[x][y];
}

static long long quad_count(const vector<vector<int>>& ps, int x, int y, int n) {
    // returns number of nodes in minimal quadtree for region [x..x+n-1]x[y..y+n-1]
    if (n == 1) return 1; // leaf
    int s = sum_region(ps, x, y, n);
    if (s == 0 || s == n * n) return 1; // uniform leaf
    int n2 = n / 2;
    // internal node + children
    return 1
         + quad_count(ps, x,       y,       n2) // NW
         + quad_count(ps, x,       y + n2,  n2) // NE
         + quad_count(ps, x + n2,  y,       n2) // SW
         + quad_count(ps, x + n2,  y + n2,  n2); // SE
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    vector<int> Ns = {128, 256, 512, 1024};
    const int RUNS = 20;       // increased for better measurements
    const double p = 0.05;     // probability of stressed pixel (=1)
    
    std::mt19937 rng(42);
    std::bernoulli_distribution bd(p);
    
    cout << "N,avg_time_ms,std_dev_ms,avg_node_count\n";
    
    for (int N : Ns) {
        vector<double> times;
        vector<long long> nodes;
        times.reserve(RUNS);
        nodes.reserve(RUNS);
        
        for (int r = 0; r < RUNS; ++r) {
            // generate random binary image I (0/1)
            vector<vector<int>> I(N, vector<int>(N));
            for (int i = 0; i < N; ++i)
                for (int j = 0; j < N; ++j)
                    I[i][j] = bd(rng) ? 1 : 0;
            
            // build 1-based prefix sums ps with size (N+1)x(N+1)
            vector<vector<int>> ps(N+1, vector<int>(N+1, 0));
            for (int i = 1; i <= N; ++i) {
                int row_sum = 0;
                for (int j = 1; j <= N; ++j) {
                    row_sum += I[i-1][j-1];
                    ps[i][j] = ps[i-1][j] + row_sum;
                }
            }
            
            auto t0 = clk::now();
            long long count = quad_count(ps, 0, 0, N);
            auto t1 = clk::now();
            
            double ms = chrono::duration<double, milli>(t1 - t0).count();
            times.push_back(ms);
            nodes.push_back(count);
        }
        
        double avg_t = accumulate(times.begin(), times.end(), 0.0) / RUNS;
        double var_t = 0.0;
        for (double x : times) var_t += (x - avg_t) * (x - avg_t);
        double sd_t = sqrt(var_t / RUNS);
        
        long long sum_nodes = 0;
        for (auto c : nodes) sum_nodes += c;
        double avg_nodes = double(sum_nodes) / RUNS;
        
        cout << N << "," << fixed << setprecision(3)
             << avg_t << "," << sd_t << "," << avg_nodes << "\n";
    }
    
    return 0;
}