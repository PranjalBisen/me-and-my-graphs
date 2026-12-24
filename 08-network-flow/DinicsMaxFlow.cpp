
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

struct Edge{
    int to,rev;
    ll cap;
};

void addEdge(int u,int v,ll cap,vector<vector<Edge>>&adj){
    if(u==v) return;
    // forward pipe + hidden reverse (undo) pipe starting at cap 0
    Edge fwd={v,(int)adj[v].size(),cap};
    Edge bwd={u,(int)adj[u].size(),0};
    adj[u].push_back(fwd);
    adj[v].push_back(bwd);
}

bool bfs(int s,int t,vector<vector<Edge>>&adj,vi &level){
    fill(all(level),-1);
    queue<int>q;
    level[s]=0;
    q.push(s);
    while(q.size()){
        int it=q.front();
        q.pop();
        for(auto &e:adj[it]){
            if(e.cap>0&&level[e.to]==-1){
                level[e.to]=level[it]+1;
                q.push(e.to);
            }
        }
    }
    return level[t]!=-1;
}

ll dfs(int node,int t,ll pushed,vector<vector<Edge>>&adj,vi &level,vi &ptr){
    if(pushed==0||node==t) return pushed;
    // current-arc optimization: `int &i=ptr[node]` skips dead edges permanently in this BFS phase!
    for(int &i=ptr[node];i<(int)adj[node].size();i++){
        Edge &e=adj[node][i];
        if(e.cap==0||level[e.to]!=level[node]+1) continue;
        ll tr=dfs(e.to,t,min(pushed,e.cap),adj,level,ptr);
        if(tr==0) continue;
        e.cap-=tr;
        adj[e.to][e.rev].cap+=tr;
        return tr;
    }
    return 0;
}

ll dinicMaxFlow(int s,int t,vector<vector<Edge>>&adj){
    if(s==t) return 0;
    int n=adj.size();
    vi level(n),ptr(n);
    ll maxFlow=0;
    while(bfs(s,t,adj,level)){
        fill(all(ptr),0);
        while(ll pushed=dfs(s,t,INF,adj,level,ptr)){
            maxFlow+=pushed;
        }
    }
    return maxFlow;
    /*
    Water-pipe intuition:
    - Forward edge (u->v, cap): how much MORE water we can still push u->v.
    - Reverse edge (v->u, starts at 0): UNDO edge! Pushing f flow back along v->u cancels f flow
      we previously sent u->v, letting us reroute water to find a better global answer!
    - BFS builds a level graph (shortest hop layers using only edges with cap > 0).
    - DFS pushes flow ONLY forward (level[to] == level[node] + 1).
    - ptr[node] (current-arc) remembers where we left off so dead pipes aren't re-checked.
    - Repeat BFS + DFS until sink t is unreachable.
    - For undirected pipe of capacity cap: use addEdge(u,v,cap,adj) AND addEdge(v,u,cap,adj)
      (or set bwd.cap = cap instead of 0!).
    Time complexity: O(V^2 * E) worst case (O(E * sqrt(V)) for unit/bipartite matching!)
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