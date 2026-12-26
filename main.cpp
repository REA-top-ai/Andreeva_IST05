#include "strategy.hpp"
#include <kf/sdk/Client.hpp>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <thread>

using namespace std::chrono_literals;

int main() {
    // Пароль хранится отдельно от программы.
    std::ifstream credentials("credentials.txt");
    std::string name, secret;
    if (!std::getline(credentials, name) || !std::getline(credentials, secret)) {
        std::cerr << "Missing credentials.txt\n";
        return 1;
    }
    kf::Client client{kf::Config{"https://knights-fight.ru/api"}};
    auto login = client.login(name, secret);
    if (!login) {
        std::cerr << "Login error: " << login.error().message << '\n';
        return 1;
    }
    std::cout << "Signed in as " << name << std::endl;
    std::uint32_t sequence = 1;
    std::ofstream results("matches.txt", std::ios::app);
    if (!results) { std::cerr << "Cannot open results file\n"; return 1; }
    // Пять завершённых игр, а не пять попыток входа в лобби.
    for (int game = 1; game <= 5; ++game) {
        std::cout << "Waiting for game " << game << "/5..." << std::endl;
        std::string matchId;
        while (matchId.empty()) {
            auto joined = client.joinLobby();
            if (!joined) {
                if (joined.error().httpStatus == 408) continue;
                std::cerr << "Lobby error: " << joined.error().message << '\n';
                return 1;
            }
            matchId = joined->matchId;
            if (matchId.empty()) std::this_thread::sleep_for(1s);
        }
        std::string link = "https://knights-fight.ru/match/" + matchId;
        std::cout << "Match: " << link << std::endl;
        int lastTurn = -1;
        for (;;) {
            auto state = client.matchState(matchId);
            if (!state) {
                std::cerr << "State error: " << state.error().message << '\n';
                return 1;
            }
            // Сохраняем результат только после окончания матча на сервере.
            if (state->status == "Finished") {
                std::string winner = state->winner == "Fighter1" ? state->fighter1.name :
                                     state->winner == "Fighter2" ? state->fighter2.name : state->winner;
                std::cout << "Finished " << game << "/5; winner: " << winner << std::endl;
                results << link << " | winner: " << winner << " | turns: " << state->turnNumber << std::endl;
                break;
            }
            // Отправляем максимум одну команду за игровой ход.
            if (state->status == "InProgress" && state->turnNumber != lastTurn) {
                const bool first = state->fighter1.name == name;
                const auto& me = first ? state->fighter1 : state->fighter2;
                const auto& enemy = first ? state->fighter2 : state->fighter1;
                if (me.name != name) { std::cerr << "Fighter not found\n"; return 1; }
                auto command = chooseCommand(enemy.position.x - me.position.x,
                                             enemy.position.y - me.position.y,
                                             me.direction, me.mainWeapon);
                auto sent = client.sendCommand(command, sequence++);
                if (!sent) {
                    std::cerr << "UDP command error: " << sent.error().message << '\n';
                    return 1;
                }
                lastTurn = state->turnNumber;
                std::cout << "Turn " << lastTurn << ": " << kf::toString(command) << std::endl;
            }
            // Небольшая пауза, чтобы не перегружать сервер запросами.
            std::this_thread::sleep_for(400ms);
        }
    }
    std::cout << "Five games completed. Results: matches.txt" << std::endl;
}
