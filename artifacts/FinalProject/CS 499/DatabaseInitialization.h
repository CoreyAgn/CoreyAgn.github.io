#pragma once
#include <mongocxx/database.hpp>

class DatabaseInitialization {
private:
	static void userSchema(mongocxx::database& db);
	static void createUserIndex(mongocxx::database& db);
	static void animalSchema(mongocxx::database& db);
public:
	static void initializeDatabase(mongocxx::database& db);
};