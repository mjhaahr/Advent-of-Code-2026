#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <ranges>
#include <string>
#include <unordered_map>
using namespace std;

int64_t convertStep(char step)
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

int64_t calcDist(int64_t curr, int64_t next)
{
    // Early escape for them being the same
    if (curr == next)
    {
        return 6;
    }
    // modulo distance between numbers
    int64_t diff = (((next - curr) % 6) + 6) % 6;
    return diff;
}

void puzzle(char* input, bool part2)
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
    int64_t distance = 0;

    // Get the program, it's just one line
    getline(fp, program);

    // Always start at 0 (for red)
    int64_t currPos = 0;

    if (!part2)
    {
        // Part 1 is the simple solution, just "run" the program
        for (char step : program)
        {
            int64_t adjStep = convertStep(step);

            distance += calcDist(currPos, adjStep);

            currPos = adjStep;
        }
    }
    else
    {
        // Part 2: calculate the frequency of each, then pick the "furthest" next option, starting with red
        // Distance is just the number of each (-1) * 6 + distance between colors
        // Store the number of times each position is seen
        unordered_map<int64_t, int64_t> counts;
        for (char step : program)
        {
            counts[convertStep(step)]++;
        }

        // Add that the start position is one of the spaces
        counts[currPos]++;

        // Repeat until we're complete (no more possible steps)
        while (true)
        {
            // Calculate all the times it's the same
            distance += (counts[currPos] - 1) * 6;

            // Remove the current location from the list of possibles
            counts.erase(currPos);

            // Check if we're done (no more possible steps)
            if (counts.empty())
            {
                break;
            }

            // Find which remaining candidate is the furthest distance
            int next = -1;
            int64_t maxDist = -1;
            for (int candidate : views::keys(counts))
            {
                int64_t dist = calcDist(currPos, candidate);
                if (dist > maxDist)
                {
                    maxDist = dist;
                    next = candidate;
                }
            }

            distance += maxDist;
            currPos = next;
        }
    }

    cout << distance << '\n';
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
