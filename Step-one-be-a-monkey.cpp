#include <bits/stdc++.h>
#include <ciso646>
#include <queue>
#define DEBUG true
#define um unordered_map
#define om map
#define int long long
#define ll __int128
const int inf = 0x3f3f3f3f3f3f3f3fLL;
#define endl '\n'
using namespace std;
const int MOD = 998244353;
const int oi = 0; //toggle 0 for 0-index, toggle 1 for 1-index, toggle n for n-index
vector<int> factors;
vector<int> e1, sub;
vector<bool> visited, visited1;
vector<vector<int>> adj, connection;
vector<int> ans;
bool good = true;
int find(vector<int> &e, int x){
    return e[x] < 0 ? x : e[x] = find(e, e[x]);
    }
    void unite(vector<int> &e, int a, int b){
        a = find(e, a), b = find(e, b);
            if(a == b){
                    return;
                        }
                            if(e[a] > e[b]){
                                    swap(a, b);
                                        }
                                            e[a] += e[b];
                                                e[b] = a;
                                                }

                                                struct dsu{
                                                    vector<int> e;
                                                        dsu(int n){
                                                                e = vector<int>(n + 1, -1);
                                                                    }
                                                                        int get(int x){
                                                                                return e[x] < 0 ? x : e[x] = get(e[x]);
                                                                                    }
                                                                                        bool same_set(int a, int b){
                                                                                                return get(a)== get(b);
                                                                                                    }
                                                                                                        int size(int x){
                                                                                                                return -e[get(x)];
                                                                                                                    }
                                                                                                                        bool unite(int x, int y){
                                                                                                                                x = get(x), y = get(y);
                                                                                                                                        if(x == y){
                                                                                                                                                    return false;
                                                                                                                                                            }
                                                                                                                                                                    if(e[x] > e[y]){
                                                                                                                                                                                swap(x, y);
                                                                                                                                                                                        }
                                                                                                                                                                                                e[x] += e[y];
                                                                                                                                                                                                        e[y] = x;
                                                                                                                                                                                                                return true;
                                                                                                                                                                                                                    }
                                                                                                                                                                                                                    };

                                                                                                                                                                                                                    struct bin{ //Binary Indexed Tree / Fenwick Tree
                                                                                                                                                                                                                        /*
                                                                                                                                                                                                                            1 -> [1..1] -> 0001
                                                                                                                                                                                                                                2 -> [1..2] -> 0010
                                                                                                                                                                                                                                    3 -> [3..3] -> 0011
                                                                                                                                                                                                                                        4 -> [1..4] -> 0100
                                                                                                                                                                                                                                            5 -> [5..5] -> 0101
                                                                                                                                                                                                                                                6 -> [5..6] -> 0110
                                                                                                                                                                                                                                                    7 -> [7..7] -> 0111
                                                                                                                                                                                                                                                        8 -> [1..8] -> 1000
                                                                                                                                                                                                                                                            */
                                                                                                                                                                                                                                                                int n;
                                                                                                                                                                                                                                                                    vector<int> tree;
                                                                                                                                                                                                                                                                        bin(int n){
                                                                                                                                                                                                                                                                                this -> n = n;
                                                                                                                                                                                                                                                                                        tree = vector<int>(n + 1, 0);
                                                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                                                                void update(int i, int v){
                                                                                                                                                                                                                                                                                                        while(i <= n){
                                                                                                                                                                                                                                                                                                                    tree[i] += v;
                                                                                                                                                                                                                                                                                                                                i += i & -i; //i & -i gives the last set bit of i
                                                                                                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                                                                                                                int query(int i){
                                                                                                                                                                                                                                                                                                                                                        int sum = 0;
                                                                                                                                                                                                                                                                                                                                                                while(i > 0){
                                                                                                                                                                                                                                                                                                                                                                            sum += tree[i];
                                                                                                                                                                                                                                                                                                                                                                                        i -= i & -i; 
                                                                                                                                                                                                                                                                                                                                                                                                }
                                                                                                                                                                                                                                                                                                                                                                                                        return sum;
                                                                                                                                                                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                                                                                                                                                                                int range_query(int l, int r){
                                                                                                                                                                                                                                                                                                                                                                                                                        return query(r)- query(l - 1);
                                                                                                                                                                                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                                                                                                                                                                                            };

                                                                                                                                                                                                                                                                                                                                                                                                                            void sieve(){
                                                                                                                                                                                                                                                                                                                                                                                                                                vector<bool> prime(1e6 + 1, true);
                                                                                                                                                                                                                                                                                                                                                                                                                                    prime[0] = prime[1] = false;
                                                                                                                                                                                                                                                                                                                                                                                                                                        for(int i = 2; i <= 1e4; i++){
                                                                                                                                                                                                                                                                                                                                                                                                                                                if(prime[i]){
                                                                                                                                                                                                                                                                                                                                                                                                                                                            factors.push_back(i);
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        for(int j = i * i; j <= 1e4; j += i){
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        prime[j] = false;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                }
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                }

                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                class coord_dir{
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    public:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            int x;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    int y;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            vector<int> dir = {0, 0, 0, 0};
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            };

                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            void ldfs(int node, int pa, vector<bool> &visited, vector<vector<int>> &adj, int dop){   
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                visited[node] = true;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    sub[node] = 1;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        for(auto x : adj[node]){
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                if(!visited[x]){
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ldfs(x, node, visited, adj, dop + 1);
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        sub[node] += sub[x];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                }
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    }   

                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    bool acmp(const coord_dir &a, const coord_dir &b){
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        if(a.x == b.x){
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                return a.y < b.y;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        return a.x < b.x;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        }

                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        bool cmpy(const coord_dir &a, const coord_dir &b){
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            if(a.y == b.y){
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    return a.x < b.x;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            return a.y < b.y;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            }

                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            int formula(int x1, int y1, int x2, int y2, vector<vector<int>> &prefix){
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                return(int)prefix[x1][y1] + prefix[x2 + 1][y2 + 1] - prefix[x1][y2 + 1] - prefix[x2 + 1][y1];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                }

int state(char c){
    if(c == 'P'){
        return 0;
    }
    if(c == 'H'){
        return 1;
    }
    return 2;
}

struct ijsaddfgjasdg{
    int u;
    int w;
    int c;
};

bool cmp(const ijsaddfgjasdg &a, const ijsaddfgjasdg &b){
    return 0;
}
int dlkbasbsdaafsadlkflkafhksajhfkljfh(vector<ijsaddfgjasdg> &a, int d){
    int l = 0, r = a.size();
}
struct money{
    int x;
    int y;
    int len;
};

int find(int x, vector<int> &arr){
    return arr[x] == x ? x : arr[x] = find(arr[x], arr);
}
vector<int> cnt1(3e5, 0);
void dfs1(int node, int pa, vector<vector<int>> &adj, vector<int> &dp, um<int, int> &cnt, vector<int> &subtree){
    dp[node] = min(cnt[node], subtree[node]);
    if(adj[node].size() == 1 and pa != -1){
        return;
    }
    for(auto nei : adj[node]){
        if(nei == pa){
            continue;
        }
        dfs1(nei, node, adj, dp, cnt, subtree);
        dp[node] = min(subtree[node], dp[node] + dp[nei]);
    }
}
void dfs(int node, int pa, vector<vector<int>> &adj, int &leaves, vector<int> &subtree){
    if(adj[node].size() == 1 and pa != -1){
        leaves++;
        subtree[node] = 1;
        return;
    }
    for(auto nei : adj[node]){
        if(nei == pa){
            continue;
        }
        dfs(nei, node, adj, leaves, subtree);
        subtree[node] += subtree[nei];
    }
}

void dijkstra(int node, int pa, vector<bool> &vis, vector<vector<int>> &adj, vector<int> &ans, vector<int> &cow){
    ans[node] += cow[node];
    for(auto nei : adj[node]){
        if(pa == nei){
            continue;
        }
        dijkstra(nei, node, vis, adj, ans, cow);
        ans[node] += ans[nei];
    }
}

int floordiv(int a, int b){
    if(b == 0){
        return 0;
    }
    int q = a / b, r = a % b;
    if(r != 0 and((a < 0)!=(b < 0))){
        q--;
    }
    return q;
}

int trinum(int n){
    return n *(n + 1)/ 2;
}

vector<int> jettism_is_worst_donut_smp_trapper(int n){ //ilovecheese is optimized
    vector<bool> primes(n + 1, true);
    vector<int> prime(n + 1, 1);
    vector<int> prmes;
    primes[0] = primes[1] = false;
    prmes.push_back(1);
    for(int i = 2; i <= n; i++){
        if(primes[i]){
            prmes.push_back(i);
            prime[i] = i;
            for(int j = i * 2; j <= n; j += i){
                primes[j] = false;
                prime[j] = i;
            }
        }
    }
    for(int i = 0; i <= n; i++){
        //cout<<"["<<i<<"] = "<<prime[i]<<endl;
    }
    return prmes;
}

vector<int> doggie_is_better_streamer_than_dr_donut(vector<int> &spf, int n){ //use cheese first
    vector<int> ans;
    for(int i = 1; i * i <= n; i++){
        if(n % i == 0){
            ans.push_back(i);
        }
    }
    for(int i = ans.size() - 1; i >= 0; i--){
        if(n / ans[i] == ans[i]){
            continue;
        }
        ans.push_back(n / ans[i]);
    }
    return ans;
}

void i_love_cheese(vector<int> &spf){ //optimized jettism
    int n = spf.size();
    for(int i = 1; i < n; i++){
        spf[i] = i;
    }
    for(int i = 2; i * i < n; i++){
        for(int j = i * i; j < n; j += i){
            if(spf[j] == j){
                spf[j] = i;
            }
        }
    }
}

struct seg_tree{
    int n, sz;
    vector<int> seg;
    seg_tree(int n){
        this -> n = n;
        sz = 1;
        while(sz < n){
            sz <<= 1;
        }
        seg = vector<int> (2 * sz - 1, 0);
    }
    void initialize(vector<int> &arr, string &s){
        //seg.initialize(arr, s);
        int sz = 1;
        while(sz < n){
            sz <<= 1;
        }
        for(int i = 0; i < n; i++){
            seg[sz - 1 + i] = arr[i];
        }
        for(int i = sz - 2; i >= 0; i--){
            seg[i] = seg[i * 2 + 1] + seg[i * 2 + 2];
        }
    }
    int find(int node, int l, int r, int ql, int qr){//len starts at 0
        //seg.find(0, 0, n - 1, ql, qr);
        if(r < ql or l > qr){
            return 0;
        }
        if(ql <= l and r <= qr){
            return seg[node];
        }
        int mid = (l + r) / 2;
        int left = find(2 * node + 1, l, mid, ql, qr);
        int right = find(2 * node + 2, mid + 1, r, ql, qr);
        return left + right;
    }
    int change(int node, int l, int r, int ql, int qr){
        //seg.change(0, 0, n - 1, ql, qr);
        if(r < ql or l > qr){
            return 0;
        }
        if(ql <= l and r <= qr and l == r){
            seg[node] = seg[node] + 1;
            return seg[node];
        }
        int mid = (l + r) / 2;
        change(2 * node + 1, l, mid, ql, qr);
        change(2 * node + 2, mid + 1, r, ql, qr);
        seg[node] = seg[node * 2 + 1] + seg[node * 2 + 2];
        return seg[node];
    }
};

int bans, cans;

int ternary(int l, int r, int mode, int a, int b, int c, int cnt){
    if(r - l <= 2){
        int ans = l;
        for(int i = l + 1; i <= r; i++){
            if(mode == 2){
                int cur = abs((cnt * i) - c);
                int anscnt = abs((cnt * ans) - c);
                if(cur < anscnt){
                    ans = i;
                }
            }
            else if(mode == 1){
                int cur = abs((cnt * i) - b) + ternary(i, ceil(1e5 / cnt), 2, a, b, c, cnt);
                int anscnt = abs((cnt * ans) - b) + ternary(ans, ceil(1e5 / cnt), 2, a, b, c, cnt);
                if(cur < anscnt){
                    ans = i;
                }
                cans = ans;
            }
            else{
                int cur = abs(i - a) + ternary(1, ceil(1e5 / i), 1, a, b, c, i);
                int anscnt = abs(ans - a) + ternary(1, ceil(1e5 / ans), 1, a, b, c, ans);
                if(cur < anscnt){
                    ans = i;
                }
                bans = ans;
            }
            return ans;
        }
    }
    int m1 = l + (r - l) / 3;
    int m2 = r - (r - l) / 3;
    int cntm1, cntm2;
    if(mode == 2){
        cntm1 = abs((cnt * m1) - c);
        cntm2 = abs((cnt * m2) - c);
    }
    else if(mode == 1){
        cntm1 = abs((cnt * m1) - b) + ternary(m1, ceil(1e5 / cnt), 2, a, b, c, cnt);
        cntm2 = abs((cnt * m2) - b) + ternary(m2, ceil(1e5 / cnt), 2, a, b, c, cnt);
    }
    else{
        cntm1 = abs(m1 - a) + ternary(1, ceil(1e5 / cnt), 1, a, b, c, m1);
        cntm2 = abs(m2 - a) + ternary(1, ceil(1e5 / cnt), 1, a, b, c, m2);
    }
    if(cntm1 < cntm2){
        return ternary(l, m2, mode, a, b, c, cnt);
    }
    return ternary(m1, r, mode, a, b, c, cnt);
}

vector<int> special_input(int n){
    int a, b, c, x;
    cin>>x>>a>>b>>c;
    vector<int> arr = {0, x};
    for(int i = 2; i <= n; i++){
        int d = (arr[i - 1] * a + b) % c;
        arr.push_back(d);
    }
    return arr;
}

struct ilikecheese{
    int l;
    int r;
};

struct hamorcheese{
    int nume;
    int denom;
    int idx;
};

int trinuma(int n){
    return (n * (n + 1)) / 2;
}

void debug(int &n, vector<int> &arr){
    random_device rd; // non-deterministic seed
    mt19937 gen(rd()); // Mersenne Twister engine
    uniform_int_distribution<> distribn(2, 10);
    n = distribn(gen);
    cout<<n<<endl;
    arr.resize(n);
    for(int i = 0; i < n; i++){
        uniform_int_distribution<> distribarr(1, 10);
        arr[i] = distribarr(gen);
        cout<<arr[i]<<" ";
    }
    cout<<endl;
    cout<<"----Output----"<<endl;
}

int intceil(int n, int k){
    if(n % k == 0){
        return n / k;
    }
    return n / k + 1;
}

vector<int> checker(int n, int m, vector<int> &arri){
    vector<int> check(m), arr = arri;
    for(int i = 0; i < n; i++){
        //cin>>arr[i];
        arr[i] %= m;
        arr[i] += m;
    }
    for(int i = 0; i < m; i++){
        int cnt = 0;
        for(int j = 0; j < n; j++){
            int a = arr[j] - i;
            a %= m;
            cnt += min(a, m - a);
        }
        check[i] = cnt;
    }
    return check;
}

bool division_check(int a, int b, int c, int d){
    //returns a / b >? c / d
    bool rev = false;
    if(b == 0){
        cout<<"b error"<<endl;
        return false;
    }
    if(d == 0){
        cout<<"d error"<<endl;
        return false;
    }
    while(true){
        int d1 = a / b;
        int d2 = c / d;
        if(d1 != d2){
            return rev ? d1 < d2 : d1 > d2;
        }
        a %= b;
        c %= d;
        if(a == 0 or c == 0){
            if(a == 0 and c == 0){
                return false;
            }
            return rev ? (a == 0) : (c == 0);
        }
        swap(a, b);
        swap(c, d);
        rev = !rev;
    }
}

signed main(){//delicious: https://github.com/cs4fun-classRepos/thu6pm/blob/main/template/acm.md
    if(DEBUG){
        freopen("test.in", "r", stdin);
        freopen("test.out", "w", stdout);
    }
    else{
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);
    }
    int n, m;
    cin>>n>>m;
    vector<int> arr(n);
    for(int i = 0; i < n; i++){
        cin>>arr[i];
    }
    int ans = 0;
    bool good = true;
    int i = 0;
    while(i < n){
        int use = -1;
        for(int j = min(n - 1, i + m - 1); j >= max(0ll, i - m + 1); j--){
            if(arr[j] == 1){
                use = j;
                continue;
            }
        }
        if(use == -1){
            good = false;
            break;
        }
        ans++;
        i = use + m;
    }
    cout<<(good ? ans : -1)<<endl;
}
