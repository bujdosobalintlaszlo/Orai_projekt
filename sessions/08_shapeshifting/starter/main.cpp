#include "combat.h"

#include <iostream>

int main() {
    std::cout << "================================\n";
    std::cout << "  SHAPESHIFTING (POLYMORPHISM)\n";
    std::cout << "================================\n";

    // TODO: Create Warrior
    // - Name: "Conan", Health: 150, Attack: 30, Armor: 50
	 Warrior w("Conan",150,30,50);
    // TODO: Create Mage
    // - Name: "Gandalf", Health: 80, Attack: 40, Mana: 100
	 Mage g("Gandalf",80,40,100);
    // TODO: Create CombatSystem
	 CombatSystem combat;
    // TODO: Add combatants to system
    combat.addCombatant(&w);
    combat.addCombatant(&g);
    // TODO: Display initial status
	 combat.displayStatus();
    // TODO: Execute combat turns
    // - Warrior attacks Mage
    // - Mage attacks Warrior
	 combat.executeTurn(0, 1);
	 combat.executeTurn(1, 0);
    // TODO: Display final status
    combat.displayStatus();
    // TODO: Demonstrate polymorphism
    // - Store in Entity* array
    // - Call virtual functions
	 Entity* entities[] = {&w, &g};

    for (int i = 0; i < 2; ++i) {
        std::cout << "\n" << entities[i]->getType() << ": " << entities[i]->getName() << "\n";
        entities[i]->defend();
    }

    std::cout << "Final survivors:\n";
    for (int i = 0; i < 2; ++i) {
        if (entities[i]->isAlive()) {
            std::cout << entities[i]->getName() << " (hp: " << entities[i]->getHealth()
                      << ")\n";
        }
    }
    return 0;
}
