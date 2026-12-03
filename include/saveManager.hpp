#pragma once

#include <vector>
#include <string>
#include <unordered_map>
#include <functional>
#include "iSaveable.hpp"

class SaveManager {
public:
    std::vector<ISaveable*> objects;
    std::unordered_map<std::string, std::function<ISaveable*()>> creators;

    template <typename T>
    void RegisterType(const std::string& type) {
        creators[type] = []() -> ISaveable* { return new T(); };
    }

    void Add(ISaveable* obj);
    void Clear();
    void Save();
    std::vector<ISaveable*> Load();
};
