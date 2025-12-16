#ifndef ENEMY_H
#define ENEMY_H

#include "LivingEntity.h"

class Enemy : public LivingEntity {
private:
    int damage;
    int lootValue;
    std::string enemyType;
    
public:
    Enemy(std::string n, int hp, int arm, int dmg, int loot, std::string type = "Enemy");
    
    int getDamage() const;
    int getLootValue() const;
    std::string getEnemyType() const;
    
    void setDamage(int dmg);
    void setLootValue(int loot);
    void setEnemyType(std::string type);
    
    int attack();
    
    void displayInfo() const override;
    void displayStats() const override;
};

#endif
