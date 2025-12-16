#ifndef SCAV_H
#define SCAV_H

#include "Enemy.h"

class Scav : public Enemy {
private:
    bool isAggressive;
    int alertLevel;
    
public:
    Scav(std::string n, int hp, int dmg, int loot, bool aggressive);
    
    bool getIsAggressive() const;
    int getAlertLevel() const;
    
    void setIsAggressive(bool agg);
    void setAlertLevel(int level);
    
    void takeDamage(int damage) override;
    void displayInfo() const override;
    void displayStats() const override;
};

#endif
