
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

void dfsBuild(int node,int parent,int d,vector<vi>&adj,vi &depth,vector<vi>&up,int LOG){
    depth[node]=d;
    up[node][0]=parent;
    // fill 2^k ancestor = jump 2^(k-1), then jump 2^(k-1) again!
    for(int k=1;k<LOG;k++){
        if(up[node][k-1]==-1){
            up[node][k]=-1;
        }
        else{
            up[node][k]=up[up[node][k-1]][k-1];
        }
    }
    for(auto it:adj[node]){
        if(it==parent) continue;
        dfsBuild(it,node,d+1,adj,depth,up,LOG);
    }
}

int lift(int node,int k,vector<vi>&up,int LOG){
    // jump up k steps using the binary bits of k
    for(int i=0;i<LOG;i++){
        if(k&(1<<i)){
            node=up[node][i];
            if(node==-1) return -1;
        }
    }
    return node;
}

int getLCA(int u,int v,vi &depth,vector<vi>&up,int LOG){
    // step 1: make u the deeper node
    if(depth[u]<depth[v]) swap(u,v);

    // step 2: lift u up so both are at the same depth
    u=lift(u,depth[u]-depth[v],up,LOG);

    // step 3: if they met already, v was an ancestor of u!
    if(u==v) return u;

    // step 4: jump both up together (big jumps first!) while still DIFFERENT
    for(int i=LOG-1;i>=0;i--){
        if(up[u][i]!=up[v][i]){
            u=up[u][i];
            v=up[v][i];
        }
    }

    // both sit exactly 1 step BELOW the LCA now
    return up[u][0];
}

void buildBinaryLifting(int root,vector<vi>&adj,vi &depth,vector<vi>&up,int &LOG){
    int n=adj.size();
    LOG=1;
    while((1<<LOG)<=n) LOG++;
    depth.assign(n,0);
    up.assign(n,vi(LOG,-1));
    dfsBuild(root,-1,0,adj,depth,up,LOG);
    /*
    Problem: answer many queries of "k-th ancestor of u" or "LCA(u, v)" in O(log n) each!
    - up[node][k] = 2^k-th ancestor of node (-1 if past the root).
    - Transition: up[node][k] = up[ up[node][k-1] ][k-1]  (two half-jumps!).
    - Any jump k is just a sum of powers of 2 (binary bits of k) -> at most LOG jumps!
    - Bonus: distance between u and v in tree = depth[u] + depth[v] - 2*depth[getLCA(u,v,...)]!
    Precompute: O(n log n) time, O(n log n) space
    Per query:  O(log n) time
    */
}

void solve() {
    
}

int main() {
    fast_io;
    TESTS;
    return 0;
}