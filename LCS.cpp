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
#define F first
#define S second
#define pii pair<int, int>
#define vi vector<int>
#define vpi vector<pii>
#define yes cout << "YES\n"
#define no cout << "NO\n"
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
void print_All_likePair_value(T &loop){
    for(const auto &x : loop){
        cerr << "("<< x.first << " , " << x.second<<")" << endl;
    }
    cerr << endl;
}

// ===== Main Solve Function =====
void solve() {
    string a,b;
    cin >> a >> b;

    int n = sz(a), m = sz(b);

    vector<vector<int>> dp(n+1, vector<int>(m+1, 0));

    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            if(a[i-1] == b[j-1]){
                dp[i][j] = dp[i-1][j-1] + 1;
            }else{
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
            }
        }
    }

    cout << dp[n][m] << endl << endl;

    for(int i=0;i<=n;i++){
        for(int j=0;j<=m;j++){
            cout << dp[i][j] << " ";
        }
        cout << endl;
    }

    // truy vết
    cout <<endl <<"truy vết"<< endl << endl;

    vector<pair<int,int>> lenAB;

    int i = n, j = m;

    while(i > 0 && j > 0){
        if(a[i-1] == b[j-1]){
            lenAB.eb(make_pair(i-1,j-1));
            i--; j--;
        }else if(dp[i-1][j] > dp[i][j-1]){
            i--;
        }else{
            j--;
        }
    }

    for(auto x : lenAB){
        cout << x.first << " " << x.second << endl;
    }
    
}

int32_t main() {
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int t = 1;
    // cin >> t; // uncomment nếu là nhiều test
    while (t--) solve();
}

/* 
tóm lại, nếu bằng thì lấy chuỗi trước đó tức là i-1 và j-1 tăng thêm 1
(vì i-1 là chuỗi A có vị trí thấp hơn i-1 và chuỗi B có vị trí thấp j-1 
tức là cả 2 chuỗi đều lấy vị trí bé hơn 1 => luôn luôn đúng khi nối chuỗi)
còn trường hợp ko khớp thì bỏ 1 trong 2 trường hợp i-1 hoặc j-1 vì i-1 là
kết quả của 1 nhánh trước đó (nhánh đó cụ thể là nhánh ko ghép với i j hiện
 tại hoặc nhánh j-1 tương tự)
*/