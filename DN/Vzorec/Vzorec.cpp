#include <iostream>
#include <vector>

using namespace std;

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
