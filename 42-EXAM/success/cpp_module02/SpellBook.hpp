#pragma once

#include <iostream>
#include <map>
#include "ASpell.hpp"

class SpellBook {
	private:
		std::map<std::string, ASpell*> spells;
		SpellBook(const SpellBook &other);
		SpellBook &operator=(const SpellBook &other);
		
		public:
		SpellBook();
		~SpellBook();

		void learnSpell(ASpell *newSpell);
		void forgetSpell(const std::string& spellName);
		ASpell* createSpell(const std::string& spell);
};