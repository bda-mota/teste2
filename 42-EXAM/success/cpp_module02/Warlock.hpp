#ifndef WARLOCK_HPP
# define WARLOCK_HPP

#include <iostream>
#include <map>
#include "ASpell.hpp"
#include "SpellBook.hpp"

class Warlock {
	private:
		std::string name;
		std::string title;
		SpellBook book;


		Warlock();
		Warlock(const Warlock &other);
		Warlock &operator=(const Warlock &other);
	
	public:
		Warlock(const std::string& name, const std::string& title);
		virtual ~Warlock();
		
		const std::string& getName() const;
		const std::string& getTitle() const;
		void setTitle(const std::string& newTitle);
		void introduce() const;

		void learnSpell(ASpell *newSpell);
		void forgetSpell(std::string spellName);
		void launchSpell(std::string spellName, const ATarget &target);
};

#endif