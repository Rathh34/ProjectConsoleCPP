#ifndef WEAPON_H
#define WEAPON_H

#include "Item.h"

class Weapon : public Item {
private:
    int damage;
    int ammo;
    int maxAmmo;
    float accuracy;
    
public:
    Weapon(std::string n, int v, float w, int dmg, int maxAmm);
    
    int getDamage() const;
    int getAmmo() const;
    int getMaxAmmo() const;
    float getAccuracy() const;
    
    void setDamage(int dmg);
    void setAmmo(int a);
    void setAccuracy(float acc);
    
    bool canShoot() const;
    void shoot();
    void reload();
    int calculateDamage() const;
    
    void displayInfo() const override;
};

#endif
