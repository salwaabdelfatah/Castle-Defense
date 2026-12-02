#ifndef BATTLE_H
#define BATTLE_H

#include "../Castle-Defense/Defs.h"
#include "../Castle/Castle.h"
#include "../EnemyLists/EnemyLists.h"
#include "../Castle-Defense/Enemy.h"
#include "../GUI/GUI.h"
#include "../Output/OutputWriter.h"
#include <string>

enum GameMode
{
    MODE_INTERACTIVE = 1,
    MODE_SILENT = 2
};

class Battle
{
private:
    Castle castle;
    EnemyLists lists;
    GUI* gui;

    Enemy** ForDraw;
    int drawCapacity;
    int IndexForDraw;
    int currentTime;

    GameMode mode;
    GameResult gameResult;
    bool initialized;
    bool IsReconstructed;
    bool regionTransported[4];
    std::string outputFileName;

    void ChangeToActive(int timeStep);
    void UpdateFrozenState();
    void EnemiesAct();
    void TowersFire();
    void MarkKilled();
    void TransportDestroyedTowers();
    void MoveActive();
    bool IsStalemate() const;
    GameResult CheckGameState();

    void fillForDraw();
    void DrawEnemies();
    void printinfo();

public:
    Battle();
    ~Battle();

    bool Init(const char* fileName, const char* outFile = "output.txt", GameMode gameMode = MODE_INTERACTIVE);
    bool BattleSimulation();
    void Run();

    Castle* GetCastle();
    GameResult GetResult() const;
    int getEnemyCount() const;
    int getKilled() const;
    int getActive() const;
};

#endif