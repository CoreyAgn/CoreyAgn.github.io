#pragma once
#include "Animals.h"
#include <mongocxx/database.hpp>

class AnimalDatabase {
public:
	static bool insertAnimal(
		mongocxx::database& db,
		 RescueAnimal& animal
	);

	static bool getAnimals(
		mongocxx::database& db,
		std::vector<Dog>& dogList,
		std::vector<Monkey>& monkeyList
	);

	static bool updateReservation(
		mongocxx::database& db,
		const RescueAnimal& animal,
		bool reserved
	);

	static bool deleteAnimal(
		mongocxx::database& db,
		const RescueAnimal& animal);
};