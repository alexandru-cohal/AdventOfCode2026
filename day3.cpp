#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

vector<string> Map;
vector<pair<int, int>> Tree;

void ReadInputFile(string Filename)
{
    ifstream File(Filename);
    string Line;

    int IdxLine = -1;
    while (getline(File, Line))
    {
        Map.push_back(Line);
        IdxLine++;
        for (int IdxCol = 0; IdxCol < Line.size(); IdxCol++)
        {
            if (Line[IdxCol] == '#')
            {
                Tree.push_back({IdxLine, IdxCol});
            }
        }
    }

    File.close();
}

long long SolvePart1()
{
    long long NumSquares = 0;

    for (int IdxTreeUpLeft = 0; IdxTreeUpLeft < Tree.size() - 1; IdxTreeUpLeft++)
    {
        for (int IdxTreeDownRight = IdxTreeUpLeft + 1; IdxTreeDownRight < Tree.size(); IdxTreeDownRight++)
        {
            // The line difference has to be equal with the column difference (for defining a square)
            if ((Tree[IdxTreeDownRight].first - Tree[IdxTreeUpLeft].first ==
                 Tree[IdxTreeDownRight].second - Tree[IdxTreeUpLeft].second))
            {
                // There have to be trees on the corresponding Up-Right and Down-Left corners
                if ((Map[Tree[IdxTreeUpLeft].first][Tree[IdxTreeDownRight].second] == '#') && 
                    (Map[Tree[IdxTreeDownRight].first][Tree[IdxTreeUpLeft].second] == '#'))
                {
                    NumSquares++;
                }
            }
        }
    }

    return NumSquares;
}

bool ValidPosition(int line, int col)
{
    if ((0 <= line) && (line <= Map.size() - 1) && (0 <= col) && (col <= Map[0].size() - 1))
    {
        return 1;
    }
    
    return 0;
}

long long SolvePart2()
{
    int DeltaFirst, DeltaSecond;
    long long NumSquares = 0;

    for (int IdxTree1 = 0; IdxTree1 < Tree.size() - 1; IdxTree1++)
    {
        for (int IdxTree2 = IdxTree1 + 1; IdxTree2 < Tree.size(); IdxTree2++)
        {
            // Tree2 has to be on the same line or below and to the right of Tree1
            if ((Tree[IdxTree2].first >= Tree[IdxTree1].first) && (Tree[IdxTree2].second > Tree[IdxTree1].second))
            {
                // Calculate DeltaLine = Tree2.line - Tree1.line, DeltaCol = Tree2.col - Tree1.col
                DeltaFirst = Tree[IdxTree2].first - Tree[IdxTree1].first;
                DeltaSecond = Tree[IdxTree2].second - Tree[IdxTree1].second;

                // There have to be trees on the corresponding corners: (Tree1.line + DeltaCol, Tree1.col - DeltaLine), (Tree2.line + DeltaCol, Tree2.col - DeltaLine)
                if (ValidPosition(Tree[IdxTree1].first + DeltaSecond, Tree[IdxTree1].second - DeltaFirst) && 
                    ValidPosition(Tree[IdxTree2].first + DeltaSecond, Tree[IdxTree2].second - DeltaFirst) &&
                    (Map[Tree[IdxTree1].first + DeltaSecond][Tree[IdxTree1].second - DeltaFirst] == '#') && 
                    (Map[Tree[IdxTree2].first + DeltaSecond][Tree[IdxTree2].second - DeltaFirst] == '#'))
                {
                    NumSquares++;
                }
            }
        }
    }

    return NumSquares;
}

int main(void)
{
    ReadInputFile("input/day3.txt");

    cout << SolvePart1() << endl;

    cout << SolvePart2() << endl;

    return 0;
}