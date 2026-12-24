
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



void dfs1(int node,vi &vis,vector<vi>&adj,vi &order){
    vis[node]=1;
    for(auto it:adj[node]){
        if(!vis[it]){
            dfs1(it,vis,adj,order);
        }
    }
    order.push_back(node);
}

void dfs2(int node,vi &vis,vector<vi>&revAdj,vi &comp){
    vis[node]=1;
    comp.push_back(node);
    for(auto it:revAdj[node]){
        if(!vis[it]){
            dfs2(it,vis,revAdj,comp);
        }
    }
}

vector<vi> kosarajuSCC(vector<vi>&adj){
    int n=adj.size();
    vi vis(n,0),order;

    // step 1: post-order DFS to get finish order
    for(int i=0;i<n;i++){
        if(!vis[i]){
            dfs1(i,vis,adj,order);
        }
    }

    // step 2: reverse all edges
    vector<vi>revAdj(n);
    for(int i=0;i<n;i++){
        for(auto it:adj[i]){
            revAdj[it].push_back(i);
        }
    }

    // step 3: DFS on reversed graph in reverse finish order
    fill(all(vis),0);
    reverse(all(order));
    vector<vi>sccs;
    for(auto it:order){
        if(!vis[it]){
            vi comp;
            dfs2(it,vis,revAdj,comp);
            sccs.push_back(comp);
        }
    }
    return sccs;
    /*
    What is an SCC? A maximal island (directed graph) where every node can round-trip to every other node.
    - Step 1 (post-order): the node that finishes LAST is guaranteed to sit in a source SCC (SCC1 -> SCC2 -> SCC3).
    - Step 2 (reverse edges): flips bridges to SCC1 <- SCC2 <- SCC3 (inside each SCC, everyone still reaches everyone!).
    - Step 3 (DFS in reverse finish order): starting in SCC1 gets TRAPPED inside SCC1 — can't leak into SCC2!
      Each DFS call collects one exact SCC (bonus: sccs are already produced in condensation topo order!).
    Time complexity: O(V+E)
    Space complexity: O(V+E) (because of revAdj)
    */
}

void solve() {
    
}

int main() {
    fast_io;
    TESTS;
    return 0;
}