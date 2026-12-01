#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstring>
#include <cstdint>
#include <regex>
#include <iterator>
#include <unordered_map>
#include <algorithm>
#include <ranges>
using namespace std;

void puzzle(char *input, bool part2) {
    ifstream fp(input, ios_base::in);
    string line;

    if (!fp.is_open()) {
        cerr << "Failed to open: " << input << '\n';
        cerr << "Reason: " << strerror(errno) << '\n';
        return;
    }

    // Create the map
	unordered_map<int, int> counts;

    // Loop over file, line by line
    while (getline (fp, line)) {
        int num = stoi(line);
        if (counts.contains(num)) {
            counts[num]++;
        }
        else {
            counts[num] = 1;
        }
    }

    // Conver the map to a vector
    vector<pair<int, int>> vec(counts.begin(), counts.end());

    // Sort it into descending order
    sort(vec.begin(), vec.end(), [](const auto& a, const auto& b) {
            return a.second > b.second;
        }
    );

	// Initialize a score accumulator
	uint64_t score = 1;
    // Multiply the leading 3 values
    for (const auto& [idx, pair] : vec | std::views::enumerate)
    {
        if (idx >= 3)
        {
            break;
        }
        score *= pair.first;
    }

	cout << score << '\n';
}

int main(int argc, char *argv[]) {
    // Expect 2 arguments beyond the caller: input file and part number
    if (argc == 3) {
        puzzle(argv[1], argv[2][0] == '2');
    } else {
        cerr << "Error: Expected 2 arguments, got: " << (argc - 1) << '\n';
    }

    return 0;
}
