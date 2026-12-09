#pragma once
#include <string>

/*
* Base class for all rescue animals
* Contains shared attributes and methods used
* by derived animal classes
*/

class RescueAnimal {
protected: 
	//prevent direct construction through base class
	RescueAnimal() = default;

	//attributes shared by all rescue animals
	std::string name; 
	std::string animalType;
	std::string gender;
	int age = 0;
	double weight = 0;
	std::string acquisitionDate;
	std::string acquisitionCountry;
	std::string trainingStatus;
	bool reserved = false;
	std::string inServiceCountry;
	std::string mongoId;

public:

	//allows for proper destruction of derived objects
	virtual ~RescueAnimal() = default;

	//require derived classes to identify their animal type
	virtual std::string getAnimalType() const = 0;

	//getters for accessing animal attributes
	const std::string& getName() const{
		return name;
	}

	const std::string& getGender() const {
		return gender;
	}

	int getAge() const {
		return age;
	}

	double getWeight() const {
		return weight;
	}

	const std::string& getacquisitionDate() const {
		return acquisitionDate;
	}

	const std::string& getacquisitionCountry() const {
		return acquisitionCountry;
	}

	const std::string& gettrainingStatus() const {
		return trainingStatus;
	}

	bool getReservedStatus() const {
		return reserved;
	}

	const std::string& getinServiceCountry() const {
		return inServiceCountry;
	}

	std::string getMongoId() const {
		return mongoId;
	}

	//Setters for updating animal attributes
	void setAge(int age) {
		this->age = age;
	}

	void setWeight(double weight) {
		this->weight = weight;
	}

	void setTrainingStatus(const std::string& status) {
		this->trainingStatus = status;
	}

	void setReserveStatus(bool status) {
		this->reserved = status;
	}

	void setServiceCountry(const std::string& country) {
		this->inServiceCountry = country;
	}

	void setMongoId(const std::string& id) {
		mongoId = id;
	}
};