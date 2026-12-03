// https://www.acmicpc.net/problem/1600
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
    int r, c, dimension;
};

/*
 * 문제 아이디어
 *
 * 1. k 차원 BFS
 *
 */

int k, w, h, dir[4][2] = dir4, specific_dir[8][2] = {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2}, {1, -2}, {1, 2}, {2, -1}, {2, 1}};
vvi board;
vector<vvi> visited;

void check()
{
    for (int d = 0; d < k + 1; d++)
    {
        for (int i = 0; i < h; i++)
        {
            for (int j = 0; j < w; j++)
            {
                cout << visited[i][j][d] << " ";
            }
            cout << endl;
        }
        cout << endl;
    }
}

void bfs()
{
    queue<point> q;
    q.push({0, 0, 0});
    visited[0][0][0] = 1;
    while (!q.empty())
    {
        point curr = q.front();
        q.pop();
        for (const auto &d : dir)
        {
            int nr = curr.r + d[0];
            int nc = curr.c + d[1];
            if (board_condition(nr, nc, h, w) && board[nr][nc] == 0)
            {
                if (!visited[nr][nc][curr.dimension] && visited[nr][nc][curr.dimension] <= visited[curr.r][curr.c][curr.dimension])
                {
                    visited[nr][nc][curr.dimension] = visited[curr.r][curr.c][curr.dimension] + 1;
                    q.push({nr, nc, curr.dimension});
                }
            }
        }
        if (curr.dimension < k)
        {
            for (const auto &d : specific_dir)
            {
                int nr = curr.r + d[0];
                int nc = curr.c + d[1];
                if (board_condition(nr, nc, h, w) && board[nr][nc] == 0)
                {
                    if (!visited[nr][nc][curr.dimension + 1] && visited[nr][nc][curr.dimension + 1] <= visited[curr.r][curr.c][curr.dimension])
                    {
                        visited[nr][nc][curr.dimension + 1] = visited[curr.r][curr.c][curr.dimension] + 1;
                        q.push({nr, nc, curr.dimension + 1});
                    }
                }
            }
        }
    }
}

int main()
{
    FASTIO;
    cin >> k >> w >> h;
    V2DINPUT(board, h, w);
    visited.resize(h, vvi(w, vi(k + 1, 0)));
    bfs();
    int result = INT32_MAX;
    for (int i = 0; i < k + 1; i++)
    {
        if (visited[h - 1][w - 1][i] != 0)
        {
            result = min(visited[h - 1][w - 1][i] - 1, result);
        }
    }

    // check();
    if (result == INT32_MAX)
    {
        cout << -1;
    }
    else
    {
        cout << result;
    }

    return 0;
}
