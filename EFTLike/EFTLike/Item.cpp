#include "Item.h"
#include <iostream>

Item::Item(std::string n, int v, float w) 
    : name(n), positionX(0), positionY(0), isActive(true),
      value(v), weight(w), isLootable(true) {}

std::string Item::getName() const {
    return name;
}

int Item::getPositionX() const {
    return positionX;
}

int Item::getPositionY() const {
    return positionY;
}

bool Item::getIsActive() const {
    return isActive;
}

void Item::setName(std::string n) {
    name = n;
}

void Item::setPosition(int x, int y) {
    positionX = x;
    positionY = y;
}

void Item::setIsActive(bool active) {
    isActive = active;
}

void Item::displayInfo() const {
    std::cout << name << " (Value: " << value << " RUB, Weight: " 
              << weight << "kg)";
}

int Item::getValue() const {
    return value;
}

float Item::getWeight() const {
    return weight;
}

bool Item::getIsLootable() const {
    return isLootable;
}

void Item::setValue(int v) {
    value = v;
}

void Item::setWeight(float w) {
    weight = w;
}

void Item::setIsLootable(bool loot) {
    isLootable = loot;
}

Item::~Item() {}
