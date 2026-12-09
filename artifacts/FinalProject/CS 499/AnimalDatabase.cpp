#include "AnimalDatabase.h"
#include "Dog.h"
#include "Monkey.h"

#include <iostream>
#include <vector>

#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/builder/basic/kvp.hpp>
#include <bsoncxx/json.hpp>

using bsoncxx::builder::basic::document;
using bsoncxx::builder::basic::kvp;


/*
* insert animal into database
*
* @param mongocxx::database db
* @param RescueAnimal animal
*/
bool AnimalDatabase::insertAnimal(mongocxx::database& db, RescueAnimal& animal) {

	
	try {

		//Create empty document
		document doc{};

		//Add fields and values to empty doc from animal
		doc.append(
			kvp("name", animal.getName()),
			kvp("gender", animal.getGender()),
			kvp("age", animal.getAge()),
			kvp("weight", animal.getWeight()),
			kvp("acquisitionDate", animal.getacquisitionDate()),
			kvp("acquisitionCountry", animal.getacquisitionCountry()),
			kvp("trainingStatus", animal.gettrainingStatus()),
			kvp("reserved", animal.getReservedStatus()),
			kvp("inServiceCountry", animal.getinServiceCountry()),
			kvp("animalType", animal.getAnimalType())
		);

		//If animal is dog adds dog specific attributes
		if (const Dog* dog = dynamic_cast<const Dog*>(&animal)) {
			doc.append(
				kvp("breed", dog->getBreed())
			);
		}

		//If animal is monkey adds monkey specific attributes
		else if (const Monkey* monkey = dynamic_cast<const Monkey*>(&animal)) {
			doc.append(
				kvp("tailLength", monkey->getTailLength()),
				kvp("height", monkey->getHeight()),
				kvp("bodyLength", monkey->getBodyLength()),
				kvp("species", monkey->getSpecies())
			);
		}

		auto collection = db["animals"];

		//Attempts to insert animal
		auto result = collection.insert_one(doc.view());
		
		//if successful adds mongoID to animal for reservation changes
		if (result) {
			std::string mongoId = result->inserted_id().get_oid().value.to_string();

			animal.setMongoId(mongoId);
			return true;
		}

		//Return false if animal wasnt added
		return false;
	}
	catch (const std::exception& e) {
		std::cerr << "Animal Insertion Failed " << e.what() << std::endl;
		return false;
	}
}

/*
* Adds all animals to respective 
* animal list
*
* @param mongocxx::database db
* @param vector<Dog> dogList
* @param vector<Monkey> monkeyList
*/
bool AnimalDatabase::getAnimals(mongocxx::database& db, std::vector<Dog>& dogList, std::vector<Monkey>& monkeyList) {

	try {
		//Creates temporary vectors
		std::vector<Dog> loadedDogs;
		std::vector<Monkey> loadedMonkeys;

		//Define collection and collect all results in database
		auto collection = db["animals"];
		auto cursor = collection.find({});

		//Populates vectors
		for (const auto& doc : cursor) {
			std::string name = std::string(doc["name"].get_string().value);
			std::string animalType = std::string(doc["animalType"].get_string().value);
			std::string gender = std::string(doc["gender"].get_string().value);
			int age = doc["age"].get_int32().value;
			double weight = doc["weight"].get_double().value;
			std::string acquisitionDate = std::string(doc["acquisitionDate"].get_string().value);
			std::string acquisitionCountry = std::string(doc["acquisitionCountry"].get_string().value);
			std::string trainingStatus = std::string(doc["trainingStatus"].get_string().value);
			bool reserved = doc["reserved"].get_bool().value;
			std::string inServiceCountry = std::string(doc["inServiceCountry"].get_string().value);
			std::string mongoId = doc["_id"].get_oid().value.to_string();

			//if animal is dog adds specific attributes and place in loadedDogs vector
			if (animalType == "Dog") {
				std::string breed = std::string(doc["breed"].get_string().value);
				Dog dog(
					name,
					breed,
					gender,
					age,
					weight,
					acquisitionDate,
					acquisitionCountry,
					trainingStatus,
					reserved,
					inServiceCountry
				);

				dog.setMongoId(mongoId);

				loadedDogs.push_back(dog);
			}

			//If animal is monkey adds specific attributes and places in loadedMonkeys vector
			else if (animalType == "Monkey") {
				std::string tailLength = std::string(doc["tailLength"].get_string().value);
				std::string height = std::string(doc["height"].get_string().value);
				std::string bodyLength = std::string(doc["bodyLength"].get_string().value);
				std::string species = std::string(doc["species"].get_string().value);

				Monkey monkey(
					name,
					gender,
					age,
					weight,
					acquisitionDate,
					acquisitionCountry,
					trainingStatus,
					reserved,
					inServiceCountry,
					tailLength,
					height,
					bodyLength,
					species
				);
				monkey.setMongoId(mongoId);

				loadedMonkeys.push_back(monkey);
			}
		}

		//Moves the vectors into referenced vectors
		dogList = std::move(loadedDogs);
		monkeyList = std::move(loadedMonkeys);

		return true;
	}


	catch (const std::exception& e) {
		std::cerr << "Getting all animals failed " << e.what() << std::endl;
		
		return false;
	}
}

/*
*updates the reservation status of specific animal
*
* @param mongocxx::database db
* @param RescueAnimal animal
* @param bool reserved
*/
bool AnimalDatabase::updateReservation(mongocxx::database& db,  const RescueAnimal& animal, bool reserved) {
	
	try {
		auto collection = db["animals"];

		//Filter using mongoID to prevent local vs database mismatch
		auto filter = bsoncxx::builder::basic::make_document(
			kvp("_id", bsoncxx::oid{ animal.getMongoId() }),
			kvp("reserved", !reserved)
		);

		//Sets reserved status of animal to @param reserved
		auto update = bsoncxx::builder::basic::make_document(
			kvp("$set", bsoncxx::builder::basic::make_document(
				kvp("reserved", reserved)
			))
		);

		//Updates the animal in database
		auto result = collection.update_one(
			filter.view(),
			update.view()
		);

		//Ensure animal was found and modified
		return result.has_value() && result->modified_count() == 1;
	}

	catch (const std::exception& e) {
		std::cerr << "Reservation update failed: " << e.what() << std::endl;
		return false;
	}
}

/*
*Deletes a specific animal from the database
*
* @param mongocxx::database db
* @param RescueAnimal animal
*/
bool AnimalDatabase::deleteAnimal(mongocxx::database& db, const RescueAnimal& animal) {

	try {
		auto collection = db["animals"];

		//Filter using mongoID to prevent local vs database mismatch
		auto filter = bsoncxx::builder::basic::make_document(
			kvp("_id", bsoncxx::oid{ animal.getMongoId() }));


		//Deletes the animal in database
		auto result = collection.delete_one(filter.view());

		//Ensure animal was found and deleted
		return result.has_value() && result->deleted_count() == 1;
	}

	catch (const std::exception& e) {
		std::cerr << "Animal deletion failed: " << e.what() << std::endl;
		return false;
	}
}