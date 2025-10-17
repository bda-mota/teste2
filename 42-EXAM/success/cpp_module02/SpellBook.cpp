#include "SpellBook.hpp"

SpellBook::SpellBook() {};
SpellBook::~SpellBook() {};

void SpellBook::learnSpell(ASpell *newSpell) {
	if (newSpell)
		spells[newSpell->getName()] = newSpell->clone();
}

void SpellBook::forgetSpell(const std::string& spellName) {
	std::map<std::string, ASpell*>::iterator it = spells.find(spellName);

	if (it != spells.end()) {
		delete it->second;
		spells.erase(it);
	}
}

ASpell* SpellBook::createSpell(const std::string& spell) {
	std::map<std::string, ASpell*>::iterator it = spells.find(spell);

	if (it != spells.end()) {
		return it->second->clone();
	}
	return NULL;
}