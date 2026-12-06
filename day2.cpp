#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
using namespace std;

// Pattern: 'r', 'o', 'y', 'g', 'b', 'v'
const int PATTERN_LENGTH = 6;

// Map of pattern element - position in the pattern
map<char, int> WAYPOINT = {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

// Distance between 2 pattern elements (the map WAYPOINT is used for indexing)
vector<vector<int>> DISTANCE = {{6, 1, 2, 3, 4, 5}, 
                                {5, 6, 1, 2, 3, 4}, 
                                {4, 5, 6, 1, 2, 3}, 
                                {3, 4, 5, 6, 1, 2}, 
                                {2, 3, 4, 5, 6, 1}, 
                                {1, 2, 3, 4, 5, 6}};


string ReadInputFile(string Filename)
{
    ifstream File(Filename);
    string Line;

    getline(File, Line);

    File.close();

    return Line;
}

long long SolvePart1(string Instructions)
{
    char CurrentPosition = 'r';
    long long Distance = 0;

    for (int Idx = 0; Idx < Instructions.size(); Idx++)
    {
        Distance += DISTANCE[WAYPOINT[CurrentPosition]][WAYPOINT[Instructions[Idx]]];
        CurrentPosition = Instructions[Idx];
    }

    return Distance;
}

long long SolvePart2(string Instructions)
{
    int Frequency[PATTERN_LENGTH] = {0};
    long long Distance = 0;

    // Calculate the frequency of each instruction
    for (int Idx = 0; Idx < Instructions.size(); Idx++)
    {
        Frequency[WAYPOINT[Instructions[Idx]]]++;
    }

    // Calculate the best distance of a rearrangement
    // The maximum distance is obtained when considering the instructions in this order: 'r', 'v', 'b', 'g', 'y', 'o'
    // (All instructions of the same type are considered before stepping to the next present type)

    // Start with all the instructions 'r' always
    Distance += Frequency[0] * PATTERN_LENGTH;

    // Continue with the instructions from the pattern in reverse order: 'v', 'b', 'g', 'y', 'o'
    // Step holds the distance for stepping from one instruction type to the next one present
    int Step = PATTERN_LENGTH;
    for (int Idx = PATTERN_LENGTH - 1; Idx > 0; Idx--)
    {
        Step--;

        if (Frequency[Idx] != 0)
        {
            Distance += Step;
            Distance += (Frequency[Idx] - 1) * PATTERN_LENGTH;
            Step = PATTERN_LENGTH;
        }
    }

    return Distance;
}

int main(void)
{
    string Instructions = ReadInputFile("input/day2.txt");

    cout << SolvePart1(Instructions) << endl;

    cout << SolvePart2(Instructions) << endl;

    return 0;
}
