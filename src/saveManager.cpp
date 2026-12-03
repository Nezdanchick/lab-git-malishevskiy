#include "saveManager.hpp"
#include <fstream>

static const std::string SAVE_PATH = "save.json";

void SaveManager::Add(ISaveable* obj) {
    objects.push_back(obj);
}

void SaveManager::Clear() {
    objects.clear();
}

void SaveManager::Save() {
    if (objects.empty()) {
        return;
    }

    nlohmann::json data = nlohmann::json::array();

    for (auto* obj : objects) {
        nlohmann::json item;
        obj->Serialize(item);
        data.push_back(item);
    }

    std::ofstream file(SAVE_PATH);
    file << data.dump(4);
}

std::vector<ISaveable*> SaveManager::Load() {
    std::vector<ISaveable*> result;

    std::ifstream file(SAVE_PATH);
    if (!file.is_open()) {
        return result;
    }

    nlohmann::json data;
    file >> data;

    for (const auto& item : data) {
        if (!item.contains("type")) {
            continue;
        }

        std::string type = item["type"];
        if (creators.count(type)) {
            ISaveable* obj = creators[type]();
            obj->Deserialize(item);
            result.push_back(obj);
        }
    }

    return result;
}