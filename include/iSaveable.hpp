#pragma once

#include <string>
#include <vector>
#include "iSaveProperty.hpp"

class ISaveable {
public:
    std::vector<ISaveProperty*> props;

    ISaveable() = default;
    ISaveable(const ISaveable&) {}
    ISaveable& operator=(const ISaveable&) { return *this; }
    virtual ~ISaveable() = default;

    virtual std::string GetType() const = 0;

    void Serialize(nlohmann::json& j) const {
        j["type"] = GetType();
        for (auto* p : props) {
            p->Save(j);
        }
    }

    void Deserialize(const nlohmann::json& j) {
        for (auto* p : props) {
            p->Load(j);
        }
    }
};
