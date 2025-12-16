#include "LivingEntity.h"
#include <iostream>

LivingEntity::LivingEntity(std::string n, int hp, int arm) 
    : name(n), positionX(0), positionY(0), isActive(true),
      health(hp), maxHealth(hp), armor(arm), 
      stamina(100), maxStamina(100) {}

std::string LivingEntity::getName() const {
    return name;
}

int LivingEntity::getPositionX() const {
    return positionX;
}

int LivingEntity::getPositionY() const {
    return positionY;
}

bool LivingEntity::getIsActive() const {
    return isActive;
}

void LivingEntity::setName(std::string n) {
    name = n;
}

void LivingEntity::setPosition(int x, int y) {
    positionX = x;
    positionY = y;
}

void LivingEntity::setIsActive(bool active) {
    isActive = active;
}

int LivingEntity::getHealth() const {
    return health;
}

int LivingEntity::getMaxHealth() const {
    return maxHealth;
}

int LivingEntity::getArmor() const {
    return armor;
}

int LivingEntity::getStamina() const {
    return stamina;
}

int LivingEntity::getMaxStamina() const {
    return maxStamina;
}

void LivingEntity::setHealth(int hp) {
    health = hp;
    if (health > maxHealth) health = maxHealth;
    if (health < 0) health = 0;
}

void LivingEntity::setMaxHealth(int maxHp) {
    maxHealth = maxHp;
}

void LivingEntity::setArmor(int arm) {
    armor = arm;
}

void LivingEntity::setStamina(int stam) {
    stamina = stam;
    if (stamina > maxStamina) stamina = maxStamina;
    if (stamina < 0) stamina = 0;
}

void LivingEntity::takeDamage(int damage) {
    int actualDamage = damage - (armor / 2);
    if (actualDamage < 0) actualDamage = 0;
    
    health -= actualDamage;
    if (health < 0) health = 0;
    
    armor -= damage / 10;
    if (armor < 0) armor = 0;
}

void LivingEntity::heal(int amount) {
    health += amount;
    if (health > maxHealth) health = maxHealth;
}

void LivingEntity::regenerateStamina(int amount) {
    stamina += amount;
    if (stamina > maxStamina) stamina = maxStamina;
}

void LivingEntity::useStamina(int amount) {
    stamina -= amount;
    if (stamina < 0) stamina = 0;
}

bool LivingEntity::isAlive() const {
    return health > 0;
}

bool LivingEntity::canRun() const {
    return stamina > 20;
}

LivingEntity::~LivingEntity() {}
