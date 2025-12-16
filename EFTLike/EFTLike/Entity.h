#ifndef ENTITY_H
#define ENTITY_H

#include <string>


class Entity {
public:
    virtual std::string getName() const = 0;
    virtual int getPositionX() const = 0;
    virtual int getPositionY() const = 0;
    virtual bool getIsActive() const = 0;
    
    virtual void setName(std::string n) = 0;
    virtual void setPosition(int x, int y) = 0;
    virtual void setIsActive(bool active) = 0;
    
    virtual void displayInfo() const = 0;
    
    virtual ~Entity() {}
};

#endif
