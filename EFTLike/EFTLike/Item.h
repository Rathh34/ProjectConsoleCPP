#ifndef ITEM_H
#define ITEM_H

#include "Entity.h"

class Item : public Entity {
protected:
    std::string name;
    int positionX;
    int positionY;
    bool isActive;
    
    int value;
    float weight;
    bool isLootable;
    
public:
    Item(std::string n, int v, float w = 1.0f);
    
    std::string getName() const override;
    int getPositionX() const override;
    int getPositionY() const override;
    bool getIsActive() const override;
    
    void setName(std::string n) override;
    void setPosition(int x, int y) override;
    void setIsActive(bool active) override;
    
    void displayInfo() const override;
    
    int getValue() const;
    float getWeight() const;
    bool getIsLootable() const;
    
    void setValue(int v);
    void setWeight(float w);
    void setIsLootable(bool loot);
    
    virtual ~Item();
};

#endif
