#pragma once
#include <string>


class User {
private:
	std::string username;
	std::string passwordHash;

public:
	User(const std::string& username, const std::string& passwordHash);

	const std::string& getUsername() const;
	const std::string& getPasswordHash() const;
};