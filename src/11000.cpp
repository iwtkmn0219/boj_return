// https://www.acmicpc.net/problem/11000
#include <bits/stdc++.h>
#define endl "\n"
#define INF 1e18
#define dir4 {{-1, 0}, {0, 1}, {1, 0}, {0, -1}}
#define dir8 {{-1, 0}, {-1, 1}, {0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, -1}}
#define board_condition(row, col, n, m) (row >= 0 && row < n && col >= 0 && col < m)
#define FASTIO cin.tie(0), cout.tie(0), ios::sync_with_stdio(0)
#define F first
#define S second
#define PB push_back
#define REP(i, a, b) for (int i = a; i < b; i++)
#define SORT(x) sort(x.begin(), x.end())
#define REV(x) reverse(x.begin(), x.end())
#define UNIQUE(x) x.erase(unique(x.begin(), x.end()), x.end())
#define VINPUT(v, n) \
    REP(i, 0, n)     \
    {                \
        int tmp;     \
        cin >> tmp;  \
        v.PB(tmp);   \
    }
#define VOUTPUT(v)                               \
    REP(i, 0, v.size()) { cout << v[i] << " "; } \
    cout << endl
#define VOUTPUTENDL(v)                            \
    REP(i, 0, v.size()) { cout << v[i] << endl; } \
    cout << endl
#define V2DINPUT(v, n, m) \
    REP(i, 0, n)          \
    {                     \
        vi tmpv;          \
        REP(j, 0, m)      \
        {                 \
            int tmp;      \
            cin >> tmp;   \
            tmpv.PB(tmp); \
        }                 \
        v.PB(tmpv);       \
    }
#define V2DOUTPUT(v)                                       \
    REP(i, 0, v.size())                                    \
    {                                                      \
        REP(j, 0, v[i].size()) { cout << v[i][j] << " "; } \
        cout << endl;                                      \
    }                                                      \
    cout << endl
#define WATCH(x) cout << #x << " : " << x << endl
#define DEBUG(x) cout << "DB - " << x << endl
#define PRINT(x) cout << x << endl
#define NVOUTPUT(x)
#define NV2DOUTPUT(x)
#define NWATCH(x)
#define NDEBUG(x)
#define NPRINT(x)

using namespace std;

typedef long long ll;
typedef vector<int> vi;
typedef vector<vi> vvi;
typedef vector<string> vs;
typedef pair<int, int> pi;
struct point
{
    int x, y, idx;
};

/*
 * 문제 아이디어
 *
 *
 */

int n;
vector<point> v, v2;
vi visited;

bool compare(const point &a, const point &b)
{
    if (a.y == b.y)
        return a.x < b.x;
    return a.y < b.y;
}

bool compare2(const point &a, const point &b)
{
    if (a.x == b.x)
        return a.y < b.y;
    return a.x < b.x;
}

int find_next_class(int x)
{
    int s = 0, e = n - 1;
    while (s + 1 < e)
    {
        int m = (s + e) / 2;

        if (v2[m].x < x)
        {
            s = m;
        }
        else
        {
            e = m;
        }
    }
    if (v2[e].x < x)
        return -1;
    while (visited[v2[e].idx] == 1)
    {
        e++;
        if (e == n)
        {
            return -1;
        }
    }
    return v2[e].idx;
}

int main()
{
    FASTIO;

    cin >> n;
    for (int i = 0; i < n; i++)
    {
        int s, t;
        cin >> s >> t;
        v.PB({s, t, 0});
    }
    visited.resize(n + 1, 0);
    sort(v.begin(), v.end(), compare);
    for (int i = 0; i < n; i++)
    {
        v[i].idx = i;
    }
    v2 = v;
    sort(v2.begin(), v2.end(), compare2);

    int cnt = 0;
    for (int i = 0; i < n; i++)
    {
        if (visited[i] == 0)
        {
            cnt++;
            int idx = i;
            visited[i] = 1;
            while (true)
            {
                int next_idx = find_next_class(v[idx].y);
                if (next_idx == -1)
                    break;
                idx = next_idx;
                visited[idx] = 1;
            }
        }
    }
    cout << cnt;

    return 0;
}
