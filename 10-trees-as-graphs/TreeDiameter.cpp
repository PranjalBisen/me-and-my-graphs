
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

pii bfsFarthest(int start,vector<vi>&adj){
    int n=adj.size();
    vi dist(n,-1);
    queue<int>q;
    dist[start]=0;
    q.push(start);
    int farNode=start,maxDist=0;
    while(q.size()){
        int it=q.front();
        q.pop();
        for(auto node:adj[it]){
            if(dist[node]==-1){
                dist[node]=dist[it]+1;
                q.push(node);
                if(dist[node]>maxDist){
                    maxDist=dist[node];
                    farNode=node;
                }
            }
        }
    }
    return {farNode,maxDist};
}

int diameterTwoBFS(vector<vi>&adj){
    int n=adj.size();
    if(n<=1) return 0;
    // BFS 1 from any node (0): if multiple nodes tie for farthest, ANY one of them works!
    pii a=bfsFarthest(0,adj);
    // BFS 2 from that farthest node gives the exact diameter
    pii b=bfsFarthest(a.F,adj);
    return b.S;
    /*
    2-BFS Trick:
    - Run BFS from any node -> grab ANY node A tied for farthest distance.
    - Run BFS from A -> distance to farthest node B is guaranteed to be the diameter!
    - Also gives you the actual two diameter endpoints (a.F and b.F) for free.
    - Note: requires edge weights >= 0 (for negative weights, use the DP version below!).
    Time complexity: O(n)
    Space complexity: O(n)
    */
}

int dfsDiam(int node,int parent,vector<vi>&adj,int &ans){
    int best1=0,best2=0;
    for(auto it:adj[node]){
        if(it==parent) continue;
        int h=1+dfsDiam(it,node,adj,ans);
        if(h>best1){
            best2=best1;
            best1=h;
        }
        else if(h>best2){
            best2=h;
        }
    }
    // longest path bending through `node` = top 2 deepest branches
    ans=max(ans,best1+best2);
    return best1;
}

int diameterDP(vector<vi>&adj){
    int n=adj.size();
    if(n<=1) return 0;
    int ans=0;
    dfsDiam(0,-1,adj,ans);
    return ans;
    /*
    DP Trick (1 DFS!):
    - Every path in a tree has ONE highest node (its turning point / LCA).
    - For each node, combine its 2 deepest downward branches: best1 + best2.
    - Works even with NEGATIVE edge weights (2-BFS fails on negative weights!).
    Time complexity: O(n)
    Space complexity: O(n)
    */
}

void solve() {
    
}

int main() {
    fast_io;
    TESTS;
    return 0;
}