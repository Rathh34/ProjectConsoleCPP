#include "Graphics.h"

void Graphics::clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void Graphics::delay(int milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

void Graphics::typewriterEffect(const std::string& text, int delayMs) {
    for (char c : text) {
        std::cout << c << std::flush;
        delay(delayMs);
    }
    std::cout << std::endl;
}

void Graphics::drawHealthBar(int current, int max, int width) {
    float ratio = static_cast<float>(current) / max;
    int filled = static_cast<int>(ratio * width);
    
    std::string color;
    if (ratio > 0.6f) color = Color::BRIGHT_GREEN;
    else if (ratio > 0.3f) color = Color::YELLOW;
    else color = Color::BRIGHT_RED;
    
    std::cout << Color::BOLD << "HP  [" << color;
    for (int i = 0; i < width; i++) {
        if (i < filled) std::cout << "#";
        else std::cout << ".";
    }
    std::cout << Color::RESET << Color::BOLD << "] " << current << "/" << max << Color::RESET;
}

void Graphics::drawStaminaBar(int current, int max, int width) {
    float ratio = static_cast<float>(current) / max;
    int filled = static_cast<int>(ratio * width);
    
    std::string color = (ratio > 0.5f) ? Color::BRIGHT_CYAN : Color::CYAN;
    
    std::cout << Color::BOLD << "STA [" << color;
    for (int i = 0; i < width; i++) {
        if (i < filled) std::cout << ":";
        else std::cout << ".";
    }
    std::cout << Color::RESET << Color::BOLD << "] " << current << "/" << max << Color::RESET;
}

void Graphics::drawArmorBar(int armor, int width) {
    int filled = (armor > width) ? width : armor;
    
    std::string color = Color::BRIGHT_BLUE;
    
    std::cout << Color::BOLD << "ARM [" << color;
    for (int i = 0; i < width; i++) {
        if (i < filled) std::cout << "=";
        else std::cout << "-";
    }
    std::cout << Color::RESET << Color::BOLD << "] " << armor << Color::RESET;
}

void Graphics::printSeparator(char c, int length) {
    std::cout << Color::DIM;
    for (int i = 0; i < length; i++) {
        std::cout << c;
    }
    std::cout << Color::RESET << std::endl;
}

void Graphics::printTitle(const std::string& title) {
    std::cout << "\n" << Color::BOLD << Color::BRIGHT_YELLOW;
    std::cout << "+";
    for (size_t i = 0; i < title.length() + 2; i++) std::cout << "=";
    std::cout << "+" << std::endl;
    std::cout << "| " << title << " |" << std::endl;
    std::cout << "+";
    for (size_t i = 0; i < title.length() + 2; i++) std::cout << "=";
    std::cout << "+" << Color::RESET << std::endl;
}

void Graphics::drawLogo() {
    std::cout << Color::BRIGHT_YELLOW << Color::BOLD;
    std::cout << R"(
    ===============================================================
    |                                                             |
    |     EEEEE   SSSS   CCCC    AAA   PPPP   EEEEE              |
    |     E      S      C       A   A  P   P  E                  |
    |     EEEE    SSS   C       AAAAA  PPPP   EEEE               |
    |     E          S  C       A   A  P      E                  |
    |     EEEEE  SSSS    CCCC   A   A  P      EEEEE              |
    |                                                             |
    |              FFFFF RRRR   OOO   M   M                      |
    |              F     R   R O   O  MM MM                      |
    |              FFFF  RRRR  O   O  M M M                      |
    |              F     R  R  O   O  M   M                      |
    |              F     R   R  OOO   M   M                      |
    |                                                             |
    |                  TTTTT  AAA   RRRR   K   K                 |
    |                    T   A   A  R   R  K  K                  |
    |                    T   AAAAA  RRRR   KKK                   |
    |                    T   A   A  R  R   K  K                  |
    |                    T   A   A  R   R  K   K                 |
    |                                                             |
    |                  Console Edition - v1.0                     |
    ===============================================================
    )" << Color::RESET << std::endl;
}

void Graphics::drawPlayerArt() {
    std::cout << Color::BRIGHT_GREEN;
    std::cout << R"(
        .-"""""-.
       /         \
      |  O     O  |    PMC Operative
      |     <>    |    
      |  \____/   |    Ready for combat
       \         /
        '-......-'
         ||    ||
         ||    ||
        _||    ||_
    )" << Color::RESET << std::endl;
}

void Graphics::drawScavArt() {
    std::cout << Color::YELLOW;
    std::cout << R"(
         _______
        /       \
       |  X   X  |     SCAV
       |    ^    |     
       |  \___/  |     Hostile!
        \_______/
          |   |
         /|   |\
        (_|   |_)
    )" << Color::RESET << std::endl;
}

void Graphics::drawEnemyArt() {
    std::cout << Color::BRIGHT_RED;
    std::cout << R"(
          ___
         /   \
        | @ @ |      Enemy PMC
        |  >  |      
        | === |      Heavily Armed!
         \___/
         /| |\
        / | | \
       |  | |  |
    )" << Color::RESET << std::endl;
}

void Graphics::drawWeaponArt() {
    std::cout << Color::BRIGHT_CYAN;
    std::cout << R"(
     ________________
    |________________|>    Your Weapon
     |  |  |  |  |  |
     |__|__|__|__|__|
    )" << Color::RESET << std::endl;
}

void Graphics::drawDeathScreen() {
    clearScreen();
    std::cout << Color::BRIGHT_RED << Color::BOLD;
    std::cout << R"(
    ========================================================
    |                                                      |
    |           Y   Y  OOO   U   U                        |
    |            Y Y  O   O  U   U                        |
    |             Y   O   O  U   U                        |
    |             Y   O   O  U   U                        |
    |             Y    OOO    UUU                         |
    |                                                      |
    |              DDD   III  EEEEE DDD                   |
    |              D  D   I   E     D  D                  |
    |              D   D  I   EEEE  D   D                 |
    |              D  D   I   E     D  D                  |
    |              DDD   III  EEEEE DDD                   |
    |                                                      |
    |              All gear and money lost...              |
    ========================================================
    )" << Color::RESET << std::endl;
    delay(2000);
}

void Graphics::drawVictoryScreen() {
    clearScreen();
    std::cout << Color::BRIGHT_GREEN << Color::BOLD;
    std::cout << R"(
    ========================================================
    |                                                      |
    |        EEEEE X   X TTTTT RRRR    AAA                |
    |        E      X X    T   R   R  A   A               |
    |        EEEE    X     T   RRRR   AAAAA               |
    |        E      X X    T   R  R   A   A               |
    |        EEEEE X   X   T   R   R  A   A               |
    |                                                      |
    |         SSSS  U   U  CCCC   CCCC                    |
    |        S      U   U C      C                        |
    |         SSS   U   U C      C                        |
    |            S  U   U C      C                        |
    |        SSSS    UUU   CCCC   CCCC                    |
    |                                                      |
    |           Extraction Successful!                     |
    ========================================================
    )" << Color::RESET << std::endl;
    delay(1500);
}

void Graphics::pressEnterToContinue() {
    std::cout << Color::DIM << "\nPress ENTER to continue..." << Color::RESET;
    std::cin.ignore();
    std::cin.get();
}

void Graphics::shootingAnimation() {
    std::cout << Color::BRIGHT_YELLOW;
    std::cout << "\n    +==============================+\n";
    std::cout << "    |                              |\n";
    std::cout << "    |        ";
    
    for (int i = 0; i < 3; i++) {
        std::cout << "BANG! " << std::flush;
        delay(200);
    }
    
    std::cout << "      |\n";
    std::cout << "    |         ****  ****           |\n";
    std::cout << "    |          ****  ****          |\n";
    std::cout << "    +==============================+\n";
    std::cout << Color::RESET;
    delay(500);
}
