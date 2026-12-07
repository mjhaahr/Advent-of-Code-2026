#include <cstring>
#include <fstream>
#include <iostream>
#include <ranges>
#include <regex>
#include <string>
#include <unordered_map>
using namespace std;

string stringPoint(pair<int, int>& p, bool withBrackets = true)
{
    if (withBrackets)
    {
        return format("[{},{}]", p.first, p.second);
    }
    else
    {
        return format("{},{}", p.first, p.second);
    }
}

class Direction
{
  public:
    Direction(string name, string point1, string point2) : name_(name), point1_(point1), point2_(point2), isFrom_(false)
    {
    }

    Direction(string name, int dx, int dy, string point) : name_(name), point1_(point), dx_(dx), dy_(dy), isFrom_(true)
    {
    }

    // Applys the direction if possible, if not returns false
    // And adds itself to the map of points
    bool applyDirection(unordered_map<string, pair<int, int>>& points)
    {
        if (isFrom_)
        {
            // Gaurd for dependent point not being in the map
            if (!points.contains(point1_))
            {
                return false;
            }
            auto [x, y] = points[point1_];
            points[name_] = {x + dx_, y + dy_};
        }
        else
        {
            // Guard for dependent points not being in the map
            if (!points.contains(point1_) || !points.contains(point2_))
            {
                return false;
            }
            auto [x1, y1] = points[point1_];
            auto [x2, y2] = points[point2_];
            points[name_] = {(x1 + x2) / 2, (y1 + y2) / 2};
        }

        return true;
    }

    string to_string() const
    {
        if (isFrom_)
        {
            return format("{} - FROM: [{},{}] {}", name_, dx_, dy_, point1_);
        }
        else
        {
            return format("{} - BETWEEN: {} and {}", name_, point1_, point2_);
        }
    }

    string name_;
    string point1_ = "";
    string point2_ = "";
    int dx_ = 0;
    int dy_ = 0;

    bool isFrom_;
};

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

    regex pattern(R"((\w+) is ((at (\d+),(\d+))|(between (\w+) and (\w+))|(([+-]\d+),([+-]\d+) from (\w+))))");
    std::smatch match;
    // Match Notes:
    // 1: Point Name
    // 2: Direction
    // 3: AT style
    // 4: AT x
    // 5: AT y
    // 6: BETWEEN style
    // 7: BETWEEN P1
    // 8: BETWEEN P2
    // 9: FROM style
    // 10: FROM dx
    // 11: FROM dy
    // 12: FROM point

    unordered_map<string, pair<int, int>> points;
    deque<Direction> dirs;

    // Loop over file, line by line
    while (getline(fp, line))
    {
        if (std::regex_search(line, match, pattern))
        {
            // Figure out which style
            if (match[3].matched)
            {
                // Parse the point
                points[match[1].str()] = {stoi(match[4].str()), stoi(match[5].str())};
            }
            else if (match[6].matched)
            {
                dirs.emplace_back(match[1].str(), match[7].str(), match[8].str());
            }
            else if (match[9].matched)
            {
                dirs.emplace_back(match[1].str(), stoi(match[10].str()), stoi(match[11].str()), match[12].str());
            }
        }
    }

    // Attempt to apply the points while the list exists or until SHOVEL is found
    while (!dirs.empty() && !points.contains("SHOVEL"))
    {
        Direction current = dirs.front(); // Access the first element
        dirs.pop_front();                 // Remove it

        // Try to apply it, if couldn't, add it to the end
        if (!current.applyDirection(points))
        {
            dirs.push_back(current);
        }
    }

    cout << stringPoint(points["SHOVEL"], false) << '\n';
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
