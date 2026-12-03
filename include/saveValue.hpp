#pragma once

#include <string>
#include <type_traits>
#include "iSaveable.hpp"

template <typename T>
class SaveObject : public ISaveProperty {
private:
    std::string name;
    T value;

public:
    SaveObject(ISaveable* owner, const std::string& name, T val = T{})
        : name(name), value(val) {
        owner->props.push_back(this);
    }

    operator T() const { return value; }
    operator T&() { return value; }

    SaveObject& operator=(const T& other) {
        value = other;
        return *this;
    }

    SaveObject& operator+=(const T& other) {
        value += other;
        return *this;
    }

    SaveObject& operator-=(const T& other) {
        value -= other;
        return *this;
    }

    T* operator->() { return &value; }
    const T* operator->() const { return &value; }

    void Save(nlohmann::json& j) const override {
        if constexpr (std::is_base_of_v<ISaveable, T>) {
            nlohmann::json sub;
            value.Serialize(sub);
            j[name] = sub;
        } else {
            j[name] = value;
        }
    }

    void Load(const nlohmann::json& j) override {
        if (j.contains(name)) {
            if constexpr (std::is_base_of_v<ISaveable, T>) {
                value.Deserialize(j[name]);
            } else {
                value = j[name].get<T>();
            }
        }
    }
};
