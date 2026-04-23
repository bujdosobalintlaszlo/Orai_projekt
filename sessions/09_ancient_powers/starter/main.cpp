#include "npc.h"

#include <iostream>

int main() {
    std::cout << "================================\n";
    std::cout << "  ANCIENT POWERS\n";
    std::cout << "================================\n";

    // TODO: Create Merchant
    // - Name: "Bob", Attack: 20, Gold: 100
	 Merchant b("Bob",20,100);
    // TODO: Create QuestMaster
    // - Name: "Sage", Quest: "Find the Artifact", Gold: 50
	 QuestMaster q("Sage","Find the Artifact",50);
    // TODO: Test multiple inheritance
    // - Call attack() and trade() on Merchant
    // - Call giveQuest() and trade() on QuestMaster
	 b.attack();
	 b.trade();
	 q.giveQuest();
	 q.trade();
    // TODO: Test polymorphism through interfaces
    // - Store as Combatant*, Trader*, QuestGiver*
    // - Call interface methods
	 Combatant* c = &b;
    std::cout << "Combatant: ";
    c->attack();

    Trader* t1 = &b;
    std::cout << "Trader: ";
    t1->trade();

    QuestGiver* qg = &q;
    std::cout << "\nQuestGiver: ";
    qg->giveQuest();

    Trader* t2 = &q;
    std::cout << "Trader: ";
    t2->trade();
    // TODO: Create NPCManager
	 NPCManager m;
	 m.addNPC(&b);
    m.addNPC(&q);
    // TODO: Test const overloading
    // - Non-const findNPC
    // - Const findNPC
	 Entity* found1 = m.findNPC("Bob");
    if (found1) {
        std::cout << "found: " << found1->getName() << "\n";
    }

    const NPCManager& constManager = m;
    const Entity* found2 = constManager.findNPC("Sage");
    if (found2) {
        std::cout << "found: " << found2->getName() << "\n";
    }
    return 0;
}
