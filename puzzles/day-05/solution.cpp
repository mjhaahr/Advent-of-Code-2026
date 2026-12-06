#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <numeric>
#include <string>
#include <unordered_set>
#include <vector>
using namespace std;

int handleButton(int val, string& button)
{
    // Figure out which style of button
    switch (button[0])
    {
        case '*':
            val *= static_cast<uint64_t>(button[1] - '0');
            break;

        case '/':
            val /= static_cast<uint64_t>(button[1] - '0');
            break;

        case 'o':
            val = stoi(std::format("{:o}", val));
            break;

        case 'b':
            val /= 10;
            break;

        default:
            // From observation all numbers are single digit
            if (button.size() == 1)
            {
                val *= 10;
                val += static_cast<uint64_t>(button[0] - '0');
            }
            else
            {
                string asStr = to_string(val);
                for (char& c : asStr)
                {
                    if (c == button[0])
                    {
                        c = button[3];
                    }
                }
                val = stoi(asStr);
            }
            break;
    }

    return val;
}

struct buttonHash
{
    template <typename T1, typename T2> std::size_t operator()(const std::pair<T1, T2>& p) const noexcept
    {
        std::size_t h1 = std::hash<T1>{}(p.first);
        std::size_t h2 = std::hash<T2>{}(p.second);
        // Standard Boost-style hash combine to avoid symmetry collisions
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

unordered_set<pair<int, string>, buttonHash> memo;

/**
 * Part 2:
 * For each button:
 *  - check if val > 9999
 *  - If so, return
 *  - else add to set
 *    - and apply each other button
 */
void recursiveSolve(int val, string& button, vector<string>& buttons, unordered_set<int>& nums, int depth, bool part2)
{
    // Only Part2 uses the memoization
    if (part2)
    {
        if (memo.contains({val, button}))
        {
            return;
        }
        memo.emplace(val, button);
    }
    // Depth rules exist for Part 1
    else if (depth > 2)
    {
        return;
    }

    val = handleButton(val, button);

    if (val > 9999)
    {
        return;
    }
    nums.emplace(val);

    for (string& button : buttons)
    {
        recursiveSolve(val, button, buttons, nums, depth + 1, part2);
    }
}

void puzzle(char* input, bool part2)
{
    ifstream fp(input, ios_base::in);

    if (!fp.is_open())
    {
        cerr << "Failed to open: " << input << '\n';
        cerr << "Reason: " << strerror(errno) << '\n';
        return;
    }

    vector<string> buttons;

    string button;

    // Find the buttons by looping over the line
    string line;
    getline(fp, line);
    for (char c : line)
    {
        // If '[' is seen, button has started, clear the string
        if (c == '[')
        {
            button.clear();
        }
        // If ']', button is done, add to the list of buttons
        else if (c == ']')
        {
            buttons.push_back(button);
        }
        // If not a space, it's a character in the button, add the charcter to the existing button
        else if (c != ' ')
        {
            button += (c);
        }
    }

    unordered_set<int> nums;

    for (string& button : buttons)
    {
        recursiveSolve(0, button, buttons, nums, 0, part2);
    }

    // Sum the values
    int score = accumulate(nums.begin(), nums.end(), 0ULL);

    cout << score << '\n';
}

int main(int argc, char* argv[])
{
    // Expect 2 arguments beyond the caller: input file and part number
    if (argc == 3)
    {
        puzzle(argv[1], argv[2][0] == '2');
    }
    else
    {
        cerr << "Error: Expected 2 arguments, got: " << (argc - 1) << '\n';
    }

    return 0;
}
