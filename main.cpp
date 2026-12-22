#include "battle/game.hpp"

#include <iostream>
#include <random>

#ifdef _WIN32
#include <windows.h>
#endif

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    battle::RunGame(std::cin, std::cout, std::random_device{}());
}
