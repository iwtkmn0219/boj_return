// https://www.acmicpc.net/problem/5427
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
    int r, c, time;
};

/*
 * 문제 아이디어
 *
 * 1. 각 초마다 불이 번지고
 * 2. 사람이 이동할 수 있도록 한다.
 * 2.1 사람이 이동하는 과정은 잔상이 남는 것 처럼 진행하며
 * 2.2 현재의 잔상과 과거의 잔상을 구분한다.
 * 2.3 현재의 잔상은 죽으면 안된다.
 * 2.4 과거의 잔상은 죽어도 된다.
 *
 */

int tc, dir[4][2] = dir4;

void fire_splash(queue<point> &q, int time, int n, int m, vvi &board)
{
    while (!q.empty())
    {
        int cr = q.front().r;
        int cc = q.front().c;
        int ctime = q.front().time;
        if (ctime != time)
            break;
        q.pop();
        for (const auto &d : dir)
        {
            int nr = cr + d[0];
            int nc = cc + d[1];
            if (board_condition(nr, nc, n, m) && (board[nr][nc] == 11 || board[nr][nc] == 29))
            {
                board[nr][nc] = 7;
                q.push({nr, nc, ctime + 1});
            }
        }
    }
}

int this_is_basic_implant(queue<point> &q, int time, int n, int m, vvi &board)
{
    int flag = true;
    while (!q.empty())
    {
        int cr = q.front().r;
        int cc = q.front().c;
        int ctime = q.front().time;
        if (ctime != time)
            break;
        q.pop();
        for (const auto &d : dir)
        {
            int nr = cr + d[0];
            int nc = cc + d[1];
            if (!board_condition(nr, nc, n, m))
                return 2;
            if (board[nr][nc] == 11)
            {
                flag = false;
                board[nr][nc] = 29;
                q.push({nr, nc, ctime + 1});
            }
        }
    }
    if (flag)
        return 1;
    return 0;
}

int main()
{
    FASTIO;
    cin >> tc;
    while (tc--)
    {
        int n, m, time = 1;
        queue<point> fire_q, implant_q;
        cin >> m >> n;
        vvi board(n), visited(n, vi(m, 0));
        for (int i = 0; i < n; i++)
        {
            string tmp;
            cin >> tmp;
            for (int j = 0; j < m; j++)
            {
                if (tmp[j] == '*')
                {
                    fire_q.push({i, j, 1});
                }
                else if (tmp[j] == '@')
                {
                    implant_q.push({i, j, 1});
                }
                board[i].PB(tmp[j] - '#');
            }
        }
        // V2DOUTPUT(board);
        int ex_flag = 0;
        while (true)
        {
            fire_splash(fire_q, time, n, m, board);
            ex_flag = this_is_basic_implant(implant_q, time, n, m, board);
            if (ex_flag > 0)
            {
                break;
            }
            time++;
        }
        if (ex_flag == 1)
        {
            cout << "IMPOSSIBLE" << endl;
        }
        else
        {
            cout << time << endl;
        }
    }

    return 0;
}
