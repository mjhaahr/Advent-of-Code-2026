#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>
using namespace std;

#undef DEBUG

bool testPattern(string_view str, int len)
{
    /**
     * Matching:
     * 1. Look over all chunks for a given length
     * 2. Ensure all of the chunks match or are wild cards (or aren't there)
     */

    vector<string_view> chunks;

#ifdef DEBUG
    cout << str << ": ";
#endif

    for (size_t i = 0; i < str.size(); i += len)
    {
        string_view chunk = str.substr(i, len);
        chunks.push_back(chunk);
#ifdef DEBUG
        cout << chunk << ", ";
#endif
    }
#ifdef DEBUG
    cout << '\n';
#endif

    // Loop over all
    for (int idx = 0; idx < len; idx++)
    {
        char current = '?';
        for (string_view chunk : chunks)
        {
            // missing force passes
            if (chunk.size() <= idx)
            {
                continue;
            }
            // If it's not a wild card
            if (chunk[idx] != '?')
            {
                // If the current one is a wild card, update the legal wild card
                if (current == '?')
                {
                    current = chunk[idx];
                }
                // If the current one doesn't match the new one, match isn't viable
                else if (current != chunk[idx])
                {
                    return false;
                }
            }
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

    // Initialize a score accumulator
    uint64_t score = 0;

    vector<string> barcodes;

    // Loop over file, line by line
    while (getline(fp, line))
    {
        // For Part 1, do it over each
        if (part2)
        {
            barcodes.push_back(line);
        }
        else
        {
            // For each line, figure out the minimum number of instructions needed to reproduce the pattern
            // Start at len of 1 and extend
            for (int len = 1; len <= line.size(); len++)
            {
                if (testPattern(line, len))
                {
                    score += len;
                    break;
                }
#ifdef DEBUG
                cout << '\n';
#endif
            }
        }
    }

    // For Part 2, do it over the one combined barcode
    if (part2)
    {
        string combined;
        for (string barcode : barcodes)
        {
            combined += barcode;
        }
        // For each line, figure out the minimum number of instructions needed to reproduce the pattern
        // Start at len of 1 and extend
        for (int len = 1; len <= combined.size(); len++)
        {
            if (testPattern(combined, len))
            {
                score += len;
                break;
            }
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
