#ifndef DEFS_H
#define DEFS_H



enum RegionType
{
    REGION_A,
    REGION_B,
    REGION_C,
    REGION_D
};

enum EnemyType
{
    FIGHTER = 1,
    HEALER = 2,
    FREEZER = 3,
    ASSASSIN = 4,
    VAMPIRE = 5
    FREEZER = 3,
    ASSASSIN = 4,
    VAMPIRE = 5
};

enum EnemyState
{
    INACTIVE,
    ACTIVE,
    FROZEN,
    KILLED
};

 const int START_DISTANCE = 60;
 const int MIN_DISTANCE = 2;
 const int MAX_KILLS_PER_STEP = 4;
 const int HEALER_PERCENT_MAX = 20;
 const int FREEZE_THRESHOLD = 10;


 // Constants and types used by GUI
 const int MaxDistance = START_DISTANCE;
 const int MinDistance = MIN_DISTANCE;
 const int MaxVerticalEnemies = 15;

 struct Point
 {
     int x;
     int y;
 };


RegionType NextRegion(RegionType region);

#endif
