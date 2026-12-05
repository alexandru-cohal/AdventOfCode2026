#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> ReadInputFile(string Filename)
{
    ifstream File(Filename);
    string Line;
    vector<int> IDs;

    while (getline(File, Line))
    {
        IDs.push_back(stoi(Line));
    }

    File.close();

    return IDs;
}

bool CompareIDFrequency(pair<int, int> Elem1, pair<int, int> Elem2)
{
    return Elem1.second > Elem2.second;
}

vector<pair<int, int>> PreparePart1Part2(vector<int> IDs)
{
    vector<pair<int, int>> IDFrequencies;
    int NumElements = 1;

    // Sort the IDs ascending
    sort(IDs.begin(), IDs.end());

    // Create the frequency vector: pairs of ID value and number of occurrences
    for (int Idx = 1; Idx < IDs.size(); Idx++)
    {
        if (IDs[Idx - 1] != IDs[Idx])
        {
            // A new ID value started
            IDFrequencies.push_back({IDs[Idx - 1], NumElements});
            NumElements = 1;
        }
        else
        {
            // Same ID value
            NumElements++;
        }
    }
    IDFrequencies.push_back({IDs[IDs.size() - 1], NumElements});

    // Sort the frequency vector in descending order of occurrences number 
    sort(IDFrequencies.begin(), IDFrequencies.end(), CompareIDFrequency);

    return IDFrequencies;
}

int main(void)
{
    vector<int> IDs = ReadInputFile("input/day1.txt");
    vector<pair<int, int>> IDFrequencies = PreparePart1Part2(IDs);
    int IDFrequenciesSize = IDFrequencies.size();

    cout << IDFrequencies[0].first * 
            IDFrequencies[1].first * 
            IDFrequencies[2].first << endl;

    cout << IDFrequencies[IDFrequenciesSize - 1].first * 
            IDFrequencies[IDFrequenciesSize - 2].first * 
            IDFrequencies[IDFrequenciesSize - 3].first << endl;

    return 0;
}
