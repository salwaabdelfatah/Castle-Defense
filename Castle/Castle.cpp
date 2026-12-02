#include "Castle.h"
static const double RECONSTRUCT_MIN_FRACTION = 1.0 / 3.0;   
void Castle::Init(double _towerHealth, int _maxTargets, double _towerPower)
{
    for (int i = 0; i < 4; i++)
    {
        // The tower id and its region are the same number (A = 0 ... D = 3).
        towers[i].Init(i, static_cast<RegionType>(i), _towerHealth, _maxTargets, _towerPower);
    }
}

Tower& Castle::GetTower(RegionType region)
{
    return towers[region];
}


const Tower& Castle::GetTower(RegionType region) const
{
    return towers[region];
}

// 
bool Castle::AllTowersDestroyed() const 
{
    for (int i = 0; i < 4; i++)
    {
        if (!towers[i].IsDestroyed())
            return false;
    }
    return true;
}

RegionType Castle::NextAliveRegion(RegionType from) const
{
    RegionType r = NextRegion(from);
    for (int i = 0; i < 3; i++)             // the three other regions, clockwise
    {
        if (!towers[r].IsDestroyed())
            return r;
        r = NextRegion(r);
    }
    return from;
}
//bonus
bool Castle::TryReconstruct()
{

    bool hasDestroyedTower = false;
    double totalInitial = 0;     // the towers can be different, so add up each tower's own start health
    double totalCurrent = 0;

    for (int i = 0; i < 4; i++)
    {
        if (towers[i].IsDestroyed())
            hasDestroyedTower = true;

        totalInitial += towers[i].GetInitialHealth();
        totalCurrent += towers[i].GetHealth();
    }

    if (!hasDestroyedTower)
        return false;

    if (totalCurrent <= totalInitial * RECONSTRUCT_MIN_FRACTION)
        return false;

    double newHealth = totalCurrent / 4.0;
    for (int i = 0; i < 4; i++)
        towers[i].SetHealth(newHealth);

    return true;
}