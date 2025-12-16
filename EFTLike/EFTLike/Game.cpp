#include "Game.h"
#include "Scav.h"
#include "Graphics.h"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

Game::Game() : gameRunning(true) {
    srand(static_cast<unsigned int>(time(0)));
    Graphics::clearScreen();
    Graphics::drawLogo();
    Graphics::delay(1000);
    
    std::cout << Color::BRIGHT_CYAN;
    Graphics::typewriterEffect("Initializing tactical systems...", 40);
    Graphics::delay(300);
    Graphics::typewriterEffect("Loading weapon database...", 40);
    Graphics::delay(300);
    Graphics::typewriterEffect("Connecting to raid server...", 40);
    Graphics::delay(500);
    std::cout << Color::RESET << std::endl;
    
    std::cout << Color::BRIGHT_WHITE << "Enter your PMC name: " << Color::RESET;
    std::string playerName;
    std::getline(std::cin, playerName);
    if (playerName.empty()) {
        playerName = "Operator";
    }
    
    player = new Player(playerName);
    std::cout << Color::GREEN;
    Graphics::typewriterEffect("Welcome to Tarkov, " + playerName + "!", 40);
    std::cout << Color::RESET;
    Graphics::delay(800);
    
    Weapon* startingWeapon = new Weapon("PM Pistol", 5000, 0.8f, 25, 8);
    player->equipWeapon(startingWeapon);
    player->addItem(startingWeapon);
    player->setMoney(5000);
    
    Graphics::drawWeaponArt();
    Graphics::delay(500);
}

void Game::raid() {
    Graphics::clearScreen();
    std::cout << Color::BRIGHT_YELLOW << Color::BOLD;
    std::cout << "\n +==========================================+\n";
    std::cout << " |                                          |\n";
    std::cout << " |        ENTERING RAID: CUSTOMS            |\n";
    std::cout << " |                                          |\n";
    std::cout << " +==========================================+\n";
    std::cout << Color::RESET << std::endl;
    
    Graphics::typewriterEffect("Your mission: Survive and extract with loot.", 35);
    Graphics::typewriterEffect("Watch out for Scavs and enemy PMCs...", 35);
    std::cout << std::endl;
    Graphics::delay(1000);
    
    std::vector<Enemy*> enemies;
    enemies.push_back(new Scav("Scav #1", 50, 15, 8000, true));
    enemies.push_back(new Scav("Scav #2", 45, 12, 6000, false));
    enemies.push_back(new Enemy("Enemy PMC", 100, 50, 30, 15000));
    
    int currentEnemy = 0;
    
    while (player->isAlive() && currentEnemy < static_cast<int>(enemies.size())) {
        Graphics::clearScreen();
        Graphics::printTitle("ENCOUNTER #" + std::to_string(currentEnemy + 1));
        
        std::cout << Color::BRIGHT_RED;
        Graphics::typewriterEffect("[!] Enemy spotted ahead!", 30);
        std::cout << Color::RESET << std::endl;
        Graphics::delay(500);
        
        enemies[currentEnemy]->displayStats();
        std::cout << std::endl;
        
        std::cout << Color::BRIGHT_CYAN << "+-------------------------+\n";
        std::cout << "| " << Color::BRIGHT_WHITE << "1" << Color::BRIGHT_CYAN << " | "
                  << Color::GREEN << "[X] Engage in combat " << Color::BRIGHT_CYAN << "|\n";
        std::cout << "| " << Color::BRIGHT_WHITE << "2" << Color::BRIGHT_CYAN << " | "
                  << Color::YELLOW << "[>] Avoid (50% chance) " << Color::BRIGHT_CYAN << "|\n";
        std::cout << "| " << Color::BRIGHT_WHITE << "3" << Color::BRIGHT_CYAN << " | "
                  << Color::CYAN << "[ ] Check inventory " << Color::BRIGHT_CYAN << "|\n";
        std::cout << "+-------------------------+" << Color::RESET << std::endl;
        
        std::cout << Color::BRIGHT_WHITE << "\nChoice: " << Color::RESET;
        int choice;
        std::cin >> choice;
        
        if (choice == 1) {
            combatEncounter(enemies[currentEnemy]);
            if (enemies[currentEnemy]->isAlive()) {
                continue;
            }
            currentEnemy++;
        } else if (choice == 2) {
            std::cout << Color::YELLOW;
            Graphics::typewriterEffect("Attempting to sneak past...", 40);
            Graphics::delay(800);
            
            if (rand() % 2 == 0) {
                std::cout << Color::GREEN << "[OK] Successfully avoided the enemy!" << Color::RESET << std::endl;
                Graphics::delay(1000);
                currentEnemy++;
            } else {
                std::cout << Color::RED << "[X] Failed! Enemy detected you!" << Color::RESET << std::endl;
                Graphics::delay(1000);
                combatEncounter(enemies[currentEnemy]);
                if (enemies[currentEnemy]->isAlive()) {
                    continue;
                }
                currentEnemy++;
            }
        } else if (choice == 3) {
            Graphics::clearScreen();
            player->displayInventory();
            player->displayStats();
            Graphics::pressEnterToContinue();
        }
    }
    
    if (!player->isAlive()) {
        Graphics::drawDeathScreen();
    }
    
    if (player->isAlive() && currentEnemy >= static_cast<int>(enemies.size())) {
        Graphics::drawVictoryScreen();
        std::cout << Color::BRIGHT_GREEN << "\n $ Money earned: " << Color::BRIGHT_YELLOW
                  << player->getMoney() << " RUB" << Color::RESET << std::endl;
        Graphics::delay(2000);
    }
    
    for (Enemy* enemy : enemies) {
        delete enemy;
    }
    
    if (!player->isAlive()) {
        std::cout << Color::YELLOW << "\n[!] Returning to hideout..." << Color::RESET << std::endl;
        player->setHealth(player->getMaxHealth());
        player->setArmor(30);
        Graphics::delay(1500);
    }
    
    Graphics::pressEnterToContinue();
}

void Game::combatEncounter(Enemy* enemy) {
    Graphics::clearScreen();
    std::cout << Color::BRIGHT_RED << Color::BOLD;
    std::cout << "\n +==========================================+\n";
    std::cout << " |        [X] COMBAT INITIATED [X]          |\n";
    std::cout << " +==========================================+\n";
    std::cout << Color::RESET << std::endl;
    Graphics::delay(500);
    
    while (player->isAlive() && enemy->isAlive()) {
        Graphics::clearScreen();
        Graphics::printTitle("ACTIVE COMBAT");
        
        std::cout << Color::BRIGHT_GREEN << "\nv YOUR STATUS\n" << Color::RESET;
        Graphics::drawHealthBar(player->getHealth(), player->getMaxHealth(), 25);
        std::cout << "  ";
        Graphics::drawArmorBar(player->getArmor(), 15);
        std::cout << "\n" << std::endl;
        
        std::cout << Color::BRIGHT_RED << "v ENEMY STATUS\n" << Color::RESET;
        enemy->displayInfo();
        Graphics::drawHealthBar(enemy->getHealth(), enemy->getMaxHealth(), 25);
        std::cout << "\n" << std::endl;
        
        std::cout << Color::BRIGHT_CYAN << "+-------------------------+\n";
        std::cout << "| " << Color::BRIGHT_WHITE << "1" << Color::BRIGHT_CYAN << " | "
                  << Color::RED << "[*] Shoot           " << Color::BRIGHT_CYAN << "|\n";
        std::cout << "| " << Color::BRIGHT_WHITE << "2" << Color::BRIGHT_CYAN << " | "
                  << Color::YELLOW << "[O] Reload          " << Color::BRIGHT_CYAN << "|\n";
        std::cout << "| " << Color::BRIGHT_WHITE << "3" << Color::BRIGHT_CYAN << " | "
                  << Color::MAGENTA << "[>] Flee (take damage) " << Color::BRIGHT_CYAN << "|\n";
        std::cout << "+-------------------------+" << Color::RESET << std::endl;
        
        std::cout << Color::BRIGHT_WHITE << "\nChoice: " << Color::RESET;
        int choice;
        std::cin >> choice;
        
        if (choice == 1) {
            Weapon* weapon = player->getCurrentWeapon();
            if (weapon && weapon->canShoot()) {
                Graphics::shootingAnimation();
                int damage = weapon->calculateDamage();
                
                if (damage > 0) {
                    std::cout << Color::BRIGHT_GREEN << "\n  [OK] HIT! Dealt " << Color::BRIGHT_RED
                              << damage << Color::BRIGHT_GREEN << " damage!" << Color::RESET << std::endl;
                    enemy->takeDamage(damage);
                } else {
                    std::cout << Color::YELLOW << "\n  [X] MISS! Shot went wide!" << Color::RESET << std::endl;
                }
                
                weapon->shoot();
                Graphics::delay(1000);
                
                if (enemy->isAlive()) {
                    std::cout << Color::RED;
                    Graphics::typewriterEffect("\n  [!] Enemy counter-attack!", 30);
                    Graphics::delay(500);
                    int enemyDamage = enemy->attack();
                    std::cout << Color::BRIGHT_RED << "  [!] Took " << enemyDamage
                              << " damage!" << Color::RESET << std::endl;
                    player->takeDamage(enemyDamage);
                    Graphics::delay(1500);
                } else {
                    std::cout << Color::BRIGHT_GREEN << Color::BOLD;
                    std::cout << "\n +========================+\n";
                    std::cout << " |   ENEMY ELIMINATED!    |\n";
                    std::cout << " +========================+\n";
                    std::cout << Color::RESET;
                    
                    int loot = enemy->getLootValue();
                    player->addMoney(loot);
                    std::cout << Color::BRIGHT_YELLOW << "\n  $ Looted " << loot
                              << " RUB" << Color::RESET << std::endl;
                    Graphics::delay(2000);
                }
            } else {
                std::cout << Color::RED << "\n  [X] OUT OF AMMO! Reload first!" << Color::RESET << std::endl;
                Graphics::delay(1500);
            }
        } else if (choice == 2) {
            Weapon* weapon = player->getCurrentWeapon();
            if (weapon) {
                std::cout << Color::CYAN;
                Graphics::typewriterEffect("\n  [O] Reloading...", 50);
                weapon->reload();
                std::cout << Color::GREEN << "  [OK] Reloaded!" << Color::RESET << std::endl;
                Graphics::delay(800);
                
                std::cout << Color::RED;
                Graphics::typewriterEffect("  [!] Vulnerable while reloading!", 30);
                int enemyDamage = enemy->attack();
                std::cout << Color::BRIGHT_RED << "  [!] Enemy hit you for " << enemyDamage
                          << " damage!" << Color::RESET << std::endl;
                player->takeDamage(enemyDamage);
                Graphics::delay(1500);
            }
        } else if (choice == 3) {
            std::cout << Color::MAGENTA;
            Graphics::typewriterEffect("\n  [>] Attempting to flee...", 40);
            int fleeDamage = enemy->attack();
            player->takeDamage(fleeDamage);
            std::cout << Color::RED << "  [!] Took " << fleeDamage
                      << " damage while fleeing!" << Color::RESET << std::endl;
            Graphics::delay(1500);
            break;
        }
    }
}

void Game::mainMenu() {
    while (gameRunning && player->isAlive()) {
        Graphics::clearScreen();
        Graphics::printTitle("HIDEOUT");
        player->displayStats();
        
        std::cout << Color::BRIGHT_CYAN << "\n+------------------------------+\n";
        std::cout << "| " << Color::BRIGHT_WHITE << "1" << Color::BRIGHT_CYAN << " | "
                  << Color::GREEN << "[O] Enter Raid          " << Color::BRIGHT_CYAN << "|\n";
        std::cout << "| " << Color::BRIGHT_WHITE << "2" << Color::BRIGHT_CYAN << " | "
                  << Color::YELLOW << "[ ] Check Inventory     " << Color::BRIGHT_CYAN << "|\n";
        std::cout << "| " << Color::BRIGHT_WHITE << "3" << Color::BRIGHT_CYAN << " | "
                  << Color::RED << "<3> Heal (Cost: 2000 RUB) " << Color::BRIGHT_CYAN << "|\n";
        std::cout << "| " << Color::BRIGHT_WHITE << "4" << Color::BRIGHT_CYAN << " | "
                  << Color::MAGENTA << "[X] Exit Game           " << Color::BRIGHT_CYAN << "|\n";
        std::cout << "+------------------------------+" << Color::RESET << std::endl;
        
        std::cout << Color::BRIGHT_WHITE << "\nChoice: " << Color::RESET;
        int choice;
        std::cin >> choice;
        
        switch(choice) {
            case 1:
                raid();
                break;
            case 2:
                Graphics::clearScreen();
                player->displayInventory();
                Graphics::pressEnterToContinue();
                break;
            case 3:
                if (player->getMoney() >= 2000) {
                    player->setHealth(player->getMaxHealth());
                    player->addMoney(-2000);
                    std::cout << Color::GREEN;
                    Graphics::typewriterEffect("\n  <3> Healing...", 50);
                    std::cout << "  [OK] Fully healed!" << Color::RESET << std::endl;
                    Graphics::delay(1500);
                } else {
                    std::cout << Color::RED << "\n  [X] Not enough money!" << Color::RESET << std::endl;
                    Graphics::delay(1500);
                }
                break;
            case 4:
                gameRunning = false;
                Graphics::clearScreen();
                std::cout << Color::BRIGHT_YELLOW;
                Graphics::typewriterEffect("Exiting Tarkov...", 50);
                std::cout << Color::BRIGHT_GREEN << "Thanks for playing!" << Color::RESET << std::endl;
                Graphics::delay(1000);
                break;
            default:
                std::cout << Color::RED << "\n  [X] Invalid choice!" << Color::RESET << std::endl;
                Graphics::delay(1000);
        }
    }
}

Game::~Game() {
    delete player;
}
