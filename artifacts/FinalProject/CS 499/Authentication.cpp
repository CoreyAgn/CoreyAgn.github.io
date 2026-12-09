#include "Authentication.h"
#include "UserDatabase.h"
#include <sstream>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <stdexcept>

#pragma comment(lib, "bcrypt.lib")



//Register user
void Authentication::registerUser(mongocxx::database& db) {

	std::string username;
	std::string password;
	bool properPassword = false;

	std::cout << "Enter username: " << std::endl;
	
	//Ensure input stream is valid
	if (!std::getline(std::cin, username)) {
		throw std::runtime_error("Input stream unavailable");
	}
	
	//Ensure username is not empty and does not contain whitespaces
	if (username.find_first_of(" \t\r\n\f\v") != std::string::npos || username.empty()) {
		std::cout << "username cannot be empty or contain a space" << std::endl;
		return;
	}

	//Ensure password meets length and special character requirements
	while (!properPassword) {
		std::cout << "Enter password:" << std::endl;
		std::cout << "Password must be between 8 and 30 characters and include atleast one special character: ! @ # $ %" << std::endl;
		
		
		//Ensure input stream is valid
		if (!std::getline(std::cin, password)) {
			throw std::runtime_error("Input stream unavailable");
		}


		properPassword = isValidPassword(password);

		if (!properPassword)
			std::cout << "password does not meet requirements" << std::endl;
	}

	if (registerUser(db, username, password)) {
		std::cout << "Account registered successfully" << std::endl;
	}
	else {
		std::cout << "Account registration failed" << std::endl;
	}

}

bool Authentication::registerUser(mongocxx::database& db, const std::string& username,
	const std::string& password) {
	
	std::string hashedPassword;

	if (username.empty() || !isValidPassword(password) || username.find_first_of(" \t\r\n\f\v") != std::string::npos){
		return false;
	}

	std::string normalizedUsername = normalizeUsername(username);

	//Verify username does not exist in database
	User existingUser("", "");

	try {
		if (UserDatabase::getUser(db, normalizedUsername, existingUser)) {
			std::cout << "Username already in use" << std::endl;
			return false;
		}

		hashedPassword = hashPassword(password);

		//Add user to database
		User newUser(normalizedUsername, hashedPassword);

		//Attempts to insert user to database
		return UserDatabase::insertUser(db, newUser);
	}

	catch (const std::exception& e) {
		std::cerr << "Registration error: " << e.what() << std::endl;
		return false;
	}


}

//Login user
bool Authentication::loginUser(mongocxx::database& db) {
	std::string username;
	std::string password;
	

	std::cout << "Enter username: " << std::endl;

	//Ensure input stream is valid
	if (!std::getline(std::cin, username)) {
		throw std::runtime_error("Input stream unavailable");
	}

	std::cout << "Enter password:" << std::endl;
	
	//Ensure input stream is valid
	if (!std::getline(std::cin, password)) {
		throw std::runtime_error("Input stream unavailable");
	}



	if (loginUser(db, username, password)) {
		std::cout << "Login successful" << std::endl;
		return true;
	}

	std::cout << "Invalid username or password" << std::endl;
	return false;
}

bool Authentication::loginUser(mongocxx::database& db, const std::string& username,
	const std::string& password) {
	std::string hashedPassword;

	if (username.empty() || password.empty()) {
		return false;
	}

	std::string normalizedUsername = normalizeUsername(username);

	//Attempts to find username in database, if found updates User object with information
	User existingUser("", "");

	try {
		if (!UserDatabase::getUser(db, normalizedUsername, existingUser)) {
			return false;
		}

		//Attempt to hash entered password
		hashedPassword = hashPassword(password);

		//If found user and password hash matches declare login success
		return hashedPassword == existingUser.getPasswordHash();

	}
	catch (const std::exception& e) {
		std::cerr << "Authentication error: " << e.what() << std::endl;
		return false;
	}
}


/*
* hash password with SHA_256 no salt
*
* @param string password
*/
std::string Authentication::hashPassword(const std::string& password) {

	PUCHAR pbInput = reinterpret_cast<PUCHAR>(const_cast<char*>(password.data()));
	ULONG cbInput = static_cast<ULONG>(password.size());
	std::vector<UCHAR> hashOutput(32);

	//hash password into hashOutput
	NTSTATUS status = BCryptHash(
		BCRYPT_SHA256_ALG_HANDLE,
		NULL,
		0,
		pbInput,
		cbInput,
		hashOutput.data(),
		static_cast<ULONG>(hashOutput.size())
	);

	//Determine successful hash
	if (!BCRYPT_SUCCESS(status))
		throw std::runtime_error("Password hashing failed");

	//Return hashed bytes to hexadecimal string
	return UCHARToHexString(hashOutput);
	
}

/*
* Turn UCHAR vector bytes into hexadecimal string
*
* @param vector UCHAR with hashed bytes
*/
std::string Authentication::UCHARToHexString(const std::vector<UCHAR>& hash) {

	std::ostringstream output;

	output << std::hex << std::setfill('0');

	for (UCHAR byte : hash) {
		output << std::setw(2) << static_cast<int>(byte);
	}
	
	return output.str();
}

//Determine if password meets length and symbol requirements
bool Authentication::isValidPassword(const std::string& password) {

	if (password.length() > 30 || password.length() < 8) {
		return false;
	}

	for (char c : password) {
		if (c == '!' || c == '@' ||
			c == '#' || c == '$' ||
			c == '%') {
			return true;
		}
	}

	return false;
}

//normalize username
std::string Authentication::normalizeUsername(const std::string& username) {
	std::string normalized = username;

	std::transform(normalized.begin(), normalized.end(),
		normalized.begin(), [](unsigned char c) {
		return std::tolower(c);
		});

	return normalized;
}
