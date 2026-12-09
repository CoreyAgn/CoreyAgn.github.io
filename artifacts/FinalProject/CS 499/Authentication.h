#pragma once
#define NOMINMAX
#include <mongocxx/database.hpp>
#include "user.h"
#include <Windows.h>
#include <bcrypt.h>
#include <string>
#include <vector>

class Authentication {
private:

	std::string normalizeUsername(const std::string& username);
	std::string UCHARToHexString(const std::vector<UCHAR>& hash);
	std::string hashPassword(const std::string& password);

public:
	void registerUser(mongocxx::database& db);
	bool registerUser(mongocxx::database& db, const std::string& username, const std::string& password);
	bool loginUser(mongocxx::database& db);
	bool loginUser(mongocxx::database& db, const std::string& username, const std::string& password);
	static bool isValidPassword(const std::string& password);
};

