#pragma once

#include <stdexcept>
#include <string>

namespace battle
{
// Нарушение правила боя. Отклонённое действие не меняет состояние и не тратится.
class InvalidCombatAction : public std::runtime_error
{
public:
    explicit InvalidCombatAction(const std::string& message)
        : std::runtime_error(message) {}
};
}
