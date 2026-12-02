#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <iterator>
#include <ranges>
#include <regex>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

int convertStep(char step)
{
    switch (step)
    {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
        default:
            return -1;
    }
}

int calcDist(int curr, int next)
{
    // Early escape for them being the same
    if (curr == next)
    {
        return 6;
    }
    // modulo distance between numbers
    int diff = (((next - curr) % 6) + 6) % 6;
    return diff;
}

void puzzle(char *input, bool part2)
{
    ifstream fp(input, ios_base::in);
    string program;

    if (!fp.is_open())
    {
        cerr << "Failed to open: " << input << '\n';
        cerr << "Reason: " << strerror(errno) << '\n';
        return;
    }

    // Initialize a score accumulator
    uint64_t distance = 0;

    // Get the program, it's just one line
    getline(fp, program);

    int currPos = 0;

    for (char step : program)
    {
        int adjStep = convertStep(step);

        distance += calcDist(currPos, adjStep);

        currPos = adjStep;
    }

    cout << distance << '\n';
}

int main(int argc, char *argv[])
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
