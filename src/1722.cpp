// https://www.acmicpc.net/problem/1722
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
 * 1. 2진수 알고리즘과 비슷함
 * 2. 2 대신 팩토리얼을 사용하는 방식으로 진행
 *
 */

int n, order;

long long factorial[21] = {
    1,
    1,
    2,
    6,
    24,
    120,
    720,
    5040,
    40320,
    362880,
    3628800,
    39916800,
    479001600,
    6227020800,
    87178291200,
    1307674368000,
    20922789888000,
    355687428096000,
    6402373705728000,
    121645100408832000,
    2432902008176640000,
};

int get_my_position(int visited, int x)
{
    int position = 0;
    for (int i = 1; i <= n; i++)
    {
        if ((visited & (1 << i)) == 0)
        {
            if (i == x)
                break;
            position++;
        }
    }
    return position;
}

int get_number(int visited, int dest_idx)
{
    int idx = 0;
    for (int i = 1; i <= n; i++)
    {
        if ((visited & (1 << i)) == 0)
        {
            if (idx == dest_idx)
            {
                return i;
            }
            idx++;
        }
    }
}

vi get_sequence(long long x)
{
    int bit = 0;
    vi result;
    for (int i = n - 1; i >= 0; i--)
    {
        int code = 0;
        if (x >= factorial[i])
        {
            code = x / factorial[i];
            x %= factorial[i];
        }
        result.PB(get_number(bit, code));
        bit |= (1 << result.back());
    }
    return result;
}

int main()
{
    FASTIO;

    cin >> n >> order;
    if (order == 1)
    {
        long long x;
        cin >> x;
        x--;
        VOUTPUT(get_sequence(x));
    }
    else
    {
        int bit = 0;
        long long result = 0;
        vi v;
        VINPUT(v, n);

        for (int i = 0; i < n; i++)
        {
            int curr_position = get_my_position(bit, v[i]);
            long long value = curr_position * (factorial[n - i - 1]);
            result += (long long)value;
            // WATCH(v[i]);
            // WATCH(curr_position);
            // WATCH(value);
            bit |= (1 << v[i]);
        }

        cout << result + 1;
    }

    return 0;
}
