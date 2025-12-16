#include "Scav.h"
#include "Graphics.h"
#include <iostream>

Scav::Scav(std::string n, int hp, int dmg, int loot, bool aggressive) 
    : Enemy(n, hp, 15, dmg, loot, "Scav"), isAggressive(aggressive), alertLevel(0) {}

bool Scav::getIsAggressive() const {
    return isAggressive;
}

int Scav::getAlertLevel() const {
    return alertLevel;
}

void Scav::setIsAggressive(bool agg) {
    isAggressive = agg;
}

void Scav::setAlertLevel(int level) {
    alertLevel = level;
}

void Scav::takeDamage(int damage) {
    int actualDamage = damage + 5 - (armor / 2);
    if (actualDamage < 0) actualDamage = 0;
    
    health -= actualDamage;
    if (health < 0) health = 0;
    
    armor -= damage / 10;
    if (armor < 0) armor = 0;
    
    alertLevel += 10;
}

void Scav::displayInfo() const {
    std::cout << Color::YELLOW << "◈ " << name << Color::RESET 
              << " (" << Color::BRIGHT_YELLOW << "SCAV" << Color::RESET << ") ";
    std::cout << "[HP: " << Color::RED << health << Color::RESET << "/" << maxHealth 
              << ", Armor: " << Color::BLUE << armor << Color::RESET << "]";
    if (isAggressive) {
        std::cout << " " << Color::BRIGHT_RED << "[⚠ AGGRESSIVE]" << Color::RESET;
    }
    std::cout << std::endl;
}

void Scav::displayStats() const {
    Graphics::drawScavArt();
    displayInfo();
    Graphics::drawHealthBar(health, maxHealth, 25);
    std::cout << std::endl;
    Graphics::drawArmorBar(armor, 15);
    std::cout << std::endl;
}
