#pragma once
#include "RescueAnimal.h"

/*
* Dog class derived from RescueAnimal
* contains attributes specific to dogs
* and inherits shared rescue animal functionality
*/
class Dog : public RescueAnimal {
private:
	//Attribute specific to dogs
	std::string breed;

public:
	//Constructor with inherited and dog-specific attribute
	Dog(const std::string& name,
		const std::string& breed,
		const std::string& gender,
		int age,
		double weight,
		const std::string& acquisitionDate,
		const std::string& acquisitionCountry,
		const std::string& trainingStatus,
		bool reserved,
		const std::string& inServiceCountry)

		: breed(breed)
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
		return "Dog";
	}
	
	//Getter for dog specific attribute
	const std::string& getBreed() const{
		return this->breed;
	}
};