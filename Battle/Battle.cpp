#include "Battle.h"
#include "../Loader/FileLoader.h"
#include "../Castle-Defense/Healer.h"
#include <iostream>
#include <sstream>
#include <cstdlib>
#include <ctime>
using namespace std;

static const int MAX_SIMULATION_STEPS = 2000;

Battle::Battle()
{
    gui = NULL;
    ForDraw = NULL;
    drawCapacity = 0;
    IndexForDraw = 0;
    currentTime = 0;
    mode = MODE_INTERACTIVE;
    gameResult = GAME_RUNNING;
    initialized = false;
    outputFileName = "output.txt";

    for (int i = 0; i < 4; i++)
        regionTransported[i] = false;
}

Battle::~Battle()
{
    delete[] ForDraw;
    ForDraw = NULL;

    delete gui;
    gui = NULL;
}

bool Battle::Init(const char* fileName, const char* outFile, GameMode gameMode)
{
    mode = gameMode;
    gameResult = GAME_RUNNING;
    currentTime = 0;
    initialized = false;

    for (int i = 0; i < 4; i++)
        regionTransported[i] = false;

    if (outFile != NULL && outFile[0] != '\0')
        outputFileName = outFile;
    else
        outputFileName = "output.txt";

    FileLoader loader;
    if (!loader.Load(fileName, castle, lists))
        return false;

    drawCapacity = lists.TotalCount();
    if (drawCapacity > 0)
    {
        ForDraw = new Enemy*[drawCapacity];
        for (int i = 0; i < drawCapacity; i++)
            ForDraw[i] = NULL;
    }

    if (mode == MODE_INTERACTIVE)
        gui = new GUI;

    srand((unsigned int)time(NULL));
    initialized = true;

    cout << "Loaded " << lists.TotalCount() << " enemies." << endl;
    return true;
}

void Battle::Run()
{
    if (!initialized)
    {
        cout << "Error: Call Init before Run." << endl;
        return;
    }

    while (BattleSimulation())
        ;

    OutputWriter::Write(outputFileName.c_str(), castle, lists, gameResult);

    if (gameResult == GAME_WIN)
        cout << "Game is WIN" << endl;
    else if (gameResult == GAME_LOSS)
        cout << "Game is LOSS" << endl;
    else
        cout << "Game is DRAWN" << endl;

    cout << "Output saved to \"" << outputFileName << "\"." << endl;
}

bool Battle::BattleSimulation()
{
    // 1. Activate arrivals.
    ChangeToActive(currentTime);

    // 2. Unfreeze enemies whose freeze duration ended.
    UpdateFrozenState();

    // 3. Enemies that can act perform their action.
    EnemiesAct();

    // 4. Each tower picks up to N targets by priority and fires.
    TowersFire();

    // 5. Mark enemies with health <= 0 as killed.
    MarkKilled();

    // 6. Transport enemies of destroyed towers clockwise.
    TransportDestroyedTowers();

    // 7. Move surviving enemies that arrived before this step.
    MoveActive();

    // 8. Check WIN, LOSS, DRAWN, or continue.
    gameResult = CheckGameState();

    // 9. Draw and print status bar in interactive mode, then wait for a click.
    if (mode == MODE_INTERACTIVE && gui != NULL)
    {
        DrawEnemies();
        printinfo();

        Point click;
        gui->GetPointClicked(click);
    }

    currentTime++;

    return gameResult == GAME_RUNNING;
}

void Battle::ChangeToActive(int timeStep)
{
    lists.ActivateArrivals(timeStep);
}

void Battle::UpdateFrozenState()
{
    for (int r = 0; r < 4; r++)
    {
        for (Node<Enemy*>* n = lists.GetActiveHead((RegionType)r); n != NULL; n = n->getNext())
        {
            Enemy* e = n->getData();
            if (e != NULL && e->GetState() == FROZEN && !e->IsFrozen(currentTime))
                e->SetState(ACTIVE);
        }
    }
}

void Battle::EnemiesAct()
{
    for (int r = 0; r < 4; r++)
    {
        RegionType region = (RegionType)r;
        Tower& tower = castle.GetTower(region);

        if (tower.IsDestroyed())
            continue;

        for (Node<Enemy*>* n = lists.GetActiveHead(region); n != NULL; n = n->getNext())
        {
            Enemy* e = n->getData();
            if (e == NULL)
                continue;

            EnemyType type = e->GetType();

            if (type == FIGHTER || type == ASSASSIN || type == VAMPIRE)
            {
                double dmg = e->Act(currentTime);
                if (dmg > 0.0)
                    tower.TakeDamage(dmg);
            }
            else if (type == FREEZER)
            {
                double ice = e->Act(currentTime);
                if (ice > 0.0)
                    tower.AddIce(ice, currentTime);
            }
            else if (type == HEALER)
            {
                double healAmt = e->Act(currentTime);
                if (healAmt > 0.0)
                {
                    Healer* healer = dynamic_cast<Healer*>(e);
                    if (healer != NULL)
                    {
                        for (Node<Enemy*>* m = lists.GetActiveHead(region); m != NULL; m = m->getNext())
                        {
                            Enemy* target = m->getData();
                            if (target != NULL && target != e && healer->CanHeal(target))
                                healer->ApplyHeal(target, healAmt);
                        }
                    }
                }
            }
        }
    }
}

void Battle::TowersFire()
{
    for (int r = 0; r < 4; r++)
        castle.GetTower((RegionType)r).Fire(lists, currentTime);
}

void Battle::MarkKilled()
{
    for (int r = 0; r < 4; r++)
    {
        Node<Enemy*>* n = lists.GetActiveHead((RegionType)r);
        while (n != NULL)
        {
            Node<Enemy*>* next = n->getNext();
            Enemy* e = n->getData();

            if (e != NULL && e->GetHealth() <= 0)
            {
                e->SetKillTime(currentTime);
                lists.MoveToKilled(n);
            }

            n = next;
        }
    }
}

void Battle::TransportDestroyedTowers()
{
    for (int r = 0; r < 4; r++)
    {
        RegionType from = (RegionType)r;
        if (!regionTransported[r] && castle.GetTower(from).IsDestroyed())
        {
            RegionType to = castle.NextAliveRegion(from);
            if (to != from)
            {
                lists.TransportRegion(from, to);
                regionTransported[r] = true;
            }
        }
    }
}

void Battle::MoveActive()
{
    for (int r = 0; r < 4; r++)
    {
        Node<Enemy*>* n = lists.GetActiveHead((RegionType)r);
        while (n != NULL)
        {
            Enemy* e = n->getData();
            if (e != NULL && e->GetArrivalTime() < currentTime)
                e->Move(currentTime);

            n = n->getNext();
        }
    }
}

bool Battle::IsStalemate() const
{
    if (lists.InactiveCount() > 0)
        return false;

    for (int r = 0; r < 4; r++)
    {
        RegionType reg = (RegionType)r;
        if (lists.ActiveCountByType(reg, FIGHTER) > 0 ||
            lists.ActiveCountByType(reg, ASSASSIN) > 0 ||
            lists.ActiveCountByType(reg, VAMPIRE) > 0)
        {
            return false;
        }
    }

    for (int r = 0; r < 4; r++)
    {
        const Tower& t = castle.GetTower((RegionType)r);
        if (!t.IsDestroyed() && t.GetMaxTargets() > 0 && t.GetPower() > 0)
            return false;
    }

    return true;
}

GameResult Battle::CheckGameState()
{
    if (castle.AllTowersDestroyed())
        return GAME_LOSS;

    if (lists.AllFinished())
        return GAME_WIN;

    if (IsStalemate() || currentTime >= MAX_SIMULATION_STEPS)
        return GAME_DRAWN;

    return GAME_RUNNING;
}

void Battle::fillForDraw()
{
    IndexForDraw = 0;
    if (ForDraw == NULL)
        return;

    for (int i = 0; i < drawCapacity; i++)
        ForDraw[i] = NULL;

    IndexForDraw = lists.FillDrawArray(ForDraw, drawCapacity);
}

void Battle::DrawEnemies()
{
    fillForDraw();
    gui->DrawBattle(ForDraw, IndexForDraw);
}

void Battle::printinfo()
{
    ostringstream out;
    out << "Time Step: " << currentTime;

    if (gameResult == GAME_WIN)
        out << "   |   Game is WIN";
    else if (gameResult == GAME_LOSS)
        out << "   |   Game is LOSS";
    else if (gameResult == GAME_DRAWN)
        out << "   |   Game is DRAWN";

    for (int i = 0; i < 4; i++)
    {
        RegionType region = (RegionType)i;
        const Tower& t = castle.GetTower(region);

        out << "\nRegion " << (char)('A' + i)
            << " | Tower HP: " << t.GetHealth();

        if (t.IsDestroyed())
            out << " [DESTROYED]";
        else if (t.IsFrozen(currentTime))
            out << " [FROZEN]";

        out << " | Active: " << lists.ActiveCount(region)
            << " (F:" << lists.ActiveCountByType(region, FIGHTER)
            << ", H:" << lists.ActiveCountByType(region, HEALER)
            << ", Fr:" << lists.ActiveCountByType(region, FREEZER)
            << ", As:" << lists.ActiveCountByType(region, ASSASSIN)
            << ", Va:" << lists.ActiveCountByType(region, VAMPIRE) << ")"
            << " | Killed: " << lists.KilledCount(region);
    }

    gui->PrintMessage(out.str());
    cout << out.str() << endl;
}

Castle* Battle::GetCastle()
{
    return &castle;
}

GameResult Battle::GetResult() const
{
    return gameResult;
}

int Battle::getEnemyCount() const
{
    return lists.TotalCount();
}

int Battle::getKilled() const
{
    return lists.TotalKilled();
}

int Battle::getActive() const
{
    return lists.TotalActive();
}