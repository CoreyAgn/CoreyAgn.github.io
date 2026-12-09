#include <iostream>
#include <vector>
#include <string>

#include "Animals.h"
#include "Authentication.h"
#include "AnimalDatabase.h"
#include "InputValidation.h"
#include "CRUDAnimal.h"
#include "DatabaseInitialization.h"

#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/uri.hpp>

using namespace std;

//Function declarations
void printDogs(const vector<Dog>& dogList);
void printMonkeys(const vector<Monkey>& monkeyList);
void printNonReservedAnim(const vector<Monkey>& monkeyList, const vector<Dog>& dogList);
void displayMainMenu();
void displayLoginMenu();
mongocxx::database connectdb();

int main() try{
	
	//Declare animal vectors and initialize them
	vector<Dog> dogList;
	vector<Monkey> monkeyList;
	mongocxx::database db;

	//Attempt to connect to MongoDB Database
	try {
		db = connectdb();

		DatabaseInitialization::initializeDatabase(db);
	}
	catch (const exception& e) {
		cerr << "MongoDB connection failed: " << e.what() << endl;
		return 1;
	}

	Authentication auth;

	bool loggedIn = false;

	//While not logged in stay on login screen
	while (!loggedIn) {

		char choice = 'a';
		
		//Login / Register screen
		displayLoginMenu();

		if (!(cin >> choice)) {
			throw runtime_error("Input stream unavailable");
		}

		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		switch (choice) {
			//Register new users
		case '1':
			auth.registerUser(db);
			break;

			//login
		case '2':
			loggedIn = auth.loginUser(db);
			break;

			//Exit program
		case 'q':
			cout << "Exiting program" << endl;
			return 0;

		default:
			cout << "Invalid selection" << endl;
			break;
		}
	}
	
	//Clear the screen from login screen
	system("cls");
	
	
	//Attempts to load all animals into respective vectors by animal type
	if (!AnimalDatabase::getAnimals(db, dogList, monkeyList)) {
		cerr << "Failed to load animals from database" << endl;
		return 1;
	}


	//Main menu
	char choice = 'a';
	while (choice != 'q') {
		
		displayMainMenu();
		if (!(cin >> choice)) {
			throw runtime_error("Input stream unavailable");
		}

		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		switch (choice) {

		//Intake a new dog
		case '1':
			intakeNewDog(db, dogList);
			break;
		
		//Intake a new monkey
		case '2':
			intakeNewMonkey(db, monkeyList);
			break;
		
		//Reserve an animal
		case '3':
			reserveAnimal(db, dogList, monkeyList);
			break;
		
		//Unreserve an animal
		case '4':
			unreserveAnimal(db, dogList, monkeyList);
			break;

		//Print list of all dogs
		case '5':
			printDogs(dogList);
			break;

		//Print list of all monkeys
		case '6':
			printMonkeys(monkeyList);
			break;

		//Print list of all non reserved animals
		case '7':
			printNonReservedAnim(monkeyList, dogList);
			break;

		//Delete animal from the system
		case '8':
			deleteAnimal(db, dogList, monkeyList);
			break;

		//Exit menu and program
		case 'q':
			cout << "Good bye";
			break;

		default:
			cout << "Invalid selection" << endl;
			break;
		}
	}


	return 0;
}

catch (const exception& e) {
	cerr << "Critical Issue: " << e.what() << endl;
	return 1;
}


/*
* Print all dogs
* 
* @param vector dogList
*/
void printDogs(const vector<Dog>& dogList) {
	for (const Dog& dog : dogList) {
		cout << "Name: " << dog.getName() << " Training status: " << dog.gettrainingStatus()
			<< " Service country: " << dog.getinServiceCountry()
			<< " Reserved status: " << (dog.getReservedStatus() ? "True" : "False") << endl;
	}
}

/*
* Print all monkeys
* 
* @param vector monkeyList
*/
void printMonkeys(const vector<Monkey>& monkeyList) {
	for (const Monkey& monkey : monkeyList) {
		cout << "Name: " << monkey.getName() << " Training status: " << monkey.gettrainingStatus()
			<< " Service country: " << monkey.getinServiceCountry()
			<< " Reserved status: " << (monkey.getReservedStatus() ? "True" : "False") << endl;
	}
}

/*
* Print all non reserved animals
*
* @param vector monkeyList
* @param vector dogList
*/
void printNonReservedAnim(const vector<Monkey>& monkeyList, const vector<Dog>& dogList) {
	
	for (const Dog& dog : dogList) {

		if (dog.getReservedStatus() == true)
			continue;

		cout << "Name: " << dog.getName() << " Training status: " << dog.gettrainingStatus()
			<< " Service country: " << dog.getinServiceCountry()
			<< " Reserved status: " << (dog.getReservedStatus() ? "True" : "False") << endl;
	}

	for (const Monkey& monkey : monkeyList) {
		if (monkey.getReservedStatus() == true)
			continue;

		cout << "Name: " << monkey.getName() << " Training status: " << monkey.gettrainingStatus()
			<< " Service country: " << monkey.getinServiceCountry()
			<< " Reserved status: " << (monkey.getReservedStatus() ? "True" : "False") << endl;
	}

}




//Displays menu
void displayMainMenu() {
	cout << endl << endl;
	cout << "\t\t\t\tRescue Animal System Menu" << endl;
	cout << "[1] Intake a new dog" << endl;
	cout << "[2] Intake a new monkey" << endl;
	cout << "[3] Reserve an animal" << endl;
	cout << "[4] Unreserve an animal" << endl;
	cout << "[5] Print a list of all dogs" << endl;
	cout << "[6] Print a list of all monkeys" << endl;
	cout << "[7] Print a list of all animals that are not reserved" << endl;
	cout << "[8] Delete an animal from the system" << endl;
	cout << "[q] Quit application" << endl;
	cout << "Enter a menu selection" << endl;
}

//Displays login menu
void displayLoginMenu() {
	cout << endl << endl;
	cout << "[1] Register account" << endl;
	cout << "[2] Login" << endl;
	cout << "[q] Quit application" << endl;
	cout << "Enter a menu selection" << endl;
}







/*
* Provides database information
* and attempts to connect and verify connection
* 
*/
mongocxx::database connectdb() {

		static mongocxx::instance instance{};

			static mongocxx::client client{
				mongocxx::uri{"mongodb://localhost:27017"}
			};

			auto db = client["GraziosoRescue"];

			client["admin"].run_command(bsoncxx::builder::basic::make_document(
				bsoncxx::builder::basic::kvp("ping", 1)
			));

			return db;
		
}