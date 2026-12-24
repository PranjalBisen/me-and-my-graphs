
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

void dfs(int node,int &timer,vector<vi>&adj,vi &tin,vi &low,vi &onStack,stack<int>&st,vector<vi>&sccs){
    tin[node]=low[node]=timer++;
    st.push(node);
    onStack[node]=1;

    for(auto it:adj[node]){
        if(tin[it]==-1){
            dfs(it,timer,adj,tin,low,onStack,st,sccs);
            low[node]=min(low[node],low[it]);
        }
        else if(onStack[it]){
            // only consider back-edges to nodes STILL on the active stack!
            low[node]=min(low[node],tin[it]);
        }
    }

    // couldn't reach any older node => `node` is the entry/head of this SCC!
    if(low[node]==tin[node]){
        vi comp;
        while(true){
            int x=st.top();
            st.pop();
            onStack[x]=0;
            comp.push_back(x);
            if(x==node) break;
        }
        sccs.push_back(comp);
    }
}

vector<vi> tarjanSCC(vector<vi>&adj){
    int n=adj.size();
    vi tin(n,-1),low(n,-1),onStack(n,0);
    stack<int>st;
    vector<vi>sccs;
    int timer=0;
    for(int i=0;i<n;i++){
        if(tin[i]==-1){
            dfs(i,timer,adj,tin,low,onStack,st,sccs);
        }
    }
    return sccs;
    /*
    Same goal as Kosaraju, but in 1 DFS pass (NO reversed graph needed!).
    - tin[node]: when we FIRST visited node (discovery time).
    - low[node]: oldest (smallest tin) node still on the stack that node can reach.
    - onStack[it]: stops us from accidentally using a cross-edge into an ALREADY-FINISHED SCC!
    - When low[node]==tin[node]: node can't loop back to anyone older, so it's the HEAD of its SCC.
      Pop from stack until you pop `node` itself — those popped nodes form 1 exact SCC!
    - Bonus: sccs are produced in REVERSE condensation topo order (opposite of Kosaraju).
    Time complexity: O(V+E)
    Space complexity: O(V) (no revAdj!)
    */
}

void solve() {
    
}

int main() {
    fast_io;
    TESTS;
    return 0;
}