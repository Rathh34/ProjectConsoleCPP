#include "Enemy.h"
#include "Graphics.h"
#include <iostream>
#include <cstdlib>

Enemy::Enemy(std::string n, int hp, int arm, int dmg, int loot, std::string type) 
    : LivingEntity(n, hp, arm), damage(dmg), lootValue(loot), enemyType(type) {}

int Enemy::getDamage() const {
    return damage;
}

int Enemy::getLootValue() const {
    return lootValue;
}

std::string Enemy::getEnemyType() const {
    return enemyType;
}

void Enemy::setDamage(int dmg) {
    damage = dmg;
}

void Enemy::setLootValue(int loot) {
    lootValue = loot;
}

void Enemy::setEnemyType(std::string type) {
    enemyType = type;
}

int Enemy::attack() {
    return damage + (rand() % 5);
}

void Enemy::displayInfo() const {
    std::cout << Color::BRIGHT_RED << "# " << name << Color::RESET 
              << " (" << Color::MAGENTA << enemyType << Color::RESET << ") ";
    std::cout << "[HP: " << Color::RED << health << Color::RESET << "/" << maxHealth 
              << ", Armor: " << Color::BLUE << armor << Color::RESET << "]" << std::endl;
}

void Enemy::displayStats() const {
    Graphics::drawEnemyArt();
    displayInfo();
    Graphics::drawHealthBar(health, maxHealth, 25);
    std::cout << std::endl;
    Graphics::drawArmorBar(armor, 15);
    std::cout << std::endl;
}
