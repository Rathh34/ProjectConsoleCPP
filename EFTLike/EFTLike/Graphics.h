#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <string>
#include <iostream>
#include <thread>
#include <chrono>

namespace Color {
    const std::string RESET = "\033[0m";
    const std::string RED = "\033[31m";
    const std::string GREEN = "\033[32m";
    const std::string YELLOW = "\033[33m";
    const std::string BLUE = "\033[34m";
    const std::string MAGENTA = "\033[35m";
    const std::string CYAN = "\033[36m";
    const std::string WHITE = "\033[37m";
    const std::string BOLD = "\033[1m";
    const std::string DIM = "\033[2m";
    
    const std::string BRIGHT_RED = "\033[91m";
    const std::string BRIGHT_GREEN = "\033[92m";
    const std::string BRIGHT_YELLOW = "\033[93m";
    const std::string BRIGHT_BLUE = "\033[94m";
    const std::string BRIGHT_MAGENTA = "\033[95m";
    const std::string BRIGHT_CYAN = "\033[96m";
    const std::string BRIGHT_WHITE = "\033[97m";    
}

namespace Graphics {
    void clearScreen();
    void delay(int milliseconds);
    void typewriterEffect(const std::string& text, int delayMs = 30);
    void drawHealthBar(int current, int max, int width = 30);
    void drawStaminaBar(int current, int max, int width = 30);
    void drawArmorBar(int armor, int width = 20);
    void printSeparator(char c = '=', int length = 60);
    void printTitle(const std::string& title);
    void drawLogo();
    void drawPlayerArt();
    void drawScavArt();
    void drawEnemyArt();
    void drawWeaponArt();
    void drawDeathScreen();
    void drawVictoryScreen();
    void pressEnterToContinue();
    void shootingAnimation();
}

#endif
