#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <queue>
#include <ranges>
#include <regex>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

void bfs(int start, unordered_map<int, vector<int>>& cells, vector<int>& distances)
{
    queue<int> toSearch;

    distances[start - 1] = 0;
    toSearch.push(start);

    // While there are still cells to search
    while (!toSearch.empty())
    {
        // Get the next cell
        int curr = toSearch.front();
        toSearch.pop();
        int dist = distances[curr - 1] + 1;

        // Look at its neighbors
        for (int neighbor : cells[curr])
        {
            if (distances[neighbor - 1] == -1)
            {
                distances[neighbor - 1] = dist; // Save the updated distance
                toSearch.push(neighbor);
            }
        }
    }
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

    // Cells and what they are connected to
    unordered_map<int, vector<int>> cells;

    // Regex to pull all the digits out of the string
    regex pattern(R"((\d+))");

    // Loop over file, line by line
    while (getline(fp, line))
    {
        auto begin = sregex_iterator(line.begin(), line.end(), pattern);
        auto end = sregex_iterator();

        std::vector<int> nums;

        // Extract the cells
        for (auto number = begin; number != end; ++number)
        {
            nums.push_back(stoi(number->str()));
        }

        // Find the pairs in the entry and build the cell entries
        for (size_t i = 1; i < nums.size(); ++i)
        {
            // First element in the list is the key, pair it with the rest
            cells[nums[0]].emplace_back(nums[i]);
            cells[nums[i]].emplace_back(nums[0]);
        }
    }

    // Find the corners, cells where the list of connected cells is length 2
    vector<int> corners;
    for (int cell : cells | views::keys)
    {
        if (cells[cell].size() == 2)
        {
            corners.push_back(cell);
        }
    }

    // Run BFS 4 times, from each corner to the rest of the map, finding their distances
    vector<int> init(cells.size(), -1);
    array<vector<int>, 4> distances{init, init, init, std::move(init)};
    for (int corner = 0; corner < 4; corner++)
    {
        bfs(corners[corner], cells, distances[corner]);
    }

    // Find each cell's worst corner
    vector<int> maxDists(cells.size(), -1);
    for (int cell : cells | views::keys)
    {
        int maxDist = 0;
        for (int corner = 0; corner < 4; corner++)
        {
            if (distances[corner][cell - 1] > maxDist)
            {
                maxDist = distances[corner][cell - 1];
            }
            maxDists[cell - 1] = maxDist;
        }
    }

    // Find the cell ID for the best worst
    int score = 1;
    int currBest = maxDists[score - 1];
    for (int cell : cells | views::keys)
    {
        if (maxDists[cell - 1] < currBest)
        {
            currBest = maxDists[cell - 1];
            score = cell;
        }
    }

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
