#pragma once
#include <kf/sdk/Enums.hpp>
#include <cstdlib>
#include <string_view>

// Север, восток, юг, запад. Индексы идут по часовой стрелке.
inline kf::Command chooseCommand(int dx, int dy, std::string_view direction,
                                  std::string_view weapon) {
    using kf::Command;
    int facing = 0;
    if (direction == "East") facing = 1;
    else if (direction == "South") facing = 2;
    else if (direction == "West") facing = 3;
    const int fx[] = {0, 1, 0, -1};
    const int fy[] = {-1, 0, 1, 0};
    const int forward = dx * fx[facing] + dy * fy[facing];
    const int sideways = std::abs(dx * fy[facing] - dy * fx[facing]);
    // Если противник в зоне поражения, атакуем основным оружием.
    if (weapon == "Sword" && forward == 1 && sideways <= 1)
        return Command::HitMain;
    if (weapon == "Spear" && forward >= 1 && forward <= 2 && sideways == 0)
        return Command::HitMain;
    if (weapon == "Bow" && (dx == 0 || dy == 0) &&
        (std::abs(dx) + std::abs(dy) == 3 || std::abs(dx) + std::abs(dy) == 4))
        return Command::HitMain;
    // Иначе выбираем направление к противнику по большей разнице координат.
    const int target = std::abs(dx) >= std::abs(dy) ? (dx >= 0 ? 1 : 3)
                                                    : (dy >= 0 ? 2 : 0);
    if (target == facing) return Command::Move;
    if ((target - facing + 4) % 4 == 3) return Command::TurnLeft;
    return Command::TurnRight;
}
