#pragma once
#include "user.h"
#include <mongocxx/database.hpp>
#include <string>


class UserDatabase {
public:
	static bool insertUser(
		mongocxx::database& db,
		const User& user
	);

	static bool getUser(
		mongocxx::database& db,
		const std::string& username,
		User& user
	);
};