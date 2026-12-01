#include "OutputWriter.h"
#include "../DS/SortHelper.h"
#include <iostream>
#include <fstream>
using namespace std;

bool OutputWriter::Write(const char* fileName, const Castle& castle,
                         const EnemyLists& lists, GameResult result)
{
    ofstream file(fileName);

    if (!file.is_open())
    {
        cout << "Error: Cannot open output file \""
             << fileName << "\"." << endl;
        return false;
    }

    file << "KTS\tS\tFD\tKD\tLT\n";

    int totalKilled = lists.TotalKilled();
    double sumFD = 0.0;
    double sumKD = 0.0;

    if (totalKilled > 0)
    {
        Enemy** killedArr = new Enemy*[totalKilled];
        int count = 0;

        for (Node<Enemy*>* n = lists.GetKilledHead(); n != NULL; n = n->getNext())
        {
            if (n->getData() != NULL && count < totalKilled)
                killedArr[count++] = n->getData();
        }

        // killed list is already in KTS ascending order,
        // so only sort each same-KTS group by FD.
        int i = 0;
        while (i < count)
        {
            int kts = killedArr[i]->GetKillTime();
            int j = i + 1;

            while (j < count && killedArr[j]->GetKillTime() == kts)
                j++;

            if (j - i > 1)
                SortByFD(killedArr + i, j - i);

            i = j;
        }

        for (int k = 0; k < count; k++)
        {
            Enemy* e = killedArr[k];
            int kts = e->GetKillTime();
            int s = e->GetID();
            int firstShot = e->GetFirstShotTime();
            int arrival = e->GetArrivalTime();

            int fd = (firstShot >= 0) ? (firstShot - arrival) : 0;
            int kd = (firstShot >= 0) ? (kts - firstShot) : 0;
            int lt = kts - arrival;

            sumFD += fd;
            sumKD += kd;

            file << kts << "\t" << s << "\t"
                 << fd << "\t" << kd << "\t" << lt << "\n";
        }

        delete[] killedArr;
    }

    file << "T1_Total_Damage\tT2_Total_Damage\tT3_Total_Damage\tT4_Total_Damage\n";
    file << castle.GetTower(REGION_A).GetDamageTaken() << "\t"
         << castle.GetTower(REGION_B).GetDamageTaken() << "\t"
         << castle.GetTower(REGION_C).GetDamageTaken() << "\t"
         << castle.GetTower(REGION_D).GetDamageTaken() << "\n\n";

    if (result == GAME_WIN)
        file << "Game is WIN\n";
    else if (result == GAME_LOSS)
        file << "Game is LOSS\n";
    else
        file << "Game is DRAWN\n";

    double avgFD = (totalKilled > 0) ? (sumFD / totalKilled) : 0.0;
    double avgKD = (totalKilled > 0) ? (sumKD / totalKilled) : 0.0;

    if (result == GAME_WIN)
    {
        file << "Total Enemies\t\t\t= " << lists.TotalCount() << "\n";
        file << "Average First-Shot Delay\t= " << avgFD << "\n";
        file << "Average Kill Delay\t\t= " << avgKD << "\n";
    }
    else
    {
        int aliveCount = lists.TotalActive() + lists.InactiveCount();
        file << "Killed Enemies\t\t\t= " << totalKilled << "\n";
        file << "Alive Enemies\t\t\t= " << aliveCount << "\n";
        file << "Average First-Shot Delay\t= " << avgFD << "\n";
        file << "Average Kill Delay\t\t= " << avgKD << "\n";
    }

    file.close();
    return true;
}