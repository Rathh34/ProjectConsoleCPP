#ifndef PLAYER_H
#define PLAYER_H

#include "LivingEntity.h"
#include "Item.h"
#include "Weapon.h"
#include <vector>

class Player : public LivingEntity {
private:
    int money;
    std::vector<Item*> inventory;
    Weapon* currentWeapon;
    float maxWeight;
    float currentWeight;
    
public:
    Player(std::string n);
    
    int getMoney() const;
    Weapon* getCurrentWeapon() const;
    float getMaxWeight() const;
    float getCurrentWeight() const;
    
    void setMoney(int m);
    void setCurrentWeapon(Weapon* w);
    void setMaxWeight(float w);
    
    void addMoney(int amount);
    bool addItem(Item* item);
    void equipWeapon(Weapon* weapon);
    void calculateWeight();
    
    void displayInfo() const override;
    void displayStats() const override;
    void displayInventory() const;
    
    ~Player();
};

#endif
