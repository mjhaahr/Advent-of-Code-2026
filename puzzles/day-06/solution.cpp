#include <array>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <mdspan>
#include <queue>
#include <ranges>
#include <regex>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace std;

#define DEBUG

void bfs(int start, unordered_map<int, vector<int>>& cells, unordered_map<int, int>& distances)
{
    queue<int> toSearch;

    distances[start] = 0;
    toSearch.push(start);

    // While there are still cells to search
    while (!toSearch.empty())
    {
        // Get the next cell
        int curr = toSearch.front();
        toSearch.pop();
        int dist = distances[curr] + 1;

        // Look at its neighbors
        for (int neighbor : cells[curr])
        {
            if (!distances.contains(neighbor))
            {
                distances[neighbor] = dist; // Save the updated distance
                toSearch.push(neighbor);
            }
        }
    }
}

void printGrid(const std::vector<int>& grid, int sideLen)
{
    std::mdspan grid_view(grid.data(), sideLen, sideLen);

    for (int r = 0; r < grid_view.extent(0); ++r)
    {
        for (int c = 0; c < grid_view.extent(1); ++c)
        {
            std::cout << grid_view[r, c] << (c + 1 < sideLen ? "\t" : "");
        }
        std::cout << '\n';
    }
}

int getIndex(int x, int y, int sideLen)
{
    return (sideLen * y + x);
}

pair<int, int> getCoords(int idx, int sideLen)
{
    int x = idx % sideLen;
    int y = idx / sideLen;
    return {x, y};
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
    string score;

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

    if (!part2)
    {
        // Run BFS 4 times, from each corner to the rest of the map, finding their distances
        array<unordered_map<int, int>, 4> distances;
        for (int corner = 0; corner < 4; corner++)
        {
            bfs(corners[corner], cells, distances[corner]);
        }

        // Find each cell's worst corner
        unordered_map<int, int> maxDists;
        for (int cell : cells | views::keys)
        {
            int maxDist = 0;
            for (int corner = 0; corner < 4; corner++)
            {
                if (distances[corner][cell] > maxDist)
                {
                    maxDist = distances[corner][cell];
                }
                maxDists[cell] = maxDist;
            }
        }

        // Find the cell ID for the best worst
        int bestScore = 1;
        int currBest = maxDists[bestScore];
        for (int cell : cells | views::keys)
        {
            if (maxDists[cell] < currBest)
            {
                currBest = maxDists[cell];
                bestScore = cell;
            }
        }

        score = to_string(bestScore);
    }
    else
    {
        // Part 2 needs to build the full graph
        int sideLen = static_cast<int>(round(sqrt(cells.size())));
        vector<int> graph(sideLen * sideLen, -1);

        int first = corners[0];
        graph[0] = first;

        unordered_map<int, int> distancesFirst;
        bfs(first, cells, distancesFirst);

        // Find the adjacent corner by finding the corner distance equal to the sideLen - 1
        int adjCorner = -1;
        for (int i = 0; i < 3; i++)
        {
            int corner = corners[i + 1];
            int dist = distancesFirst[corner];
            if (dist == sideLen - 1)
            {
                adjCorner = corner;
                break;
            }
        }

        unordered_map<int, int> distancesAdj;
        bfs(adjCorner, cells, distancesAdj);

        graph[sideLen - 1] = adjCorner;

        unordered_map<int, int> indices;
        indices[first] = 0;
        indices[adjCorner] = sideLen - 1;

        for (int cell : cells | views::keys)
        {
            int x = (distancesFirst[cell] - distancesAdj[cell] + (sideLen - 1)) / 2;
            int y = distancesFirst[cell] - x;

            int idx = getIndex(x, y, sideLen);
            graph[idx] = cell;
            indices[cell] = idx;

            if (cell == 2026)
            {
                cout << "2026: [" << x << ", " << y << "]: " << idx << '\n';
            }
        }

        // Find the transform from adjusted space to "normal space"
        pair<int, int> p1 = getCoords(indices[1], sideLen);
        pair<int, int> p2 = getCoords(indices[2], sideLen);
        pair<int, int> p3 = getCoords(indices[3], sideLen);
        int dx12 = p2.first - p1.first;
        int dy12 = p2.second - p1.second;
        int dx13 = p3.first - p1.first;
        int dy13 = p3.second - p1.second;

        int det = dx12 * dy13 - dy12 * dx13;

        // printGrid(graph, sideLen);

        filesystem::path filePath = input;
        string name = filePath.filename().string();
        bool isExample = name[0] == 'e';

        int rDx12;
        int rDy12;
        int rDx13;
        int rDy13;
        if (isExample)
        {
            rDx12 = 10 - 11;
            rDy12 = 22 - 20;
            rDx13 = 12 - 11;
            rDy13 = 20 - 20;
        }
        else
        {
            rDx12 = 29 - 47;
            rDy12 = 59 - 30;
            rDx13 = 56 - 47;
            rDy13 = 35 - 30;
        }

#ifdef DEBUG
        cout << "dx12: " << dx12 << ", rDx12: " << rDx12 << '\n';
        cout << "dy12: " << dy12 << ", rDy12: " << rDy12 << '\n';
        cout << "dx13: " << dx13 << ", rDx13: " << rDx13 << '\n';
        cout << "dy13: " << dy13 << ", rDy13: " << rDy13 << '\n';
#endif

        int a = rDx12 * dy13 - rDx13 * dy12;
        int b = rDx13 * dx12 - rDx12 * dx13;
        int c = rDy12 * dy13 - rDy13 * dy12;
        int d = rDy13 * dx12 - rDy12 * dx13;

#ifdef DEBUG
        cout << "det: " << det << ", a: " << a << ", b: " << b << ", c: " << c << ", d: " << d << '\n';
#endif

        int dx = getCoords(indices[isExample ? 7 : 2026], sideLen).first - getCoords(indices[1], sideLen).first;
        int dy = getCoords(indices[isExample ? 7 : 2026], sideLen).second - getCoords(indices[1], sideLen).second;
        int offX = (a * dx + b * dy) / det;
        int offY = (c * dx + d * dy) / det;

#ifdef DEBUG
        cout << "[" << getCoords(indices[isExample ? 7 : 2026], sideLen).first << ","
             << getCoords(indices[isExample ? 7 : 2026], sideLen).second << "] dx: " << dx << " dy: " << dy
             << " offX: " << offX << " offY: " << offY << '\n';
#endif

        score = format("{},{}", ((isExample ? 11 : 47) + offX), ((isExample ? 20 : 30) + offY));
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
