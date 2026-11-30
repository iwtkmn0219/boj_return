// https://www.acmicpc.net/problem/1260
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
    int x, y;
};

/*
 * 문제 아이디어
 *
 * 1. 그냥 DFS, BFS
 *
 */

int n, m, v;
vvi board;

void dfs(vi &visited, int curr_node, vi &result)
{
    visited[curr_node] = 1;
    result.PB(curr_node);
    for (const auto &nn : board[curr_node])
    {
        if (visited[nn] == 0)
        {
            dfs(visited, nn, result);
        }
    }
}

vi bfs(int curr_node)
{
    queue<int> q;
    vi visited(n + 1, 0), result;
    q.push(curr_node);
    visited[curr_node] = 1;
    result.PB(curr_node);
    while (!q.empty())
    {
        int cn = q.front();
        q.pop();
        for (const auto &nn : board[cn])
        {
            if (visited[nn] == 0)
            {
                q.push(nn);
                visited[nn] = 1;
                result.PB(nn);
            }
        }
    }
    return result;
}

int main()
{
    FASTIO;

    cin >> n >> m >> v;
    board.resize(n + 1);

    for (int i = 0; i < m; i++)
    {
        int x, y;
        cin >> x >> y;
        board[x].PB(y);
        board[y].PB(x);
    }

    for (int i = 0; i < board.size(); i++)
    {
        SORT(board[i]);
    }

    vi dfs_visited(n + 1, 0);
    vi dfs_result;
    dfs(dfs_visited, v, dfs_result);
    VOUTPUT(dfs_result);
    VOUTPUT(bfs(v));

    return 0;
}
