// Warrior.h

#pragma once

#include "Player.h"

class Warrior : public Player
{
public:
    Warrior(std::string name, int hp, int mp, int power, int defence);

    void Attack(Enemy* enemy) override;
    bool Skill(Enemy* enemy) override;

    std::string GetSkillName() override;
    std::string GetJobName() override;
};