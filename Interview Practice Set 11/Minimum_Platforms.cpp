
#include <bits/stdc++.h>
using namespace std;

int MinimumPlatforms(vector<pair<int, int>> &trains)
{
    // Complete the function
    int n = trains.size();
    vector<int> arrival(n), departure(n);
    for (int i = 0; i < n; i++)
    {
        arrival[i] = trains[i].first;
        departure[i] = trains[i].second;
    }
    sort(arrival.begin(), arrival.end());
    sort(departure.begin(), departure.end());

    int platforms_needed = 1, max_platforms = 1;

    int i = 1, j = 0;
    while (i < n && j < n)
    {
        if (arrival[i] <= departure[j])
        {   // arive chota ha dept se
            // mathlab ek train a gayi dusri leave karne se pehle
            // to platforms ki zarurat badh gayi
            platforms_needed++;
            i++; // move to next arrival
        }
        else
        {
            // agar arrival[i] > departure[j]
            // matlab ek train leave ho gayi hai
            // to platforms ki zarurat kam ho gayi

            platforms_needed--;
            j++;    // move to next departure
        }
        max_platforms = max(max_platforms, platforms_needed);
    }


    return max_platforms;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    vector<pair<int, int>> trains;

    for (int i = 0; i < n; i++)
    {
        int s, t;
        cin >> s >> t;
        trains.push_back({s, t});
    }

    cout << MinimumPlatforms(trains) << '\n';
}
