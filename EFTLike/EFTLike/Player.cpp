#include "Player.h"
#include "Graphics.h"
#include <iostream>

Player::Player(std::string n)
    : LivingEntity(n, 100, 30), money(0), currentWeapon(nullptr),
      maxWeight(50.0f), currentWeight(0.0f) {}

int Player::getMoney() const {
    return money;
}

Weapon* Player::getCurrentWeapon() const {
    return currentWeapon;
}

float Player::getMaxWeight() const {
    return maxWeight;
}

float Player::getCurrentWeight() const {
    return currentWeight;
}

void Player::setMoney(int m) {
    money = m;
}

void Player::setCurrentWeapon(Weapon* w) {
    currentWeapon = w;
}

void Player::setMaxWeight(float w) {
    maxWeight = w;
}

void Player::addMoney(int amount) {
    money += amount;
}

bool Player::addItem(Item* item) {
    if (currentWeight + item->getWeight() <= maxWeight) {
        inventory.push_back(item);
        calculateWeight();
        return true;
    }
    std::cout << Color::RED << "[!] Too heavy! Cannot carry more." << Color::RESET << std::endl;
    return false;
}

void Player::equipWeapon(Weapon* weapon) {
    currentWeapon = weapon;
    std::cout << Color::GREEN << "[OK] Equipped: " << weapon->getName() << Color::RESET << std::endl;
}

void Player::calculateWeight() {
    currentWeight = 0;
    for (Item* item : inventory) {
        currentWeight += item->getWeight();
    }
}

void Player::displayInfo() const {
    std::cout << Color::BRIGHT_GREEN << Color::BOLD << "* " << name << Color::RESET;
    std::cout << " [HP: " << Color::BRIGHT_GREEN << health << Color::RESET << "/" << maxHealth
              << ", Armor: " << Color::BRIGHT_BLUE << armor << Color::RESET << "]" << std::endl;
}

void Player::displayStats() const {
    Graphics::printTitle("PLAYER STATUS");
    Graphics::drawPlayerArt();
    
    std::cout << Color::BOLD << Color::BRIGHT_CYAN << "Name: " << Color::RESET
              << Color::BRIGHT_WHITE << name << Color::RESET << std::endl;
    std::cout << std::endl;
    
    Graphics::drawHealthBar(health, maxHealth, 30);
    std::cout << std::endl;
    Graphics::drawStaminaBar(stamina, maxStamina, 30);
    std::cout << std::endl;
    Graphics::drawArmorBar(armor, 20);
    std::cout << std::endl << std::endl;
    
    std::cout << Color::BRIGHT_YELLOW << "$ Money: " << Color::RESET
              << Color::BRIGHT_GREEN << money << " RUB" << Color::RESET << std::endl;
    std::cout << Color::CYAN << "[=] Weight: " << Color::RESET
              << currentWeight << "/" << maxWeight << " kg" << std::endl;
    
    if (currentWeapon) {
        std::cout << Color::BRIGHT_MAGENTA << "[GUN] Weapon: " << Color::RESET;
        currentWeapon->displayInfo();
        std::cout << std::endl;
    }
    
    std::cout << Color::WHITE << "[ ] Inventory: " << Color::RESET
              << inventory.size() << " items" << std::endl;
    Graphics::printSeparator();
}

void Player::displayInventory() const {
    Graphics::printTitle("INVENTORY");
    
    if (inventory.empty()) {
        std::cout << Color::DIM << "  Empty inventory..." << Color::RESET << std::endl;
        return;
    }
    
    for (size_t i = 0; i < inventory.size(); i++) {
        std::cout << Color::YELLOW << "  [" << (i + 1) << "] " << Color::RESET;
        inventory[i]->displayInfo();
        std::cout << std::endl;
    }
    
    Graphics::printSeparator();
}

Player::~Player() {
    for (Item* item : inventory) {
        delete item;
    }
}
