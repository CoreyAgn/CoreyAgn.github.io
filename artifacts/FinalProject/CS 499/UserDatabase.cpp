#include "UserDatabase.h"

#include <iostream>

#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/builder/basic/kvp.hpp>

using bsoncxx::builder::basic::document;
using bsoncxx::builder::basic::kvp;

/*
*Insert user into database
*
* @param mongocxx::database db
* @param User user
*/
bool UserDatabase::insertUser(mongocxx::database& db, const User& user) {

	try {

		//Create empty document
		document doc{};

		//Add fields and values to document
		doc.append(
			kvp("username", user.getUsername()),
			kvp("passwordHash", user.getPasswordHash()
			));

		//Use user collection
		auto collection = db["users"];

		//Attempt to add user to database
		auto result = collection.insert_one(doc.view());

		//Return true/false depending on successful insert
		return result.has_value();
	}
	catch (const std::exception& e) {
		std::cerr << "User insertion failed: " << e.what() << std::endl;
		return false;
	}
}

/*
*Finds a specific user with username
* 
* username is unique
*
* @param mongocxx::database db
* @param string username
* @param User user
* 
*/
bool UserDatabase::getUser(mongocxx::database& db, const std::string& username, User& user) {

	//Use users collection
	auto collection = db["users"];

	//Filter to search with username
	auto filter = bsoncxx::builder::basic::make_document(
		kvp("username", username)
	);

	//Attempts to find user based on username filter
	auto result = collection.find_one(filter.view());

	//If not found return false
	if (!result) {
		return false;
	}

	//Access retrieved BSON document
	auto doc = result->view();

	//Assign username and password from found user
	std::string existingUsername = std::string(doc["username"].get_string().value);
	std::string passwordHash = std::string(doc["passwordHash"].get_string().value);

	//Update calling functions User
	user = User(existingUsername, passwordHash);

	return true;
}