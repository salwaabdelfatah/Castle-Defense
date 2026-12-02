#include <cstdlib> //rand() => Random Numbers
#include "Tower.h"
#include "../Castle-Defense/Enemy.h"
#include "../Castle-Defense/Assassin.h"
#include "../EnemyLists/EnemyLists.h"


static const int ICE_PERCENT_MAX = 20;

static const int ICE_CHANCE_PERCENT = 20;

Tower::Tower()
    : id(0), region(REGION_A), health(0), initialHealth(0), power(0), maxTargets(0),
    iceAccumulated(0), frozenStep(-1), damageTaken(0), totalFires(0), iceFires(0)
{
}

void Tower::Init(int _id, RegionType _region, double _health, int _maxTargets, double _power)
{
    id = _id;
    region = _region;
    health = _health;
    initialHealth = _health;
    maxTargets = _maxTargets;
    power = _power;
        
    iceAccumulated = 0;
    frozenStep = -1;
    damageTaken = 0;
    totalFires = 0;
    iceFires = 0;
}
#pragma region getter
int Tower::GetID() const { return id; }

RegionType Tower::GetRegion() const { return region; }

double Tower::GetHealth() const { return health; }
//bouns
double Tower::GetInitialHealth() const { return initialHealth; }

double Tower::GetPower() const { return power; }

int Tower::GetMaxTargets() const { return maxTargets; }

double Tower::GetDamageTaken() const { return damageTaken; }

double Tower::GetIceAccumulated() const { return iceAccumulated; }

int Tower::GetTotalFires() const { return totalFires; }

int Tower::GetIceFires() const { return iceFires; }
#pragma endregion


bool Tower::IsDestroyed() const
{
    return health <= 0;
}
bool Tower::IsFrozen(int currentTime) const
{
    return currentTime == frozenStep;
}

void Tower::TakeDamage(double damage)
{
    if (damage <= 0 || IsDestroyed())
        return;
    //  10        9
    if (damage > health)
        damage = health;


    health -= damage; // 9 - 9 = 0
    damageTaken += damage; // 0 + 9 = 9
}

bool Tower::AddIce(double amount, int now)
{
    // A frozen tower is affected by fighters only, so freezers do nothing to it.
    if (amount <= 0 || IsDestroyed() || IsFrozen(now))
        return false;

    // One ice shot must never reach the threshold by itself.
    if (amount >= FREEZE_THRESHOLD)
        return false;

    iceAccumulated += amount;

    if (iceAccumulated >= FREEZE_THRESHOLD)
    {
        iceAccumulated = 0;
        Freeze(now);
        return true;
    }
    return false;
}

void Tower::Freeze(int currentStep)
{
    frozenStep = currentStep;
}


// Enemies the tower can not aim at: dead ones and assassins that are hiding.
bool Tower::IsTargetable(Enemy* e, int now) const
{
    if (!e)
        return false;

    // Tower can target enemies in its own region only.
    if (e->GetRegion() != region)
        return false;

    // Enemy must have arrived and must be alive.
    if (!e->IsActive(now) || e->GetState() == KILLED)
        return false;

    // Check if the Assassin is really an Assassin object.
    if (e->GetType() == ASSASSIN)
    {
        Assassin* assassin = dynamic_cast<Assassin*>(e);

        if (!assassin || assassin->IsHidden(now))
            return false;
    }

    return true;
}

// Higher value = shot first. Factors used:
//   distance + power (threat), type, health, state (frozen) and reload time.
double Tower::CalcPriority(Enemy* e, int now) const
{
    int distance = e->GetDistance();

    if (distance < 1)
        distance = 1;

    // 1. Threat: Power and Distance
    double score = (double)e->GetPower() / distance;

    // 2. Enemy Type
    if (e->GetType() == FREEZER)
        score *= 1.5;
    else if (e->GetType() == HEALER)
        score *= 1.2;

    // 3. State
    if (e->IsFrozen(now))
        score *= 0.2;

    // 4. Reload
    if (e->GetNextActionTime() > now + 1)
        score *= 0.5;

    return score;
}

int Tower::Fire(const EnemyLists& lists, int now)
{
    if (IsDestroyed() || IsFrozen(now) || maxTargets <= 0)
        return 0;

    // Keep the best "maxTargets" enemies, sorted from the highest priority.
    Enemy** targets = new Enemy * [maxTargets];
    double* scores = new double[maxTargets];
    int count = 0;

    for (Node<Enemy*>* n = lists.GetActiveHead(region); n; n = n->getNext())
    {
        Enemy* e = n->getData();
        if (!IsTargetable(e, now))
            continue;

        double p = CalcPriority(e, now);

        int pos;
        if (count < maxTargets)
            pos = count++;
        else if (p > scores[count - 1])
            pos = count - 1;                 // replaces the weakest of the chosen ones
        else
            continue;

        // Move the new enemy up until the array is sorted again.
        while (pos > 0 && scores[pos - 1] < p)
        {
            scores[pos] = scores[pos - 1];
            targets[pos] = targets[pos - 1];
            pos--;
        }
        scores[pos] = p;
        targets[pos] = e;
    }

    int fired = 0;
    for (int i = 0; i < count; i++)
    {
        if (Shoot(targets[i], now))
            fired++;
    }

    delete[] targets;
    delete[] scores;
    return fired;
}

// Ice is chosen at random, but never when it would push the ice shots above
// 20% of all shots (this shot included), and never on an already frozen enemy.
bool Tower::ChooseIce(Enemy* e, int now) const
{
    // Do not freeze an enemy that is already frozen.
    if (e->IsFrozen(now))
        return false;

    // Keep Ice Shots at or below 20% of all shots.
    if ((iceFires + 1) * 100 > ICE_PERCENT_MAX * (totalFires + 1))
        return false;

    return (rand() % 100) < ICE_CHANCE_PERCENT;
}

// DTE = TowerPower / (Distance * K), with K = 2 for healers and 1 for the others.
double Tower::BulletDamage(Enemy* e) const
{
    int distance = e->GetDistance();
    if (distance < 1)
        distance = 1;

    double k = (e->GetType() == HEALER) ? 2.0 : 1.0;
    return power / (distance * k);
}

// Number of steps an enemy stays frozen: ceil(TowerPower / Distance), at least 1.
// The closer the enemy, the longer it stays frozen.
int Tower::FreezeSteps(Enemy* e) const
{
    int distance = e->GetDistance();
    if (distance < 1)
        distance = 1;

    double exact = power / distance;
    int steps = (int)exact;
    if (steps < exact)
        steps++;                              // ceil
    return steps < 1 ? 1 : steps;
}

bool Tower::Shoot(Enemy* e, int now)
{
    // Check tower status and target validity.
    if (IsDestroyed() || IsFrozen(now) || !IsTargetable(e, now))
        return false;

    // Record the first shot time only once.
    if (e->GetFirstShotTime() < 0)
        e->SetFirstShotTime(now);

    if (ChooseIce(e, now))
    {
        e->SetState(FROZEN);
        e->SetFrozenUntil(now + FreezeSteps(e) + 1);
        iceFires++;
    }
    else
    {
        e->SetHealth(e->GetHealth() - BulletDamage(e));
    }

    totalFires++;

    return true;
}
// Bonus: Sets the health directly
void Tower::SetHealth(double newHealth)
{
    if (newHealth < 0)
        newHealth = 0;

    health = newHealth;
}
