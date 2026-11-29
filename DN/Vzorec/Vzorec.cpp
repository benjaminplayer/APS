#include <iostream>
#include <vector>

using namespace std;


/*void parse(const string& mask, const string& str)
{
    auto const mask_len = mask.length(), t_len = str.length(); // -1 ker je space tudi pobrisan

    //dp[mask_len+1][t_len+1]
    vector<vector<int> > dp(mask_len + 1, vector<int>(t_len + 1, -1)); // grid of ints init to -1

    for (int i = 0; i <= mask_len; i++)
    {
        for (int j = 0; j <= t_len; j++)
        {
            // cases za kamor je ali maska ali string prazen
            // else if: prazen string je lahko valid samo ce je v maski *
            if (i == 0) dp[i][j] = j;
            else if (j == 0) dp[i][j] = (mask[i - 1] == '*' && dp[i - 1][0] == 0) ? dp[i - 1][0] : -1;

            // ce je popolno ujemanje ali pa je znak na maski enak ?
            else if (mask[i - 1] == str[j - 1] || mask[i - 1] == '?') dp[i][j] = dp[i - 1][j - 1];
            else if (mask[i - 1] == '*') dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            else dp[i][j] = -1;
        }
    }

    int best_start, best_end = best_start = INT_MAX;
    for (int j = 1; j <= t_len; j++)
    {
        if (dp[mask_len][j] != -1 && dp[mask_len][j] < j)
        {
            const int start = dp[mask_len][j];
            const int end = j-1;

            if (start < best_start)
            {
                best_start = start;
                best_end = end;
            }
            if (start == best_start && end < best_end) best_end = end;

        }
    }

    if (best_start == INT_MAX || best_end == INT_MAX) cout << -1 << '\n';
    else cout << best_start << ' ' << best_end << '\n';

}*/


void parse(const string& mask, const string& str)
{
    const int m = mask.size(), n = str.size();
    constexpr int INF = INT_MAX;

    // dp[i][j] = smallest start s such that mask[0..i) matches str[s..j), or INF
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, INF));
    for (int j = 0; j <= n; j++) dp[0][j] = j;   // empty mask prefix matches empty substring at j

    for (int i = 1; i <= m; i++)
    {
        for (int j = 0; j <= n; j++)
        {
            const char c = mask[i - 1];
            if (c == '*')
                dp[i][j] = min(dp[i - 1][j], j > 0 ? dp[i][j - 1] : INF);
            else if (j > 0 && (c == '?' || c == str[j - 1]))
                dp[i][j] = dp[i - 1][j - 1];
            // else stays INF
        }
    }

    int bestStart = INF, bestEnd = INF;
    for (int j = 1; j <= n; j++)
    {
        int s = dp[m][j];
        if (s != INF && s < j && s < bestStart)   // s < j => non-empty substring
        {
            bestStart = s;
            bestEnd = j - 1;                       // inclusive end index
        }
    }

    if (bestStart == INF) cout << -1 << '\n';
    else cout << bestStart << ' ' << bestEnd << '\n';
}

int main(int argc, char *argv[])
{
    int n;
    cin >> n;

    string mask, t;

    for (int i = 0; i < n; i++)
    {
        cin >> mask >> t;
        parse(mask,t); // read the current line
    }

    cout << endl;
    return 0;
}
