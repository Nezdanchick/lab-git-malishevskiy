#pragma once

#include "entity.hpp"
#include "weapon.hpp"

class Warrior : public Entity
{
private:
    Weapon weapon = Weapon("Кулаки");
    short strength{21};

public:
    Warrior();
    std::string GetType() const {
        return "Warrior";
    }
    Weapon *GetWeapon();
    void LevelRecalculate() override;
    void GetInfo() override;
    void LevelUp() override;
    ~Warrior() override;
};
