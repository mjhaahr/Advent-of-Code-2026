#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <ranges>
#include <string>
#include <unordered_set>
using namespace std;

struct BitPackedPairHash
{
    std::size_t operator()(const std::pair<uint32_t, uint32_t>& p) const noexcept
    {
        uint64_t packed = (static_cast<uint64_t>(p.first) << 32) | p.second;
        return std::hash<uint64_t>{}(packed);
    }
};

unordered_set<pair<uint32_t, uint32_t>, BitPackedPairHash> points;
array<pair<uint32_t, uint32_t>, 3> testPoints;

bool testSquare()
{
    // Check if the set contains the points (early return if it doesn't)
    for (pair<uint32_t, uint32_t> newPoint : testPoints)
    {
        if (!points.contains(newPoint))
        {
            return false;
        }
    }

    return true;
}

void populateSquare(uint32_t x, uint32_t y, uint32_t d)
{
    testPoints[0] = {x + d, y};
    testPoints[1] = {x, y + d};
    testPoints[2] = {x + d, y + d};
}

void populateRotation(uint32_t x, uint32_t y, uint32_t d, uint32_t r)
{
    testPoints[0] = {x + d - r, y + r};
    testPoints[1] = {x - r, y + d - r};
    testPoints[2] = {x + d - 2 * r, y + d};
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

    uint32_t row = 0;
    uint32_t maxX = 0;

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

    uint32_t maxY = row - 1;

    // Initialize a score accumulator
    uint64_t squares = 0;

    /**
     * To Find the Squares:
     * Part 1:
     * 1. Look at each point
     * 2. From current x and y to edge, whichever is smaller, let that distance be D
     * 3. Check if there is a point in the set for [(x, y), (x + D, y), (x, y + D), (x + D, y + D)]
     * 4. If those 4 points exist, this is a square
     *
     * Part 2:
     * Do the Part 1 solution
     * Then try each possible rotated square for a given point
     */

    for (pair<uint32_t, uint32_t> point : points)
    {
        auto [x, y] = point;

        // Find distance to edge
        uint32_t deltaX = maxX - x;
        uint32_t deltaY = maxY - y;

        // Pick the smaller delta if part 1 and larger delta if part 2 (rotation doesn't perfectly fit)
        uint32_t delta = part2 ? max(deltaX, deltaY) : min(deltaX, deltaY);

        // Only find the squares if the delta is greater than zero
        if (delta > 0)
        {
            // Find all deltas between 1 and delta (inclusive)
            for (uint32_t d = 1; d <= delta; d++)
            {
                // Make the new points in the square for the given delta
                populateSquare(x, y, d);
                // Check if the set of points contains the given square
                if (testSquare())
                {
                    squares++;
                }

                // If it's part 2, try the rotations (only possible for d > 1)
                if (part2 && d > 1)
                {
                    // Try all possible rotations for the given delta
                    for (uint32_t r = 1; r <= (d - 1); r++)
                    {
                        // Create new points
                        populateRotation(x, y, d, r);

                        if (testSquare())
                        {
                            squares++;
                        }
                    }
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
