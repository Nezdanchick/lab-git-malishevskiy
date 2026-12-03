#pragma once

#include "entity.hpp"
#include "spell.hpp"

class Mage : public Entity
{
private:
    Spell spell = Spell("Вспышка");
    short intellect{29};

public:
    Mage();
    std::string GetType() const {
        return "Mage";
    }
    Spell *GetSpell();
    void LevelRecalculate() override;
    void GetInfo() override;
    void LevelUp() override;
    ~Mage() override;
};
