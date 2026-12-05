#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <numeric>
#include <string>
#include <unordered_set>
#include <vector>
using namespace std;

// From observation, all numerical buttons are 0-9
int handleButtons(vector<string> buttons)
{
    int out = 0;

    for (string button : buttons)
    {
        // Figure out which style of button
        switch (button[0])
        {
            case '*':
                out *= static_cast<uint64_t>(button[1] - '0');
                break;

            case '/':
                out /= static_cast<uint64_t>(button[1] - '0');
                break;

            case 'o':
                out = stoi(std::format("{:o}", out));
                break;

            case 'b':
                out /= 10;
                break;

            default:
                // From observation all numbers are single digit
                if (button.size() == 1)
                {
                    out *= 10;
                    out += static_cast<uint64_t>(button[0] - '0');
                }
                else
                {
                    string asStr = to_string(out);
                    for (char& c : asStr)
                    {
                        if (c == button[0])
                        {
                            c = button[3];
                        }
                    }
                    out = stoi(asStr);
                }
                break;
        }
    }
    return out;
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

    // find all possible button presses (1-3), not having cartesian_product in C++23 is annoying
    // Length 1
    for (size_t i = 0; i < buttons.size(); i++)
    {
        nums.emplace(handleButtons({buttons[i]}));
    }

    // Length 2 (with replacement)
    for (size_t i = 0; i < buttons.size(); i++)
    {
        for (size_t j = 0; j < buttons.size(); j++)
        {
            nums.emplace(handleButtons({buttons[i], buttons[j]}));
        }
    }

    // Length 3 (with replacement)
    for (size_t i = 0; i < buttons.size(); i++)
    {
        for (size_t j = 0; j < buttons.size(); j++)
        {
            for (size_t k = 0; k < buttons.size(); k++)
            {
                nums.emplace(handleButtons({buttons[i], buttons[j], buttons[k]}));
            }
        }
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
