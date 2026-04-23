#pragma once
#include <iostream>
#include <string>
#include <vector>

// ============================================================================
// REQUIRED TYPES AND CLASSES FOR TESTS
// ============================================================================

/**
 * Interface: Combatant
 * - Pure virtual: attack(), getAttackPower() const
 * - Virtual destructor
 */
// TODO: Define Combatant interface
class Combatant {
   public:
    virtual ~Combatant() = default;
    virtual void attack() = 0;
    virtual int getAttackPower() const = 0;
};
/**
 * Interface: Trader
 * - Pure virtual: trade(), getGold() const
 * - Virtual destructor
 */
// TODO: Define Trader interface
class Trader {
   public:
    virtual ~Trader() = default;
    virtual void trade() = 0;
    virtual int getGold() const = 0;
};
/**
 * Interface: QuestGiver
 * - Pure virtual: giveQuest(), getQuestName() const
 * - Virtual destructor
 */
// TODO: Define QuestGiver interface
class QuestGiver {
   public:
    virtual ~QuestGiver() = default;
    virtual void giveQuest() = 0;
    virtual std::string getQuestName() const = 0;
};
/**
 * Entity base class
 *
 * Requirements for tests:
 * - Constructor: Entity(name)
 * - Virtual destructor
 * - Const getter: getName()
 *
 * Hints:
 * - This class is inherited by classes that also inherit from the
 *   interfaces above. Think about what problem arises when a class
 *   inherits the same base through multiple paths, and how to solve it.
 *
 * Resources:
 * - https://en.cppreference.com/w/cpp/language/derived_class
 * - https://isocpp.org/wiki/faq/multiple-inheritance
 */
// TODO: Define Entity base class
class Entity {
   protected:
    std::string name_;

   public:
    Entity(const std::string& name) : name_(name) {}
    virtual ~Entity() = default;

    const std::string& getName() const { return name_; }
};
/**
 * Merchant class - Inherits from Entity, Combatant, and Trader
 *
 * Requirements for tests:
 * - Constructor: Merchant(name, attackPower, gold)
 * - Implements all Combatant and Trader methods
 * - Can be used through Entity*, Combatant*, or Trader* pointers
 */
// TODO: Define Merchant class
class Merchant : public virtual Entity, public Combatant, public Trader {
   private:
    int attackPower_;
    int gold_;

   public:
    Merchant(const std::string& name, int attackPower, int gold)
        : Entity(name), attackPower_(attackPower), gold_(gold) {}

    void attack() override { std::cout << name_ << " defends the shop!\n"; }

    int getAttackPower() const override { return attackPower_; }

    void trade() override { std::cout << name_ << " sells goods\n"; }

    int getGold() const override { return gold_; }
};
/**
 * QuestMaster class - Inherits from Entity, QuestGiver, and Trader
 *
 * Requirements for tests:
 * - Constructor: QuestMaster(name, questName, gold)
 * - Implements all QuestGiver and Trader methods
 * - Can be used through Entity*, QuestGiver*, or Trader* pointers
 */
// TODO: Define QuestMaster class
class QuestMaster : public virtual Entity, public QuestGiver, public Trader {
   private:
    std::string questName_;
    int gold_;

   public:
    QuestMaster(const std::string& name, const std::string& quest, int gold)
        : Entity(name), questName_(quest), gold_(gold) {}

    void giveQuest() override {
        std::cout << name_ << " offers quest: " << questName_ << "\n";
    }

    std::string getQuestName() const override { return questName_; }

    void trade() override { std::cout << name_ << " trades rare items\n"; }

    int getGold() const override { return gold_; }
};
/**
 * NPCManager class - Manages a collection of NPCs
 *
 * Requirements for tests:
 * - addNPC(Entity*)
 * - findNPC(name) - two overloads needed (think about const correctness)
 * - getNPCCount() const
 *
 * Hints:
 * - What should findNPC return when called on a const vs non-const manager?
 */
// TODO: Define NPCManager class
class NPCManager {
   private:
    std::vector<Entity*> npcs_;

   public:
    void addNPC(Entity* npc) { npcs_.push_back(npc); }

    Entity* findNPC(const std::string& name) {
        for (auto* npc : npcs_) {
            if (npc->getName() == name) {
                return npc;
            }
        }
        return nullptr;
    }

    const Entity* findNPC(const std::string& name) const {
        for (auto* npc : npcs_) {
            if (npc->getName() == name) {
                return npc;
            }
        }
        return nullptr;
    }

    int getNPCCount() const { return npcs_.size(); }
};
