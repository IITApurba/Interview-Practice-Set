#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <array>
#include <iomanip>
using namespace std;

/// Structure to record a trade action (buy or sell) and its price and date.
struct TradeAction
{
    string date;
    string action; // "BUY" or "SELL"
    double price;
};

int main(int argc, char *argv[])
{
    // Fast I/O setup (optional)
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    string filename = "BTC_prices.csv"; // default input file
    if (argc > 1)
    {
        filename = argv[1];
    }
    ifstream fin(filename);
    if (!fin.is_open())
    {
        cerr << "Error opening file: " << filename << "\n";
        return 1;
    }
    // Expect CSV with Date, Price (assuming daily closing price per line)
    string header;
    if (!getline(fin, header))
    {
        cerr << "Error reading data (file empty)\n";
        return 1;
    }
    // If first line contains headers (e.g., "Date,Price"), detect and skip it
    if (header.find("Date") != string::npos || header.find("date") != string::npos)
    {
        // Already read header line, so continue to next line for data
    }
    else
    {
        // If no header, use this line as data
        string line = header;
        header.clear();
        // We'll process this line below by pushing it back
        fin.seekg(0);
    }

    // Read historical price data from CSV file
    vector<string> dates;
    vector<double> prices;
    string line;
    while (getline(fin, line))
    {
        if (line.size() == 0)
            continue;
        stringstream ss(line);
        string dateStr, priceStr;
        if (!getline(ss, dateStr, ','))
            continue;
        if (!getline(ss, priceStr, ','))
            continue;
        try
        {
            double price = stod(priceStr);
            dates.push_back(dateStr);
            prices.push_back(price);
        }
        catch (const exception &e)
        {
            // If parsing fails (e.g., non-numeric price), skip the line
            continue;
        }
    }
    fin.close();

    int n = prices.size();
    if (n == 0)
    {
        cerr << "No price data loaded.\n";
        return 1;
    }
    double initial_cash = 10000.0; // Example initial budget (can be adjusted)
    int maxHoldings = 1;           // Max number of asset units to hold (1 in our model)

    // Dynamic programming state arrays:
    // dp[i][state] holds max profit at end of day i for each state:
    // state 0 = not holding stock (no position), state 1 = holding stock, state 2 = just sold (cooldown)
    // We use -1e12 as negative infinity for impossible states.
    // prev_state[i][state] stores the argmax choice to reconstruct path.
    // dp and prev_state are sized for n days.
    vector<array<double, 3>> dp(n);
    vector<array<int, 3>> prev_state(n);

    // Initialize day 0 states
    dp[0][0] = 0.0;       // noStock on day0: no transaction, profit 0
    prev_state[0][0] = 0; // started with no stock (itself)
    if (initial_cash >= prices[0])
    {
        dp[0][1] = -prices[0]; // hasStock on day0: buy one unit, spend price[0]
        prev_state[0][1] = 0;  // came from noStock state (we bought at day0)
    }
    else
    {
        dp[0][1] = -1e12; // can't afford to buy, mark impossible
        prev_state[0][1] = 0;
    }
    dp[0][2] = -1e12; // justSold on day0: impossible (can't sell without prior hold)
    prev_state[0][2] = -1;

    // DP state transition recurrence:
    for (int i = 1; i < n; ++i)
    {
        // State 0: noStock (not holding at end of day i)
        // Either carry over no-hold from prev day, or come from a sale yesterday
        double opt0_a = dp[i - 1][0]; // option A: no action (was noStock on i-1)
        double opt0_b = dp[i - 1][2]; // option B: was justSold on i-1, cooldown ends -> now noStock
        if (opt0_a >= opt0_b)
        {
            dp[i][0] = opt0_a;
            prev_state[i][0] = 0; // came from noStock state of previous day
        }
        else
        {
            dp[i][0] = opt0_b;
            prev_state[i][0] = 2; // came from justSold state of previous day
        }

        // State 1: hasStock (holding at end of day i)
        // Either continue holding from prev day, or buy today from noStock
        double opt1_a = dp[i - 1][1]; // option A: already had stock (no action)
        double opt1_b = -1e12;
        if (dp[i - 1][0] != -1e12 && initial_cash >= prices[i])
        {
            opt1_b = dp[i - 1][0] - prices[i]; // option B: buy today (prev noStock minus price cost)
        }
        if (opt1_a >= opt1_b)
        {
            dp[i][1] = opt1_a;
            prev_state[i][1] = 1; // came from hasStock state (held through)
        }
        else
        {
            dp[i][1] = opt1_b;
            prev_state[i][1] = 0; // came from noStock state (we bought on day i)
        }

        // State 2: justSold (sold on day i, so not holding by end of day i and in cooldown)
        // Only possible if we had stock until yesterday and sell today
        double opt2 = -1e12;
        if (dp[i - 1][1] != -1e12)
        {
            opt2 = dp[i - 1][1] + prices[i]; // sell today: profit = prev hadStock + current price
        }
        dp[i][2] = opt2;
        prev_state[i][2] = 1; // previous state must have been hasStock
    }

    // Determine best final state (we want to end with no stock ideally)
    int last = n - 1;
    int final_state;
    if (dp[last][0] >= dp[last][2])
    {
        final_state = 0; // better to end with noStock
    }
    else
    {
        final_state = 2; // better to have sold on last day
    }
    double final_profit = dp[last][final_state];

    // Reconstruct trade actions by backtracking through prev_state:
    vector<TradeAction> trade_history;
    int state = final_state;
    for (int i = last; i >= 0; --i)
    {
        if (state == 2)
        { // justSold state at day i
            // previous state was hasStock (we sold on day i)
            TradeAction ta;
            ta.date = dates[i];
            ta.action = "SELL";
            ta.price = prices[i];
            trade_history.push_back(ta);
            // previous state for i (before selling) was hasStock on i-1:
            state = 1; // move to hasStock for previous day
        }
        else if (state == 1)
        { // hasStock state at day i
            // If prev_state indicates we came from noStock, it means we bought on day i
            if (prev_state[i][1] == 0)
            {
                TradeAction ta;
                ta.date = dates[i];
                ta.action = "BUY";
                ta.price = prices[i];
                trade_history.push_back(ta);
                // set state to noStock for previous day (we came from noStock at i-1)
                state = 0;
            }
            else
            {
                // came from hasStock (held asset through day i, no transaction on day i)
                state = 1;
            }
        }
        else if (state == 0)
        { // noStock state at day i
            // If came from justSold, it means day i had no trade and was cooldown after a sell on i-1
            // If came from noStock, it means no trade happened on day i or i-1.
            state = prev_state[i][0];
            // (either remains 0 or becomes 2 depending on prev_state, indicating move to previous day)
        }
        else
        {
            // Should not happen for our defined states
            state = prev_state[i][state];
        }
        // Move to previous day (loop decrements i)
    }
    reverse(trade_history.begin(), trade_history.end()); // reverse to chronological order

    // Output results:
    cout.setf(std::ios::fixed);
    cout.precision(2);
    cout << "Initial capital: $" << initial_cash << "\n";
    cout << "Final capital (assuming all profits realized): $" << (initial_cash + final_profit) << "\n";
    cout << "Total Profit: $" << final_profit << "\n";
    double roi = (final_profit / initial_cash) * 100.0;
    cout << "Return on Investment (ROI): " << roi << "%\n";
    cout << "Number of trades executed: " << trade_history.size() << " (";
    int buy_count = 0, sell_count = 0;
    for (const auto &ta : trade_history)
    {
        if (ta.action == "BUY")
            buy_count++;
        if (ta.action == "SELL")
            sell_count++;
    }
    cout << buy_count << " BUY, " << sell_count << " SELL)\n";
    cout << "Trade history:\n";
    for (const auto &ta : trade_history)
    {
        cout << ta.date << " - " << ta.action << " at $" << ta.price << "\n";
    }

    return 0;
}
