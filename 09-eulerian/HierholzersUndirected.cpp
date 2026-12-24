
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

void dfs(int node,vector<vector<pii>>&adj,vi &used,vi &path){
    while(adj[node].size()){
        int it=adj[node].back().F;
        int id=adj[node].back().S;
        adj[node].pop_back();
        if(used[id]) continue;
        // skip if this exact edge was already used from the other side!
        used[id]=1;
        dfs(it,adj,used,path);
    }
    path.push_back(node); 
}

vi hierholzerUndirected(int n,vector<pii>&edges){
    int m=edges.size();
    if(m==0) return {};

    // store {neighbor, edgeId} so both directions share the same `used[id]` flag!
    vector<vector<pii>>adj(n);
    vi deg(n,0);
    for(int i=0;i<m;i++){
        int u=edges[i].F,v=edges[i].S;
        adj[u].push_back({v,i});
        adj[v].push_back({u,i});
        deg[u]++;
        deg[v]++;
    }

    // check undirected Eulerian condition: 0 odd (circuit) or 2 odd (path)
    int odd=0,start=-1;
    for(int i=0;i<n;i++){
        if(deg[i]%2==1){
            odd++;
            start=i;
        }
    }
    if(odd!=0&&odd!=2){
        cout<<"No Eulerian path/circuit"<<endl;
        return {};
    }

    // if circuit (odd==0), start from any node that has at least 1 edge
    if(start==-1){
        for(int i=0;i<n;i++){
            if(deg[i]>0){
                start=i;
                break;
            }
        }
    }

    vi used(m,0),path;
    dfs(start,adj,used,path);

    // if we didn't use ALL edges, some edges were in a disconnected component!
    if((int)path.size()!=m+1){
        cout<<"No Eulerian path/circuit (disconnected)"<<endl;
        return {};
    }

    reverse(all(path));
    return path;
    /*
    Undirected Eulerian Path / Circuit using Hierholzer's:
    - Circuit: 0 nodes with odd degree.
    - Path:    exactly 2 nodes with odd degree (they are forced start and end!).
    - Only twist vs Directed: every undirected edge appears TWICE (in adj[u] and adj[v]),
      so tag each edge with an `edgeId` and skip if `used[id]` is already 1!
    - Cleanly handles parallel edges AND self-loops too.
    - path.size() == m+1 automatically verifies all edges are connected.
    Time complexity: O(V+E)
    Space complexity: O(V+E)
    */
}

void solve() {
    
}

int main() {
    fast_io;
    TESTS;
    return 0;
}