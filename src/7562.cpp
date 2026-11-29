// https://www.acmicpc.net/problem/7562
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
 * 1. board DP
 *
 */

int tc, dir[8][2] = {{1, 2}, {2, 1}, {2, -1}, {1, -2}, {-1, 2}, {-1, -2}, {-2, 1}, {-2, -1}};

void bfs(int n, int x, int y, vvi &board)
{
    queue<pi> q;
    q.push({x, y});
    board[x][y] = 1;
    while (!q.empty())
    {
        int cr = q.front().F;
        int cc = q.front().S;
        q.pop();
        for (const auto &d : dir)
        {
            int nr = cr + d[0];
            int nc = cc + d[1];
            if (board_condition(nr, nc, n, n) && board[nr][nc] == 0)
            {
                board[nr][nc] = board[cr][cc] + 1;
                q.push({nr, nc});
            }
        }
    }
}

int main()
{
    FASTIO;

    cin >> tc;
    while (tc--)
    {
        int n, r, c, dest_r, dest_c;
        vvi board;
        cin >> n;
        cin >> r >> c;
        cin >> dest_r >> dest_c;
        if (r == dest_r && c == dest_c)
        {
            cout << 0 << endl;
            continue;
        }
        board.resize(n, vi(n, 0));
        bfs(n, r, c, board);
        // V2DOUTPUT(board);
        cout << board[dest_r][dest_c] - 1 << endl;
    }

    return 0;
}
