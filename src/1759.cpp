// https://www.acmicpc.net/problem/1759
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
 *
 */

int l, c;
vector<char> mo;
vector<char> ja;

bool is_mo(char c)
{
    char mo_[5] = {'a', 'e', 'i', 'o', 'u'};
    for (const auto &m : mo_)
        if (m == c)
            return true;
    return false;
}

void select_alphabet(vector<char> &v, int curr, int cnt, string result, vs &results)
{
    if (result.length() == cnt)
    {
        results.PB(result);
        // WATCH(result);
        return;
    }
    if (curr >= v.size())
        return;
    for (int i = curr; i < v.size(); i++)
    {

        string tmp = result + v[i];
        select_alphabet(v, i + 1, cnt, tmp, results);
    }
}

vector<string> make_vector()
{
    vector<string> result;
    int m_cnt = 1;
    while (l - m_cnt >= 2 && m_cnt <= mo.size())
    {
        int j_cnt = l - m_cnt++;
        if (j_cnt > ja.size())
            continue;

        // WATCH(m_cnt - 1);
        // WATCH(j_cnt);
        // 선택하기
        vector<string> mo_v;
        vector<string> ja_v;
        select_alphabet(mo, 0, m_cnt - 1, "", mo_v);
        select_alphabet(ja, 0, j_cnt, "", ja_v);
        // 조합하기
        for (const auto &j : ja_v)
        {
            for (const auto &m : mo_v)
            {
                string s = j + m;
                SORT(s);
                result.PB(s);
            }
        }
    }
    return result;
}

int main()
{
    // FASTIO;
    cin >> l >> c;
    for (int i = 0; i < c; i++)
    {
        char tmp;
        cin >> tmp;
        if (is_mo(tmp))
            mo.PB(tmp);
        else
            ja.PB(tmp);
    }

    vector<string> result = make_vector();
    SORT(result);
    VOUTPUTENDL(result);
    return 0;
}
