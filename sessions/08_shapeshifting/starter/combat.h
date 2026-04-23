#pragma once
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// ============================================================================
// REQUIRED TYPES AND CLASSES FOR TESTS
// ============================================================================

/**
 * Entity abstract base class - Polymorphic game entity
 *
 * Requirements for tests:
 * - Constructor: Entity(name, maxHealth, attackPower)
 * - Virtual destructor
 * - Const getters: getName(), getHealth(), isAlive()
 * - takeDamage(amount) - health cannot go below 0
 * - Three pure virtual functions: attack(Entity*), defend(), getType() const
 *
 * Hints:
 * - What makes a class abstract? How do you declare functions that
 *   derived classes MUST implement?
 * - Think about which members derived classes need to access
 *
 * Resources:
 * - https://en.cppreference.com/w/cpp/language/abstract_class
 */
class Entity {
   protected:
    // TODO: Add members
	 std::string name_;
    int health_;
    int maxHealth_;
    int attackPower_;

   public:
    // TODO: Implement Entity
	 Entity(const std::string& name, int maxHealth, int attackPower)
        : name_(name), health_(maxHealth), maxHealth_(maxHealth), attackPower_(attackPower) {}

    virtual ~Entity() = default;

    const std::string& getName() const { return name_; }
    int getHealth() const { return health_; }
    bool isAlive() const { return health_ > 0; }

    void takeDamage(int amount) { health_ = std::max(0, health_ - amount); }

    virtual void attack(Entity* target) = 0;
    virtual void defend() = 0;
    virtual std::string getType() const = 0;
};

/**
 * Warrior class - Melee combatant with armor
 *
 * Requirements for tests:
 * - Constructor: Warrior(name, health, attackPower, armor)
 * - attack: deals attackPower_ damage to target
 * - defend: prints a message
 * - getType: returns "Warrior"
 * - Getter: getArmor()
 */
class Warrior : public Entity {
   private:
    // TODO: Add members
	 int armor_;

   public:
    // TODO: Implement Warrior
	  Warrior(const std::string& name, int health, int attackPower, int armor)
        : Entity(name, health, attackPower), armor_(armor) {}

    void attack(Entity* target) override {
        std::cout << name_ << " slashes with sword for " << attackPower_ << " damage!\n";
        target->takeDamage(attackPower_);
    }

    void defend() override {
        std::cout << name_ << " raises shield (Armor: " << armor_ << ")\n";
    }

    std::string getType() const override { return "Warrior"; }

    int getArmor() const { return armor_; }
};

/**
 * Mage class - Spell caster with mana
 *
 * Requirements for tests:
 * - Constructor: Mage(name, health, attackPower, mana)
 * - attack: uses mana to deal damage (check the tests for the exact cost)
 * - defend: prints a message
 * - getType: returns "Mage"
 * - Getter: getMana()
 *
 * Hints:
 * - Read the test cases carefully to understand when attack succeeds or fails
 */
class Mage : public Entity {
   private:
    // TODO: Add members
	 int mana_;

   public:
    // TODO: Implement Mage
	 Mage(const std::string& name, int health, int attackPower, int mana)
        : Entity(name, health, attackPower), mana_(mana) {}

    void attack(Entity* target) override {
        if (mana_ >= 10) {
            std::cout << name_ << " casts fireball for " << attackPower_ << " damage!\n";
            target->takeDamage(attackPower_);
            mana_ -= 10;
        } else {
            std::cout << name_ << " has no mana!\n";
        }
    }

    void defend() override { std::cout << name_ << " casts shield spell\n"; }

    std::string getType() const override { return "Mage"; }

    int getMana() const { return mana_; }
};

/**
 * CombatSystem class - Manages combat between entities
 *
 * Requirements for tests:
 * - addCombatant(Entity*)
 * - executeTurn(attackerIndex, targetIndex)
 * - displayStatus() const
 * - getCombatantCount() const
 *
 * Hints:
 * - How do you store a collection of polymorphic objects?
 */
class CombatSystem {
   private:
    // TODO: Add members
	 std::vector<Entity*> combatants_;

   public:
    // TODO: Implement CombatSystem
	 void addCombatant(Entity* entity) { combatants_.push_back(entity); }

    void executeTurn(int attackerIndex, int targetIndex) {
        if (attackerIndex >= 0 && attackerIndex < static_cast<int>(combatants_.size()) &&
            targetIndex >= 0 && targetIndex < static_cast<int>(combatants_.size())) {
            Entity* attacker = combatants_[attackerIndex];
            Entity* target = combatants_[targetIndex];

            std::cout << "\nTurn: " << attacker->getName() << " attacks " << target->getName()
                      << "\n";
            attacker->attack(target);
            std::cout << target->getName() << " took damage\n";
        }
    }

    void displayStatus() const {
        std::cout << "\nCombat Status:\n";
        for (const auto* entity : combatants_) {
            std::cout << "  " << entity->getType() << ": " << entity->getName()
                      << " (hp: " << entity->getHealth() << "/" << entity->getHealth() << ")";

            if (const Warrior* w = dynamic_cast<const Warrior*>(entity)) {
                std::cout << ", Armor: " << w->getArmor();
            } else if (const Mage* m = dynamic_cast<const Mage*>(entity)) {
                std::cout << ", Mana: " << m->getMana();
            }
            std::cout << "\n";
        }
    }

    int getCombatantCount() const { return combatants_.size(); }
};
