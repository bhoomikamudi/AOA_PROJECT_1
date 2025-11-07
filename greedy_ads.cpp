// greedy_ads.cpp
// Compile: g++ -O2 -std=c++17 greedy_ads.cpp -o greedy_ads
// Usage:   ./greedy_ads
#include <bits/stdc++.h>
using namespace std;
using clk = chrono::high_resolution_clock;

struct Ad {
    float w;
    int cat;
    int id;
};

static vector<int> greedy_select(vector<Ad>& ads, int K, const vector<int>& cap, int m) {
    // sort by nonincreasing weight
    sort(ads.begin(), ads.end(), [](const Ad& a, const Ad& b){
        if (a.w == b.w) return a.id < b.id;
        return a.w > b.w;
    });
    vector<int> used(K, 0), chosen;
    chosen.reserve(min<int>(m, ads.size()));
    for (auto& a : ads) {
        if ((int)chosen.size() >= m) break;
        if (used[a.cat] < cap[a.cat]) {
            chosen.push_back(a.id);
            used[a.cat]++;
        }
    }
    return chosen;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    vector<int> Ns = {100, 1000, 5000, 10000};
    const int K = 10;                  // number of categories
    
    std::mt19937 rng(42);
    std::uniform_real_distribution<float> wdist(0.0f, 100.0f);
    std::uniform_int_distribution<int> cdist(0, K-1);
    std::uniform_int_distribution<int> capdist(1, 3);  // NEW: variable caps
    
    cout << "n,avg_time_ms,std_dev_ms\n";
    
    for (int n : Ns) {
        // Use more runs for small n to get measurable times
        int runs = (n <= 1000) ? 100 : 10;
        
        vector<double> times;
        times.reserve(runs);
        
        for (int r = 0; r < runs; ++r) {
            // generate instance
            vector<Ad> ads(n);
            for (int i = 0; i < n; ++i) {
                ads[i] = Ad{wdist(rng), cdist(rng), i};
            }
            
            // NEW: variable caps from {1, 2, 3}
            vector<int> cap(K);
            for (int k = 0; k < K; ++k) {
                cap[k] = capdist(rng);
            }
            
            // NEW: clamp m to effective budget
            int sum_caps = 0;
            for (int x : cap) sum_caps += x;
            int m = min(n / 2, sum_caps);
            
            auto t0 = clk::now();
            auto chosen = greedy_select(ads, K, cap, m);
            auto t1 = clk::now();
            
            double ms = chrono::duration<double, milli>(t1 - t0).count();
            times.push_back(ms);
            (void)chosen;
        }
        
        // compute avg & stddev
        double avg = accumulate(times.begin(), times.end(), 0.0) / runs;
        double var = 0.0;
        for (double x : times) var += (x - avg) * (x - avg);
        double sd = sqrt(var / runs);
        
        cout << n << "," << fixed << setprecision(3) << avg << "," << sd << "\n";
    }
    
    return 0;
}