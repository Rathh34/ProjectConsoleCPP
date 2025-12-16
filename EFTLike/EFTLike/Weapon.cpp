#include "Weapon.h"
#include "Graphics.h"
#include <iostream>
#include <cstdlib>

Weapon::Weapon(std::string n, int v, float w, int dmg, int maxAmm) 
    : Item(n, v, w), damage(dmg), ammo(maxAmm), maxAmmo(maxAmm), accuracy(0.85f) {}

int Weapon::getDamage() const {
    return damage;
}

int Weapon::getAmmo() const {
    return ammo;
}

int Weapon::getMaxAmmo() const {
    return maxAmmo;
}

float Weapon::getAccuracy() const {
    return accuracy;
}

void Weapon::setDamage(int dmg) {
    damage = dmg;
}

void Weapon::setAmmo(int a) {
    ammo = a;
}

void Weapon::setAccuracy(float acc) {
    accuracy = acc;
}

bool Weapon::canShoot() const {
    return ammo > 0;
}

void Weapon::shoot() {
    if (ammo > 0) ammo--;
}

void Weapon::reload() {
    ammo = maxAmmo;
}

int Weapon::calculateDamage() const {
    float hitChance = (float)(rand() % 100) / 100.0f;
    if (hitChance <= accuracy) {
        return damage + (rand() % 10);
    }
    return 0;
}

void Weapon::displayInfo() const {
    std::cout << Color::BRIGHT_CYAN << name << Color::RESET 
              << " [" << Color::RED << "DMG:" << damage << Color::RESET 
              << ", " << Color::YELLOW << "Ammo:" << ammo << "/" << maxAmmo << Color::RESET 
              << ", " << Color::WHITE << "Weight:" << weight << "kg" << Color::RESET 
              << ", " << Color::GREEN << "Value:" << value << "₽" << Color::RESET << "]";
}
