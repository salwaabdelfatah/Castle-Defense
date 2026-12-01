#include "Battle/Battle.h"
#include <iostream>
#include <string>
using namespace std;

int main()
{
    int modeChoice = 1;
    string inFileName;
    string outFileName;

    cout << "Castle Battle - Phase 2" << endl;
    cout << "Select mode (1: Interactive, 2: Silent): ";
    if (!(cin >> modeChoice))
    {
        modeChoice = 1;
    }
    cin.ignore(1000, '\n');

    GameMode mode = (modeChoice == 2) ? MODE_SILENT : MODE_INTERACTIVE;

    cout << "Enter the input file name (Default: TestCases/Case2_Moderate_WIN.txt): ";
    getline(cin, inFileName);
    if (inFileName == "")
        inFileName = "TestCases/Case2_Moderate_WIN.txt";

    cout << "Enter the output file name (Default: output.txt): ";
    getline(cin, outFileName);
    if (outFileName == "")
        outFileName = "output.txt";

    Battle battle;
    if (!battle.Init(inFileName.c_str(), outFileName.c_str(), mode))
        return 1;

    battle.Run();
    return 0;
}