// https://www.acmicpc.net/problem/14888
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
 * 1. 모든 경우 탐색
 *
 */

int n, maxi = -1e9, mini = 1e9;
vi v, operators, tmp_result;
vvi op_results;

void make_op_results(int visited, vi &result)
{
    if (visited == (1 << (n - 1)) - 1)
    {
        // DEBUG("push back result");
        vi tmp = result;
        // VOUTPUT(tmp);
        op_results.PB(result);
        return;
    }
    for (int i = 0; i < n - 1; i++)
    {
        if (visited & (1 << i))
            continue;
        result.PB(operators[i]);
        make_op_results(visited | (1 << i), result);
        result.pop_back();
    }
}

int main()
{
    FASTIO;
    cin >> n;
    VINPUT(v, n);
    for (int i = 0; i < 4; i++)
    {
        int tmp;
        cin >> tmp;
        for (int j = 0; j < tmp; j++)
        {
            operators.PB(i);
        }
    }
    // operators를 통해 모든 경우의 수를 만들고, 적용하기
    // DEBUG("make_op_results");
    make_op_results(0, tmp_result);
    // DEBUG("make_op_results: Finished");

    // V2DOUTPUT(op_results);

    for (const auto &e : op_results)
    {
        int result = v[0];
        for (int i = 0; i < e.size(); i++)
        {
            if (e[i] == 0)
            {
                result += v[i + 1];
            }
            else if (e[i] == 1)
            {
                result -= v[i + 1];
            }
            else if (e[i] == 2)
            {
                result *= v[i + 1];
            }
            else
            {
                result /= v[i + 1];
            }
        }
        // WATCH(result);
        maxi = max(result, maxi);
        mini = min(result, mini);
    }

    cout << maxi << endl;
    cout << mini << endl;

    return 0;
}
