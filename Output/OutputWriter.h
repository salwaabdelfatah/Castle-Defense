#ifndef OUTPUTWRITER_H
#define OUTPUTWRITER_H

#include "../Castle/Castle.h"
#include "../EnemyLists/EnemyLists.h"

enum GameResult
{
    GAME_RUNNING,
    GAME_WIN,
    GAME_LOSS,
    GAME_DRAWN
};

class OutputWriter
{
public:
    static bool Write(const char* fileName, const Castle& castle,
                      const EnemyLists& lists, GameResult result);
};

#endif