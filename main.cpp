#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>
#include <termios.h>
#include <unistd.h>
#include <poll.h>

namespace Color {
    constexpr char reset[] = "\033[0m";
    constexpr char red[] = "\033[31m";
    constexpr char brightRed[] = "\033[91m";
    constexpr char brightGreen[] = "\033[92m";
    constexpr char brightBlue[] = "\033[94m";
    constexpr char brightCyan[] = "\033[96m";
    constexpr char gold[] = "\033[38;5;220m";
}

constexpr int mapSize = 15;
constexpr int mapCenter = mapSize / 2;
constexpr int minGoalDistance = 7;
constexpr int trapCount = 40;
constexpr int visibilityRadius = 2;

struct Position {
    int x;
    int y;
};

std::vector<Position> traps;

bool isTrap(int x, int y) {
    for (const Position& trap : traps) {
        if (x == trap.x and y == trap.y) {
            return true;
        }
    }

    return false;
}

void drawMap(int x, int y, int goalX, int goalY) {
    std::cout << "\033[2J\033[3J\033[H";

    for (int row = 0; row < mapSize; ++row) {
        for (int col = 0; col < mapSize; ++col) {
            const int cellX = col - mapCenter;
            const int cellY = mapCenter - row;
            const int distance = std::abs(cellX - x) + std::abs(cellY - y);

            if (cellX == x and cellY == y) {
                std::cout << Color::brightBlue << 'R' << Color::reset << ' ';
            } else if (distance > visibilityRadius) {
                std::cout << "? ";
            } else if (isTrap(cellX, cellY)) {
                std::cout << Color::red << 'X' << Color::reset << ' ';
            } else if (cellX == goalX and cellY == goalY) {
                std::cout << Color::gold << 'G' << Color::reset << ' ';
            } else {
                std::cout << ". ";
            }
        }

        std::cout << std::endl;
    }

    std::cout << "Legend: "
              << Color::brightBlue << 'R' << Color::reset << " = rover, "
              << Color::red << 'X' << Color::reset << " = trap, "
              << Color::gold << 'G' << Color::reset << " = goal, ? = fog"
              << std::endl;
    std::cout << "Rover position: (" << x << ", " << y << ")" << std::endl;
}

bool readKey(char& key) {
    termios original{};
    if (tcgetattr(STDIN_FILENO, &original) == -1) {
        return static_cast<bool>(std::cin >> key);
    }

    termios settings = original;
    settings.c_lflag &= ~(ICANON | ECHO | ISIG);
    settings.c_cc[VMIN] = 1;
    settings.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &settings) == -1) {
        return static_cast<bool>(std::cin >> key);
    }

    std::cout << std::flush;
    const bool success = read(STDIN_FILENO, &key, 1) == 1;

    if (success and key == '\x1b') {
        auto readNextByte = [](char& byte) {
            pollfd input{STDIN_FILENO, POLLIN, 0};
            return poll(&input, 1, 50) > 0
                and read(STDIN_FILENO, &byte, 1) == 1;
        };

        char prefix;
        char direction;
        if (readNextByte(prefix) and (prefix == '[' or prefix == 'O')
            and readNextByte(direction)) {
            switch (direction) {
                case 'A': key = 'w'; break;
                case 'B': key = 's'; break;
                case 'C': key = 'd'; break;
                case 'D': key = 'a'; break;
            }
        }
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &original);

    if (success and key == '\x03') {
        std::cin.setstate(std::ios::eofbit);
        return false;
    }

    return success;
}

void playRound() {
    int x = 0;
    int y = 0;
    int steps = 0;

    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> coordinate(-mapCenter, mapCenter);

    int goalX;
    int goalY;

    do {
        goalX = coordinate(rng);
        goalY = coordinate(rng);
    } while (std::abs(goalX) + std::abs(goalY) < minGoalDistance);

    traps.clear();

    while (traps.size() < trapCount) {
        const int trapX = coordinate(rng);
        const int trapY = coordinate(rng);

        if (trapX == 0 or trapY == goalY or isTrap(trapX, trapY)) {
            continue;
        }

        traps.push_back({trapX, trapY});
    }

    drawMap(x, y, goalX, goalY);

    while (true) {
        std::cout << "Move with arrow keys or WASD. Press q to end the round." 
                  << std::endl;

        char move;
        if (!readKey(move) or move == 'q') {
            break;
        }

        int nextX = x;
        int nextY = y;

        if (move == 'd') {
            ++nextX;
        } else if (move == 'a') {
            --nextX;
        } else if (move == 'w') {
            ++nextY;
        } else if (move == 's') {
            --nextY;
        } else {
            std::cout << "Invalid command" << std::endl;
            continue;
        }

        if (nextX < -mapCenter or nextX > mapCenter or
            nextY < -mapCenter or nextY > mapCenter) {
            std::cout << Color::red << "Edge of the board" << Color::reset
                      << std::endl;
            continue;
        }

        if (isTrap(nextX, nextY)) {
            drawMap(x, y, goalX, goalY);
            std::cout << "You hit a trap! Game over." << std::endl;
            break;
        }

        x = nextX;
        y = nextY;
        ++steps;
        drawMap(x, y, goalX, goalY);

        if (x == goalX and y == goalY) {
            std::cout << "Mission complete" << std::endl;
            break;
        }
    }

    std::cout << "Total moves: " << steps << std::endl;
}

int main() {
    while (true) {
        playRound();

        std::cout << Color::brightCyan << "Play again?" << Color::reset
                  << " (" << Color::brightGreen << 'y' << Color::reset
                  << '/' << Color::brightRed << 'n' << Color::reset << "): ";

        char answer;
        if (!readKey(answer) or (answer != 'y' and answer != 'Y')) {
            break;
        }
    }

    return 0;
}