#pragma once

#include <iostream>

class ATarget;

class ASpell {
	private:
		std::string name;
		std::string effects;
		ASpell();
		ASpell(const ASpell &other);
		ASpell &operator=(const ASpell &other);
	
	public:
		ASpell(const std::string& name, const std::string& effects);
		virtual ~ASpell();
		
		const std::string& getName() const;
		const std::string& getEffects() const;
		void launch(const ATarget &target);

		virtual ASpell* clone() const = 0;
};

#include "ATarget.hpp"