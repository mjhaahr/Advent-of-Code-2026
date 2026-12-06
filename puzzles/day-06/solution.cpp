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
#include <unordered_set>
#include <utility>
#include <vector>
using namespace std;

#undef DEBUG
#define USE_TRAVESAL_SOLVE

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

pair<int, int> calculatePos(unordered_map<int, int>& dFirst, unordered_map<int, int>& dAdj, int sideLen, int cell)
{
    // Because the grid is manhattan distances:
    // dFirst = x + y
    // dAdj = (sideLen - x) + y
    // y = dFirst - x
    // y = dAdj - (sideLen - x)
    // dFirst - x = dAdj - sideLen + x
    // 2x = dFirst - dAdj + sideLen
    // x = (dFirst - dAdj + sideLen) / 2
    // y = dFirst - x

    int x = (dFirst[cell] - dAdj[cell] + (sideLen - 1)) / 2;
    int y = dFirst[cell] - x;

    return {x, y};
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

pair<int, int> applyTransform(pair<int, int>& p, int sideLen, int whichTransform)
{

    switch (whichTransform)
    {
        case 0:
            return {p.first, p.second}; // 0°
        case 1:
            return {p.second, -p.first}; // 90° CW
        case 2:
            return {-p.first, -p.second}; // 180°
        case 3:
            return {-p.second, p.first}; // 270° CW
        case 4:
            return {p.first, -p.second}; // Flip + 0°
        case 5:
            return {-p.second, -p.first}; // Flip + 90° CW
        case 6:
            return {-p.first, p.second}; // Flip + 180°
        case 7:
            return {p.second, p.first}; // Flip + 270° CW
    }

    // In the case that an invalid index is passed, return the invalid
    return {-1, -1};
}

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

        // The indices are used to derive the coordinates
        unordered_map<int, int> indices;
        indices[first] = 0;

        filesystem::path filePath = input;
        string name = filePath.filename().string();
        bool isExample = name[0] == 'e';
        int target = isExample ? 7 : 2026;

#ifdef USE_TRAVESAL_SOLVE
        /**
         * Travesal solve:
         * 1: Pick a corner and assign that to position 0
         * 2: Walk away from that by selecting the next unexplored cell with the minimum neighbors
         * 3: populate as perimeter is walked
         */

        unordered_set<int> visited;
        visited.reserve(cells.size());

        int curr = first;
        int x = 0, y = 0;
        int dx = 1, dy = 0; // Start moving right

        // Walk the perimeter: advance a cell, add the new cell to the grid, and rotate 90° clockwise on every corner
        while (true)
        {
            int next = -1;

            // Look at the neightbors to find the next edge
            for (int neighbors : cells[curr])
            {
                if (!indices.contains(neighbors) && cells[neighbors].size() <= 3)
                {
                    next = neighbors;
                    break;
                }
            }

            // Stop once all perimeter cells have been visited
            if (next == -1)
            {
                break;
            }

            // Advance the counters
            curr = next;
            x += dx;
            y += dy;
            int idx = getIndex(x, y, sideLen);
            graph[idx] = curr;
            indices[curr] = idx;

            // Rotate 90 degrees clockwise whenever a corner is reached
            if (cells[curr].size() == 2)
            {
                int tmp = dx;
                dx = -dy;
                dy = tmp;
            }
        }

        // Populate the interior by looping over all remaining X and Y
        for (int intY = 1; intY < sideLen - 1; intY++)
        {
            for (int intX = 1; intX < sideLen - 1; intX++)
            {
                // Find the neighboring cells
                int cellAbove = graph[getIndex(intX, intY - 1, sideLen)];
                int cellLeft = graph[getIndex(intX - 1, intY, sideLen)];

                vector<int>& cellsAbove = cells[cellAbove];
                vector<int>& cellsLeft = cells[cellLeft];

                int newCell = -1;

                // Find which cell is in both lists
                if (cellsAbove[0] == cellsLeft[0] || cellsAbove[0] == cellsLeft[1] || cellsAbove[0] == cellsLeft[2] ||
                    cellsAbove[0] == cellsLeft[3])
                {
                    newCell = cellsAbove[0];
                }
                else if (cellsAbove[1] == cellsLeft[0] || cellsAbove[1] == cellsLeft[1] ||
                         cellsAbove[1] == cellsLeft[2] || cellsAbove[1] == cellsLeft[3])
                {
                    newCell = cellsAbove[1];
                }
                else if (cellsAbove[2] == cellsLeft[0] || cellsAbove[2] == cellsLeft[1] ||
                         cellsAbove[2] == cellsLeft[2] || cellsAbove[1] == cellsLeft[3])
                {
                    newCell = cellsAbove[2];
                }
                else
                {
                    newCell = cellsAbove[3];
                }

                int idx = indices[cellLeft] + 1;
                graph[idx] = newCell;
                indices[newCell] = idx;
            }
        }
#else
        // Dual distance solution requires doing BFS on the whole map twice, once from two adjacent corners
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
        indices[adjCorner] = sideLen - 1;

        // Populate the graph (if running in normal mode, only populate the POIs, otherwise do the full grid)
#ifndef DEBUG
        for (int poi : {1, 2, 3, target})
        {
            auto [x, y] = calculatePos(distancesFirst, distancesAdj, sideLen, poi);
            int idx = getIndex(x, y, sideLen);
            graph[idx] = poi;
            indices[poi] = idx;
        }
#else
        for (int cell : cells | views::keys)
        {
            auto [x, y] = calculatePos(distancesFirst, distancesAdj, sideLen, cell);

            int idx = getIndex(x, y, sideLen);
            graph[idx] = cell;
            indices[cell] = idx;

            if (cell == target)
            {
                cout << target << ": [" << x << ", " << y << "]\n";
            }
        }
#endif
#endif

        // printGrid(graph, sideLen);

        // Find the transform from adjusted space to "normal space"
        pair<int, int> p1 = getCoords(indices[1], sideLen);
        pair<int, int> p2 = getCoords(indices[2], sideLen);
        pair<int, int> p3 = getCoords(indices[3], sideLen);
        pair<int, int> pTarget = getCoords(indices[target], sideLen);

        pair<int, int> rP1 = {isExample ? 11 : 47, isExample ? 20 : 30};
        pair<int, int> rP2 = {isExample ? 10 : 29, isExample ? 22 : 59};
        pair<int, int> rP3 = {isExample ? 12 : 56, isExample ? 20 : 35};

        pair<int, int> d12 = {p2.first - p1.first, p2.second - p1.second};
        pair<int, int> d13 = {p3.first - p1.first, p3.second - p1.second};

        pair<int, int> rD12 = {rP2.first - rP1.first, rP2.second - rP1.second};
        pair<int, int> rD13 = {rP3.first - rP1.first, rP3.second - rP1.second};

        pair<int, int> delta = {pTarget.first - p1.first, pTarget.second - p1.second};
        pair<int, int> tDelta;

#ifdef DEBUG
        cout << "d12: " << stringPoint(d12) << ", rD12: " << stringPoint(rD12) << '\n';
        cout << "d13: " << stringPoint(d13) << ", rD13: " << stringPoint(rD13) << '\n';
#endif

        // Find the discrete transformation between the grid and real points
        // it's one of 8 (4 rotations + reflection)
        for (int whichTransform = 0; whichTransform < 8; ++whichTransform)
        {
            pair<int, int> tD12 = applyTransform(d12, sideLen, whichTransform);
            pair<int, int> tD13 = applyTransform(d13, sideLen, whichTransform);

#ifdef DEBUG
            cout << "\nTFORM: " << whichTransform << '\n';
            cout << "    tD12: " << stringPoint(tD12) << '\n';
            cout << "    tD13: " << stringPoint(tD13) << '\n';
#endif

            if ((tD12 == rD12) && (tD13 == rD13))
            {
                tDelta = applyTransform(delta, sideLen, whichTransform);
                break;
            }
        }

#ifdef DEBUG
        cout << "\nDelta: " << stringPoint(delta) << "\nTransformed Delta: " << stringPoint(tDelta) << "\n\n";
#endif

        pair<int, int> out = {(rP1.first + tDelta.first), (rP1.second + tDelta.second)};
        score = stringPoint(out, false);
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
