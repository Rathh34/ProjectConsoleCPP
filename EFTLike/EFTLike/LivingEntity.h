#ifndef LIVINGENTITY_H
#define LIVINGENTITY_H

#include "Entity.h"

class LivingEntity : public Entity {
protected:
    std::string name;
    int positionX;
    int positionY;
    bool isActive;
    
    int health;
    int maxHealth;
    int armor;
    int stamina;
    int maxStamina;

public:
    LivingEntity(std::string n, int hp, int arm = 0);
    
    std::string getName() const override;
    int getPositionX() const override;
    int getPositionY() const override;
    bool getIsActive() const override;
    
    void setName(std::string n) override;
    void setPosition(int x, int y) override;
    void setIsActive(bool active) override;
    
    int getHealth() const;
    int getMaxHealth() const;
    int getArmor() const;
    int getStamina() const;
    int getMaxStamina() const;
    
    void setHealth(int hp);
    void setMaxHealth(int maxHp);
    void setArmor(int arm);
    void setStamina(int stam);
    
    virtual void takeDamage(int damage);
    virtual void heal(int amount);
    virtual void regenerateStamina(int amount);
    virtual void useStamina(int amount);
    
    bool isAlive() const;
    bool canRun() const;
    
    virtual void displayStats() const = 0;
    virtual void displayInfo() const override = 0;
    
    virtual ~LivingEntity();
};

#endif
