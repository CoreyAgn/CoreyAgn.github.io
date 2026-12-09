#pragma once
#include "RescueAnimal.h"

/*
* Monkey class derived from RescueAnimal
* contains attributes specific to monkeys
* and inherits shared rescue animal functionality
*/
class Monkey : public RescueAnimal {
private:
	//Attributes specific to monkeys
	std::string tailLength;
	std::string height;
	std::string bodyLength;
	std::string species;
public:
	//Constructor with inherited and monkey-specific attributes
	Monkey(const std::string& name,
		const std::string& gender,
		int age,
		double weight,
		const std::string& acquisitionDate,
		const std::string& acquisitionCountry,
		const std::string& trainingStatus,
		bool reserved,
		const std::string& inServiceCountry,
		const std::string& tailLength,
		const std::string& height,
		const std::string& bodyLength,
		const std::string& species)

		: tailLength(tailLength),
		height(height),
		bodyLength(bodyLength),
		species(species)
	{
		this->name = name;
		this->gender = gender;
		this->age = age;
		this->weight = weight;
		this->acquisitionDate = acquisitionDate;
		this->acquisitionCountry = acquisitionCountry;
		this->trainingStatus = trainingStatus;
		this->reserved = reserved;
		this->inServiceCountry = inServiceCountry;
	}

	//Required animal type method from RescueAnimal
	std::string getAnimalType() const override {
		return "Monkey";
	}

	//Getters for monkey-specific attributes
	const std::string& getTailLength() const {
		return this->tailLength;
	}

	const std::string& getHeight() const {
		return this->height;
	}

	const std::string& getBodyLength() const {
		return this->bodyLength;
	}

	const std::string& getSpecies() const {
		return this->species;
	}

	//Setters for updating monkey-specific attributes
	void setTailLength(const std::string& tailLength) {
		this->tailLength = tailLength;
	}

	void setHeight(const std::string& height) {
		this->height = height;
	
	}

	void setBodyLength(const std::string& bodyLength) {
		this->bodyLength = bodyLength;
	}
};