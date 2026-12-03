// https://www.acmicpc.net/problem/16234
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
    int r, c;
};

/*
 * 문제 아이디어
 *
 * 1. BFS + Union-find
 *
 */

int n, L, R, dir[4][2] = dir4;
vvi board;

int merge_country(vvi &visited, int r, int c)
{
    int country_size = 1, country_sum = 0;
    queue<point> q, re_q;
    q.push({r, c});
    re_q.push({r, c});
    visited[r][c] = 1;
    country_sum += board[r][c];
    while (!q.empty())
    {
        point curr = q.front();
        q.pop();
        for (const auto &d : dir)
        {
            int nr = curr.r + d[0];
            int nc = curr.c + d[1];
            if (board_condition(nr, nc, n, n) && !visited[nr][nc])
            {
                int value = abs(board[curr.r][curr.c] - board[nr][nc]);
                if (value >= L && value <= R)
                {
                    visited[nr][nc] = 1;
                    q.push({nr, nc});
                    re_q.push({nr, nc});
                    country_size++;
                    country_sum += board[nr][nc];
                }
            }
        }
    }

    while (!re_q.empty())
    {
        board[re_q.front().r][re_q.front().c] = country_sum / country_size;
        re_q.pop();
    }

    return country_size;
}

int main()
{
    // FASTIO;
    cin >> n >> L >> R;
    V2DINPUT(board, n, n);

    int time = 0;
    while (true)
    {
        int flag = 1;
        vvi visited(n, vi(n, 0));

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (!visited[i][j])
                    flag = max(flag, merge_country(visited, i, j));
            }
        }
        // V2DOUTPUT(board);
        // WATCH(flag);

        if (flag == 1)
            break;
        else
            time++;
    }
    cout << time;

    return 0;
}
