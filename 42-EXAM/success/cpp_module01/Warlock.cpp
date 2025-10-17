#include "Warlock.hpp"

Warlock::Warlock(const std::string& name, const std::string& title) : name(name), title(title) {
	std::cout << this->name << ": This looks like another boring day." << std::endl;
}

Warlock::~Warlock() {
	std::cout << this->name << ": My job here is done!" << std::endl;
}

const std::string& Warlock::getName() const { return this->name; }

const std::string& Warlock::getTitle() const { return this->title; }

void Warlock::setTitle(const std::string& newTitle) { this->title = newTitle; }


void Warlock::introduce() const {
	std::cout << getName() << ": I am " << getName() << ", " << getTitle() << "!"<< std::endl;
}

void Warlock::learnSpell(ASpell *newSpell) {
	spells[newSpell->getName()] = newSpell->clone();
}

void Warlock::forgetSpell(std::string spellName) {
	std::map<std::string, ASpell*>::iterator it = spells.find(spellName);

	if (it != spells.end()) {
		delete it->second;
		spells.erase(it);
	}
}

void Warlock::launchSpell(std::string spellName, const ATarget &target) {
	std::map<std::string, ASpell*>::iterator it = spells.find(spellName);

	if (it != spells.end()) {
		it->second->launch(target);
	}
}