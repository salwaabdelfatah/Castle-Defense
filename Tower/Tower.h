#pragma once
#include "../Castle-Defense/Defs.h"

// only used through pointers here (Tower.cpp includes Enemy.h)
class Enemy;         
class EnemyLists;

class Tower
{
private:
    int id;
    RegionType region;
    double health;
    double initialHealth;   // bouns
    double power;
    int maxTargets;
    double iceAccumulated;
    int frozenStep;
    double damageTaken;
    int totalFires;       //(bullet or ice)
    int iceFires;       

    //helpers used by Fire() and Shoot()
    bool IsTargetable(Enemy* e, int now) const;
    double CalcPriority(Enemy* e, int now) const;
    bool ChooseIce(Enemy* e, int now) const;
    double BulletDamage(Enemy* e) const;
    int FreezeSteps(Enemy* e) const;
public:
    Tower();
    void Init(int _id, RegionType region, double _health, int _maxTargets, double _power);

    int GetID() const;
	double GetHealth() const; //how much health the tower has left
	double GetPower() const;  // returns the tower's firing power
	int GetMaxTargets() const; //how many targets can the tower attack at once
    RegionType GetRegion() const; // which region the tower is in
    double GetDamageTaken() const;     // total damage received (for the output file)
    double GetIceAccumulated() const;

    int GetTotalFires() const;
    int GetIceFires() const;
    // ---- State queries ----
    bool IsDestroyed() const;              // health <= 0
    bool IsFrozen(int currentTime) const;          // true if frozen at time step "now"

    // Lowers health (never below 0) and records the damage that was actually taken.
    void TakeDamage(double damage);

    // Adds ice. Returns true when the threshold is reached (the ice counter is reset).
    bool AddIce(double amount, int now);


    void Freeze(int currentStep);

    // Chooses up to N active enemies of its region with the highest priority
    // and shoots each of them once. Returns how many were shot.
    int Fire(const EnemyLists& lists, int now);

    // One shot at one enemy: ice (random, never above 20% of all shots) or a bullet.
    // Returns false if the tower cannot fire (destroyed or frozen).
    bool Shoot(Enemy* e, int now);

	//bonus
    double GetInitialHealth() const;   // health the tower started with
    // Sets the health directly 
    void SetHealth(double newHealth);
    

};
