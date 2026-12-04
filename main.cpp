#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>

#include "healingcreature.h"
#include "stunningcreature.h"

int main()
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    int stamina = 50;
    int mana = 30;
    int capturedCount = 0;

    HealingCreature healer;
    StunningCreature stunner;

    Character* creatures[2] = { &healer, &stunner };

    std::cout << "=== CREATURE CATCHER ===\n";
    std::cout << "Capture both creatures to win!\n";
    std::cout << "Running out of stamina or mana ends the game.\n";
    std::cout << "Defeated creatures are automatically captured.\n";

    for (int i = 0; i < 2; i++) {
        Character* current = creatures[i];

        bool captured = false;
        bool stunned = false;

        std::cout << "\n" << current->getName() << " appeared!\n";
        

        while (!captured && stamina > 0 && mana > 0) {
            current->printArt();
            std::cout << "\n------------------------\n";
            std::cout << "Your stamina: " << stamina << "\n";
            std::cout << "Your mana: " << mana << "\n";
            std::cout << current->getName() << " health: "
                      << current->getHealth() << "\n";

            if (stunned) {
                std::cout << "You are stunned and miss this turn!\n";
                stunned = false;
            }
            else {
                std::cout << "\n1. Attack (10 damage)\n";
                std::cout << "2. Attempt capture\n";
                std::cout << "3. Heal (restore 20 stamina, cost 5 mana)\n";
                std::cout << "Choose an action: ";

                int choice;

                if (!(std::cin >> choice)) {
                    if (std::cin.eof()) {
                        return 0;
                    }

                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(),
                        '\n'
                    );

                    std::cout << "Please enter a number from 1 to 3.\n";
                    continue;
                }

                if (choice == 1) {
                    current->takeDamage(10);
                    std::cout << "You attack for 10 damage!\n";
                }
                else if (choice == 2) {
                    int captureChance = 25;

                    if (current->getHealth() <= 10) {
                        captureChance = 75;
                    }

                    int roll = std::rand() % 100;

                    if (roll < captureChance) {
                        captured = true;

                        std::cout << "You captured "
                                  << current->getName() << "!\n";
                    }
                    else {
                        std::cout << "Capture failed!\n";
                    }
                }
                else if (choice == 3) {
                    if (mana < 5) {
                        std::cout << "Not enough mana to heal!\n";
                        continue;
                    }

                    if (stamina == 100) {
                        std::cout << "Your stamina is already full!\n";
                        continue;
                    }

                    mana -= 5;

                    int previousStamina = stamina;
                    stamina += 20;

                    if (stamina > 100) {
                        stamina = 100;
                    }

                    std::cout << "You restored "
                              << stamina - previousStamina
                              << " stamina!\n";
                }
                else {
                    std::cout << "Please choose 1, 2, or 3.\n";
                    continue;
                }
            }

            if (captured || stamina <= 0 || mana <= 0) {
                break;
            }

            if (current->isDefeated()) {
                captured = true;

                std::cout << current->getName()
                          << " is defeated! You capture it!\n";

                break;
            }

            int damage = current->fightBack();
            stamina -= damage;

            if (stamina < 0) {
                stamina = 0;
            }

            if (i == 1) {
                stunned = stunner.didStun();
            }

            if (stamina > 0 && current->isDefeated()) {
                captured = true;

                std::cout << current->getName()
                          << " is exhausted! You capture it!\n";
            }
        }

        if (stamina <= 0 || mana <= 0) {
            break;
        }

        if (captured) {
            capturedCount++;

            std::cout << "Creatures captured: "
                      << capturedCount << "/2\n";
        }
    }

    if (capturedCount == 2) {
        std::cout << "\nYOU WIN! You captured both creatures!\n";
    }
    else {
        std::cout << "\nGAME OVER! You ran out of stamina or mana.\n";
        std::cout << "Creatures captured: "
                  << capturedCount << "/2\n";
    }

    return 0;
}