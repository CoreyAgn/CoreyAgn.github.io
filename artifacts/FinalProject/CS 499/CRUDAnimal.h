#pragma once
#include <vector>
#include <mongocxx/database.hpp>
#include "Animals.h"

void intakeNewDog(mongocxx::database& db, std::vector<Dog>& dogList);
void intakeNewMonkey(mongocxx::database& db, std::vector<Monkey>& monkeyList);
void reserveAnimal(mongocxx::database& db, std::vector<Dog>& dogList, std::vector<Monkey>& monkeyList);
void unreserveAnimal(mongocxx::database& db, std::vector<Dog>& dogList, std::vector<Monkey>& monkeyList);
void deleteAnimal(mongocxx::database& db, std::vector<Dog>& dogList, std::vector<Monkey>& monkeyList);