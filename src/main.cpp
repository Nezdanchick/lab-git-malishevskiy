#include <iostream>
#include <memory>

#include "player.hpp"
#include "playerType.hpp"
#include "warrior.hpp"
#include "mage.hpp"
#include "paladin.hpp"
#include "evil.hpp"
#include "menu.hpp"
#include "gameState.hpp"

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <imgui.h>
#include <imgui-SFML.h>

using namespace std;

unique_ptr<Player> player;

int main()
{
    player = make_unique<Player>();

    int selectedClass = 0;
    const char *classNames[] = {
        "Warrior",
        "Mage",
        "Paladin"};
    const PlayerType playerTypes[] = {
        PlayerType::Warrior,
        PlayerType::Mage,
        PlayerType::Paladin};

    sf::RenderWindow window(sf::VideoMode({1280, 720}), "Game Window");
    window.setFramerateLimit(60);

    if (!ImGui::SFML::Init(window))
    {
        return 1;
    }

    ImGui::GetIO().FontGlobalScale = 2.0f;
    ImGui::GetStyle().ScaleAllSizes(2.0f);

    sf::Clock clock;

    while (window.isOpen() && GetGameState() != GameState::Exit)
    {
        while (const auto event = window.pollEvent())
        {
            ImGui::SFML::ProcessEvent(window, *event);

            if (event->is<sf::Event::Closed>())
            {
                SetGameState(GameState::Exit);
                break;
            }
        }
        if (GetGameState() == GameState::Exit)
        {
            break;
        }

        ImGui::SFML::Update(window, clock.restart());

        window.clear(sf::Color(0, 0, 0));

        switch (GetGameState())
        {
        case GameState::MainMenu:
        {
            ImGui::Begin("Main Menu");
            ImGui::Text("Agrarnii");
            ImGui::Separator();

            if (ImGui::Button("Create"))
            {
                SetGameState(GameState::CharacterCreation);
            }
            if (ImGui::Button("Story"))
            {
                SetGameState(GameState::Story);
            }
            if (ImGui::Button("Character Info"))
            {
                SetGameState(GameState::CharacterInfo);
            }
            if (ImGui::Button("Exit"))
            {
                SetGameState(GameState::Exit);
            }

            ImGui::End();
            break;
        }
        case GameState::Story:
            break;
        case GameState::CharacterCreation:
            ImGui::Begin("Character Creation");
            ImGui::Text("Select your class:");
            ImGui::Separator();
            ImGui::Combo("Class", &selectedClass, classNames, IM_ARRAYSIZE(classNames));
            if (ImGui::Button("Create Character"))
            {
                switch (playerTypes[selectedClass])
                {
                case PlayerType::Warrior:
                    player->Create<Warrior>();
                    break;
                case PlayerType::Mage:
                    player->Create<Mage>();
                    break;
                case PlayerType::Paladin:
                    player->Create<Paladin>();
                    break;
                }

                SetGameState(GameState::MainMenu);
            }
            ImGui::End();
            break;
        case GameState::CharacterInfo:
            break;
        default:
            break;
        }

        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();

    return 0;
}