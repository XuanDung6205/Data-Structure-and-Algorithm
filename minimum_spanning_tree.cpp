#include <bits/stdc++.h>
using namespace std;
/* gái gú phù du
waifu bất tử */

// ===== Shortcut Macros =====
#define ll long long
#define eb emplace_back
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) ((int)(x).size())
#define repeat(i,n) for(int i = 0; i<n;i++)
#define F first
#define S second
#define pii pair<int, int>
#define vi vector<int>
#define vpi vector<pii>
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define endl '\n'
#define debug(x) cerr << #x << " = " << x << endl;
#define debugFlag(x) cerr << x << ": checked !" << endl;
#define debug2(x, y) cerr << #x << " = " << x << ", " << #y << " = " << y << endl;
#define debug3(x, y, z) cerr << #x << " = " << x << ", " << #y << " = " << y << ", " << #z << " = " << z << endl;
template<typename T>
void print_All_Single_Value(T &loop){
    for(const auto &x : loop){
        cerr << x << " ";
    }
    cerr << endl;
}
template<typename T>
void print_All_Nest_Single_Value(T &loop){
    for(const auto &x : loop){
        for(const auto &y : x){
            cerr << y << " ";
        }
        cerr << endl;
    }
    cerr << endl;
}
template<typename T>
void print_All_likePair_value(T &loop){
    for(const auto &x : loop){
        cerr << "("<< x.first << " , " << x.second<<")" << endl;
    }
    cerr << endl;
}

vector<vector<pair<int,int>>> peaks;
vector<int> setS;
vector<bool> isVisited;

pair<int,int> findMinPath(int u){
    int isMin = 1e9;
    int nextPeak = -1;
    for(int i = 0; i < sz(peaks[u]); i++){
        if(isVisited[peaks[u][i].first]) continue;
        if(isMin > peaks[u][i].second){
            isMin = peaks[u][i].second;
            nextPeak = peaks[u][i].first;
        }
    }

    return make_pair(nextPeak , isMin);
}

int MST(int u){
    isVisited[u] = true;
    setS.eb(u);
    pair<int,int> peakChosen = {-1,1e9};

    for(int i = 0;i < sz(setS); i++){
        pair<int,int> value = findMinPath(setS[i]);
        if(peakChosen.second > value.second){
            peakChosen = value;
        }
    }

    if(peakChosen.first == -1) return 0;
    return peakChosen.second + MST(peakChosen.first);
}

// ===== Main Solve Function =====
void solve() {
    int n,m;
    cin >>  n >> m;

    vector<vector<pair<int,int>>> init_peaks(n);
    vector<bool> init_isVisited(n, false);
    peaks = init_peaks;
    isVisited = init_isVisited;

    repeat(i, m){
    	int v1, v2, weight; cin >> v1 >> v2 >> weight;
    	v1--; v2--;
    	pair<int,int> x = {v2, weight};
    	pair<int,int> y = {v1, weight};
    	peaks[v1].eb(x);
    	peaks[v2].eb(y);
    }

    cout << MST(0) << endl;
}

int32_t main() {
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int t = 1;
    // cin >> t; // uncomment nếu là nhiều test
    while (t--) solve();
}

// 9 17
// 1 2 10
// 1 3 9
// 1 5 12
// 1 4 6
// 2 5 8
// 3 4 7 
// 3 6 5
// 4 6 8
// 4 5 8
// 4 7 7
// 5 7 4
// 5 9 13
// 6 7 14
// 6 8 6
// 7 8 8
// 7 9 8
// 8 9 10
