#include "DatabaseInitialization.h"

#include <bsoncxx/builder/basic/array.hpp>
#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/builder/basic/kvp.hpp>
#include <mongocxx/database.hpp>
#include <mongocxx/options/index.hpp>
#include <algorithm>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::make_document;
using bsoncxx::builder::basic::make_array;

//Ensure database schemas and indexes are enforced
void DatabaseInitialization::initializeDatabase(mongocxx::database& db) {
	userSchema(db);
	animalSchema(db);
	createUserIndex(db);
}

// Ensures unique username index is created
void DatabaseInitialization::createUserIndex(mongocxx::database& db) {
	
	auto collection = db["users"];

	mongocxx::options::index options{};

	options.unique(true);

	collection.create_index(make_document(kvp("username", 1)), options);
}

//Creates schema for users
void DatabaseInitialization::userSchema(mongocxx::database& db) {

	//schema for user collection
	auto schema = make_document(
		kvp("$jsonSchema", make_document(
		kvp("bsonType", "object"),
		kvp("required", make_array("username", "passwordHash")),
		kvp("properties", make_document(
			kvp("username", make_document(
				kvp("bsonType", "string"),
				kvp("pattern", "^\\S+$"),
				kvp("description", "must be a string with no whitespace and is required")
			)),

			kvp("passwordHash", make_document(
				kvp("bsonType", "string"),
				kvp("pattern", "^[a-f0-9]{64}$"),
				kvp("description", "must be a 64-character hexadecimal string")
			))
		))
	)));

	//Find if collection already exists
	auto collection = db.list_collection_names();

	bool exists = std::find(
		collection.begin(),
		collection.end(),
		"users"
	) != collection.end();

	//If exists enforces schema
	if (exists) {
		db.run_command(make_document(
			kvp("collMod", "users"),
			kvp("validator", schema.view()),
			kvp("validationLevel", "strict"),
			kvp("validationAction", "error")
		));
	}

	//If doesnt exist create users collection
	else {
		db.run_command(make_document(
			kvp("create", "users"),
			kvp("validator", schema.view()),
			kvp("validationLevel", "strict"),
			kvp("validationAction", "error")
		));
	}
}

void DatabaseInitialization::animalSchema(mongocxx::database& db) {

	//schema for animal collection
	auto schema = make_document(
		kvp("$jsonSchema", make_document(
			kvp("bsonType", "object"),
			kvp("required", make_array(
				"_id",
				"name",
				"gender",
				"age",
				"weight",
				"acquisitionDate",
				"acquisitionCountry",
				"trainingStatus",
				"reserved",
				"inServiceCountry",
				"animalType")),

			//Define all 
			kvp("properties", make_document(
				kvp("_id", make_document(
					kvp("bsonType", "objectId")
				)),
				kvp("name", make_document(
					kvp("bsonType", "string")
				)),
				kvp("gender", make_document(
					kvp("bsonType", "string")
				)),
				kvp("age", make_document(
					kvp("bsonType", "int")
				)),
				kvp("weight", make_document(
					kvp("bsonType", "double")
				)),
				kvp("acquisitionDate", make_document(
					kvp("bsonType", "string")
				)),
				kvp("acquisitionCountry", make_document(
					kvp("bsonType", "string")
				)),
				kvp("trainingStatus", make_document(
					kvp("bsonType", "string")
				)),
				kvp("reserved", make_document(
					kvp("bsonType", "bool")
				)),
				kvp("inServiceCountry", make_document(
					kvp("bsonType", "string")
				)),
				kvp("animalType", make_document(
					kvp("bsonType", "string")
				)),
				kvp("breed", make_document(
					kvp("bsonType", "string")
				)),
				kvp("species", make_document(
					kvp("bsonType", "string")
				)),
				kvp("height", make_document(
					kvp("bsonType", "string")
				)),
				kvp("bodyLength", make_document(
					kvp("bsonType", "string")
				)),
				kvp("tailLength", make_document(
					kvp("bsonType", "string")
				))
			)),

			kvp("oneOf", make_array(

				make_document(
					kvp("required", make_array("breed")),
					kvp("properties", make_document(
						kvp("animalType", make_document(
							kvp("enum", make_array("Dog"))
						))
					))
				),

				make_document(
					kvp("required", make_array(
						"species",
						"tailLength",
						"height",
						"bodyLength")),
					kvp("properties", make_document(
						kvp("animalType", make_document(
							kvp("enum", make_array("Monkey"))
						))
					))
				))
			)
		))
	);


	//Find if collection already exists
	auto collection = db.list_collection_names();

	bool exists = std::find(
		collection.begin(),
		collection.end(),
		"animals"
	) != collection.end();

	//If exists enforces schema
	if (exists) {
		db.run_command(make_document(
			kvp("collMod", "animals"),
			kvp("validator", schema.view()),
			kvp("validationLevel", "strict"),
			kvp("validationAction", "error")
		));
	}

	//If doesnt exist create animals collection
	else {
		db.run_command(make_document(
			kvp("create", "animals"),
			kvp("validator", schema.view()),
			kvp("validationLevel", "strict"),
			kvp("validationAction", "error")
		));
	}
}
