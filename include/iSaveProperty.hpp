#pragma once

#include <nlohmann/json.hpp>

class ISaveProperty {
public:
    virtual ~ISaveProperty() = default;
    virtual void Save(nlohmann::json& j) const = 0;
    virtual void Load(const nlohmann::json& j) = 0;
};
