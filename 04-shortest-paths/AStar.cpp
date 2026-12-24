
    //ॐ गं गणपतये नमः
    //जय श्री राम
    //ॐ नमः शिवाय
#include <bits/stdc++.h>
using namespace std;

// Typedefs for convenience
typedef unsigned long long ull;
typedef long long ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef unordered_map<int, int> umii;
typedef unordered_map<ll, ll> umll;
typedef map<int, int> mii;
typedef map<ll, ll> mll;
typedef set<int> si;
typedef set<ll> sll;

// Constants
const ll MOD = 1e9+7;
const int M = 998244353;
const int N = 3e5 + 10;
const int N_sieve = 1000000;
const ll INF = LLONG_MAX;
const ld PI = acos(-1.0);
const ld EPS = 1e-9;

// Utility Macros
#define pb push_back
#define F first
#define S second
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define bob cout << "Bob\n"
#define alice cout << "Alice\n"
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fast_io ios_base::sync_with_stdio(false); cin.tie(0);
#define FOR(i, a, b) for(int i = (a); i < (b); ++i)
#define FORR(i, a, b) for(int i = (a); i >= (b); --i)
#define TESTS int t; cin >> t; while(t--) solve();
#define mem(x, v) memset(x, v, sizeof(x))

// Sieve of Eratosthenes and Smallest Prime Factor (SPF)
vector<ll> sieve(N_sieve, 1);
vector<ll> spf(N_sieve + 1, 1e9);
void sieveoe() {
    for (ll i = 0; i < spf.size(); i++) {
        spf[i] = i;
    }
    sieve[0] = 0;
    sieve[1] = 0;
    for (ll i = 2; i * i <= N_sieve; i++) {
        if (sieve[i]) {
            spf[i] = min(spf[i], i);
            for (ll j = i * i; j <= N_sieve; j += i) {
                sieve[j] = 0;
                spf[j] = min(spf[j], i);
            }
        }
    }
}

// Factorial and Modular Factorial
ll factorial(ll n) {
    ll ans = 1;
    for (ll i = 1; i <= n; i++) {
        ans *= i;
    }
    return ans;
}

ll mul_mod(ll a, ll b, ll modulo) {
    return ((a % modulo) * (b % modulo)) % modulo;
}

ll factorial_with_mod(ll n, ll modulo) {
    ll ans = 1;
    for (ll i = 1; i <= n; i++) {
        ans = mul_mod(ans, i, modulo);
    }
    return ans % modulo;
}

// GCD, LCM, and Modular Inverse
ll gcd(ll a, ll b) {
    return b ? gcd(b, a % b) : a;
}

ll lcm(ll a, ll b) {
    return (a * b) / gcd(a, b);
}

ll mod_inverse(ll a, ll mod = MOD) {
    ll res = 1, b = mod - 2;
    while (b) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}

// Power of 2 Check
bool powerof2(ll x) {
    return !(x & (x - 1));
}

// MSB and One's Complement
ll msb(ll n) {
    ll ans = 0;
    n = (n >> 1);
    while (n) {
        n = (n >> 1);
        ans++;
    }
    return ans;
}

int onesComplement(int n) {
    int number_of_bits = floor(log2(n)) + 1;
    return ((1 << number_of_bits) - 1) ^ n;
}

// nCr Function (Combinatorial)
int nCr(int n, int r) {
    if (r > n) return 0;
    if (r == 0 || r == n) return 1;
    return nCr(n - 1, r - 1) + nCr(n - 1, r);
}

// String Utility Functions
string to_upper(string s) {
    transform(all(s), s.begin(), ::toupper);
    return s;
}

string to_lower(string s) {
    transform(all(s), s.begin(), ::tolower);
    return s;
}

bool is_palindrome(const string &s) {
    return equal(s.begin(), s.begin() + s.size()/2, s.rbegin());
}

// Comparator Function for Sorting Pairs by Sum
static bool compsum(pii a, pii b) {
    return (a.first + a.second < b.first + b.second);
}

int calcH(int r,int c,pii dest){
    // 4-directional grid -> Manhattan distance
    return abs(r-dest.F)+abs(c-dest.S);
    // 8-directional -> Diagonal: max(dr,dc) or dr+dc+(sqrt(2)-2)*min(dr,dc)
    // Any direction -> Euclidean: sqrt((r-dest.F)^2+(c-dest.S)^2)
}

int aStarGrid(vector<vi>&grid,pii src,pii dest){
    int n=grid.size();
    int m=grid[0].size();
    if(!grid[src.F][src.S]||!grid[dest.F][dest.S]) return -1;

    // g value (best actual cost from src)
    vector<vi>dist(n,vi(m,1e9));
    // openList = pq storing {f, {row, col}} where f = g + h
    priority_queue<pair<int,pii>,vector<pair<int,pii>>,greater<pair<int,pii>>>pq;

    dist[src.F][src.S]=0;
    pq.push({calcH(src.F,src.S,dest),src});

    int delrow[]={-1,1,0,0};
    int delcol[]={0,0,-1,1};

    while(pq.size()){
        int f=pq.top().F;
        int row=pq.top().S.F;
        int col=pq.top().S.S;
        pq.pop();

        // skip stale entry (better path to this cell already found)
        if(f>dist[row][col]+calcH(row,col,dest)) continue;
        if(row==dest.F&&col==dest.S) return dist[row][col];

        for(int i=0;i<4;i++){
            int nrow=row+delrow[i];
            int ncol=col+delcol[i];
            if(nrow>=0&&nrow<n&&ncol>=0&&ncol<m&&grid[nrow][ncol]==1){
                int gNew=dist[row][col]+1;
                if(gNew<dist[nrow][ncol]){
                    dist[nrow][ncol]=gNew;
                    int hNew=calcH(nrow,ncol,dest);
                    int fNew=gNew+hNew;
                    pq.push({fNew,{nrow,ncol}});
                }
            }
        }
    }
    return -1;
    /*
    What is given: 2D grid (1=open, 0=blocked), src cell, dest cell.
    - openList = pq sorted by smallest f = g + h.
    - What if smallest-f path hits a wall/dead end?
      It just gets popped off pq and adds no neighbors. All the OTHER open cells
      are still sitting inside pq — so the next loop automatically tries the
      second-smallest f, third-smallest f, etc., until it finds a way around!
    - Only when pq becomes empty is dest truly unreachable (returns -1).
    - If h=0 everywhere, A* literally becomes Dijkstra!
    - If destination is UNKNOWN (or you need distances to ALL nodes), you can't compute h ->
      A* has no advantage over Dijkstra (only faster when target is known and h points toward it).
    - Same exact idea works on a general weighted graph (just replace grid neighbors with adj[node]).
    - Check dest on POP (not on push) so weighted/8-dir grids always stay optimal.
    Time complexity will be O((V+E) log V) worst case (way faster in practice!)
    Space complexity will be O(V)
    */
}

void solve() {
    
}

int main() {
    fast_io;
    TESTS;
    return 0;
}