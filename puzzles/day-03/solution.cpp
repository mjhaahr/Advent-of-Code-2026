#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <ranges>
#include <set>
#include <string>
using namespace std;

bool containsSquare(tuple<unsigned, unsigned> point, unsigned delta, set<tuple<unsigned, unsigned>> points)
{
    auto [x, y] = point;

    // Make the new points
    tuple<unsigned, unsigned> newPoints[3] = {{x + delta, y}, {x, y + delta}, {x + delta, y + delta}};

    // Check if the set contains the points (early return if it doesn't)
    for (tuple<unsigned, unsigned> newPoint : newPoints)
    {
        if (!points.contains(newPoint))
        {
            return false;
        }
    }

    return true;
}

void puzzle(char* input, bool part2)
{
    ifstream fp(input, ios_base::in);
    string line;

    if (!fp.is_open())
    {
        cerr << "Failed to open: " << input << '\n';
        cerr << "Reason: " << strerror(errno) << '\n';
        return;
    }

    set<tuple<unsigned, unsigned>> points;
    unsigned row = 0;
    unsigned maxX = 0;

    // Loop over file, line by line
    while (getline(fp, line))
    {
        // Ignore the multiple re-assignment, that's fine
        maxX = line.length() - 1;
        for (auto [col, val] : line | views::enumerate)
        {
            if (val == '#')
            {
                points.emplace(col, row);
            }
        }
        row++;
    }

    unsigned maxY = row - 1;

    // Initialize a score accumulator
    uint64_t squares = 0;

    /**
     * To Find the Squares:
     * 1. Look at each point
     * 2. From current x and y to edge, whichever is smaller, let that distance be D
     * 3. Check if there is a point in the set for [(x, y), (x + D, y), (x, y + D), (x + D, y + D)]
     * 4. If those 4 points exist, this is a square
     */

    for (tuple<unsigned, unsigned> point : points)
    {
        auto [x, y] = point;

        // Find distance to edge
        unsigned deltaX = maxX - x;
        unsigned deltaY = maxY - y;

        // Pick the smallest
        unsigned delta = min(deltaX, deltaY);

        // Only find the squares if the delta is greater than zero
        if (delta > 0)
        {
            for (unsigned d = 1; d <= delta; d++)
            {
                // Find all deltas between 1 and delta (inclusive)
                // Check if the set of points contains the given square
                if (containsSquare(point, d, points))
                {
                    squares++;
                }
            }
        }
    }

    cout << squares << '\n';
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
