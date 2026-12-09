#include "CRUDAnimal.h"
#include "InputValidation.h"
#include "AnimalDatabase.h"

#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <stdexcept>

using namespace std;

/*
* intake new dog to system
*
* @param vector dogList
*/
void intakeNewDog(mongocxx::database& db, vector<Dog>& dogList) {

	//Get constructor values
	string name = getValidString("What is the dogs name?", 100);
	string breed = getValidString("What is the dogs breed?", 100);
	string gender = getValidString("What is the dogs gender?", 100);
	int age = getValidAge("What is the dogs age? Answer will be rounded to lowest whole number", 100);
	double weight = getValidWeight("What is the dogs weight?", 10000);
	string acqDate = getValidString("What is the dog's acquisition date?", 100);
	string acqCountry = getValidString("What is the dogs acquisition country", 100);
	string trainingStatus = getValidString("What is the dogs training status", 30);
	bool reserved = getValidBool("Is the dog reserved");
	string inServiceCountry = getValidString("What is the dogs service country", 100);

	//Add dog to vector
	Dog dog(name, breed, gender, age, weight, acqDate,
		acqCountry, trainingStatus, reserved, inServiceCountry);
	if (AnimalDatabase::insertAnimal(db, dog)) {
		dogList.push_back(dog);
		cout << "Dog added successfully" << endl;
	}
	else {
		cout << "Failed to add dog" << endl;
	}
}

/*
* intake new monkey to system
*
* @param vector monkeyList
*/
void intakeNewMonkey(mongocxx::database& db, vector<Monkey>& monkeyList) {

	//List of valid monkey species for rescue program
	vector<string> validMonkeySpecies = {
		"capuchin",
		"guenon",
		"macaque",
		"marmoset",
		"squirrel monkey",
		"tamarin"
	};

	//Takes species value to determine animal eligibility
	string species = getValidString("What is the monkeys species", 100);
	bool validSpecies = false;

	//If monkey species matches continues with intake else return to menu
	for (int i = 0; i < validMonkeySpecies.size(); i++) {
		if (equalIgnoreCase(species, validMonkeySpecies.at(i))) {
			validSpecies = true;
			break;
		}
	}
	if (!validSpecies) {
		cout << "Invalid monkey species" << endl;
		return;
	}

	//Getting inputs for monkey constructor
	string name = getValidString("What is the monkeys name?", 100);
	string gender = getValidString("What is the monkeys gender?", 100);
	int age = getValidAge("What is the monkeys age? Answer will be rounded to lowest whole number", 100);
	double weight = getValidWeight("What is the monkeys weight?", 10000);
	string acqDate = getValidString("What is the monkeys acquisition date?", 100);
	string acqCountry = getValidString("What is the monkeys acquisition country", 100);
	string trainingStatus = getValidString("What is the monkeys training status", 30);
	bool reserved = getValidBool("Is the monkeys reserved");
	string inServiceCountry = getValidString("What is the monkeys service country", 100);
	string tailLength = getValidString("What is the monkeys tail length", 40);
	string height = getValidString("What is the monkeys height", 40);
	string bodyLength = getValidString("What is the monkeys body length", 40);

	//Adding monkey to monkeyList
	Monkey monkey(name, gender, age, weight, acqDate, acqCountry, trainingStatus,
		reserved, inServiceCountry, tailLength, height, bodyLength, species);

	if (AnimalDatabase::insertAnimal(db, monkey)) {
		monkeyList.push_back(monkey);
		cout << "Monkey successfully added" << endl;
	}
	else {
		cout << "Failed to add monkey" << endl;
	}

}

/*
* reserve eligible animal
*
* @param vector dogList
* @param vector monkeyList
*/
void reserveAnimal(mongocxx::database& db, vector<Dog>& dogList, vector<Monkey>& monkeyList) {

	//Take input to determine type of reservation
	char choice;
	cout << "Enter 1 for specific animal reservation." << endl
		<< "Enter 2 for general animal reservation." << endl;


	if (!(cin >> choice)) {
		throw runtime_error("Input stream unavailable");
	}

	cin.ignore(numeric_limits<streamsize>::max(), '\n');

	//Reserves animal based on name, animal type, service country, and reserve status being false
	if (choice == '1') {
		string animalType = getValidString("Enter animal type (dog or monkey)", 100);

		//If animal isnt dog or monkey go back to menu
		if (!equalIgnoreCase(animalType, "dog") && !equalIgnoreCase(animalType, "monkey")) {
			cout << "Invalid animal type" << endl;
			return;
		}

		string name = getValidString("Enter the animals name", 100);
		string inServiceCountry = getValidString("Enter the animals service country", 100);

		//If dog found set reserved status to true and return
		if (equalIgnoreCase(animalType, "dog")) {
			for (Dog& dog : dogList) {
				if (equalIgnoreCase(dog.getName(), name) &&
					equalIgnoreCase(dog.getinServiceCountry(), inServiceCountry)
					&& !dog.getReservedStatus()) {

					//Attempt to reserve animal in db
					if (AnimalDatabase::updateReservation(db, dog, true)) {
						dog.setReserveStatus(true);
						cout << dog.getName() << " in country " << dog.getinServiceCountry() << " has been reserved"
							<< endl;
					}
					else {
						cout << "Failed to reserve animal" << endl;
					}

					return;
				}
			}
		}

		//If monkey found set reserved status to true and return
		else if (equalIgnoreCase(animalType, "monkey")) {
			for (Monkey& monkey : monkeyList) {
				if (equalIgnoreCase(monkey.getName(), name) &&
					equalIgnoreCase(monkey.getinServiceCountry(), inServiceCountry)
					&& !monkey.getReservedStatus()) {

					//Attempt to reserve animal in db
					if (AnimalDatabase::updateReservation(db, monkey, true)) {
						monkey.setReserveStatus(true);
						cout << monkey.getName() << " in country " << monkey.getinServiceCountry() << " has been reserved"
							<< endl;
					}
					else {
						cout << "Failed to reserve animal" << endl;
					}
					return;
				}
			}
		}

		//Display not found message to user
		cout << "Animal not found" << endl;
		return;
	}

	//Reserves animal based on animal type, service country, and reserve status false
	else if (choice == '2') {
		string animalType = getValidString("Enter animal type (dog or monkey)", 6);

		//If animal isnt dog or monkey go back to menu
		if (!equalIgnoreCase(animalType, "dog") && !equalIgnoreCase(animalType, "monkey")) {
			cout << "Invalid animal type" << endl;
			return;
		}

		string inServiceCountry = getValidString("Enter the animals service country", 100);

		if (equalIgnoreCase(animalType, "dog")) {
			for (Dog& dog : dogList) {
				if (equalIgnoreCase(dog.getinServiceCountry(), inServiceCountry) && !dog.getReservedStatus()) {

					//Attempt to reserve animal in db
					if (AnimalDatabase::updateReservation(db, dog, true)) {
						dog.setReserveStatus(true);
						cout << dog.getName() << " in country " << dog.getinServiceCountry() << " has been reserved"
							<< endl;
					}
					else {
						cout << "Failed to reserve animal" << endl;
					}

					return;
				}
			}
		}
		else if (equalIgnoreCase(animalType, "monkey")) {
			for (Monkey& monkey : monkeyList) {
				if (equalIgnoreCase(monkey.getinServiceCountry(), inServiceCountry) && !monkey.getReservedStatus()) {

					//Attempt to reserve animal in db
					if (AnimalDatabase::updateReservation(db, monkey, true)) {
						monkey.setReserveStatus(true);
						cout << monkey.getName() << " in country " << monkey.getinServiceCountry() << " has been reserved"
							<< endl;
					}
					else {
						cout << "Failed to reserve animal" << endl;
					}

					return;
				}
			}
		}

		//Display not found message to user
		cout << "Animal not found" << endl;
		return;
	}

	//If choice not 1 or 2 outputs to user and returns to menu
	cout << "Invalid choice" << endl;
}

/*
* unreserve eligible animal
*
* @param vector dogList
* @param vector monkeyList
*/
void unreserveAnimal(mongocxx::database& db, vector<Dog>& dogList, vector<Monkey>& monkeyList) {
	string animalType = getValidString("Enter animal type (dog or monkey)", 100);

	//If animal isnt dog or monkey go back to menu
	if (!equalIgnoreCase(animalType, "dog") && !equalIgnoreCase(animalType, "monkey")) {
		cout << "Invalid animal type" << endl;
		return;
	}

	string name = getValidString("Enter the animals name", 100);
	string inServiceCountry = getValidString("Enter the animals service country", 100);

	//unreserves animal based on animal type, service country, and reserve status true
	//finds first animal that matches criteria
	if (equalIgnoreCase(animalType, "dog")) {
		for (Dog& dog : dogList) {
			if (equalIgnoreCase(dog.getName(), name) && equalIgnoreCase(dog.getinServiceCountry(), inServiceCountry)
				&& dog.getReservedStatus()) {

				//Attempt to unreserve animal in db
				if (AnimalDatabase::updateReservation(db, dog, false)) {
					dog.setReserveStatus(false);
					cout << dog.getName() << " in country " << dog.getinServiceCountry() << " has been unreserved"
						<< endl;
				}
				else {
					cout << "Failed to unreserve animal" << endl;
				}
				return;
			}
		}
	}

	else if (equalIgnoreCase(animalType, "monkey")) {
		for (Monkey& monkey : monkeyList) {
			if (equalIgnoreCase(monkey.getName(), name) && equalIgnoreCase(monkey.getinServiceCountry(), inServiceCountry)
				&& monkey.getReservedStatus()) {

				//Attempt to unreserve animal in db
				if (AnimalDatabase::updateReservation(db, monkey, false)) {
					monkey.setReserveStatus(false);
					cout << monkey.getName() << " in country " << monkey.getinServiceCountry() << " has been unreserved"
						<< endl;
				}
				else {
					cout << "Failed to unreserve animal" << endl;
				}
				return;
			}
		}
	}

	//If no animal found outputs to user
	cout << "Animal not found" << endl;
	return;
}

/*
* Deletes a specific animal from the system
*
* @param mongocxx::database db
* @param vector dogList
* @param vector monkeyList
*/
void deleteAnimal(mongocxx::database& db, vector<Dog>& dogList, vector<Monkey>& monkeyList) {

	string animalType = getValidString("Enter animal type (dog or monkey)", 100);

	//Validate animal type
	if (!equalIgnoreCase(animalType, "dog") && !equalIgnoreCase(animalType, "monkey")) {
		cout << "Invalid animal type" << endl;
		return;
	}

	//Get values to determine correct animal
	string name = getValidString("Enter the animals name", 100);
	string inServiceCountry = getValidString("Enter the animals service country", 100);
	string acquisitionDate = getValidString("Enter the animals acquisition date", 100);

	//Search dog list
	if (equalIgnoreCase(animalType, "dog")) {
		for (auto it = dogList.begin(); it != dogList.end(); it++) {
			if (equalIgnoreCase(it->getinServiceCountry(), inServiceCountry) &&
				equalIgnoreCase(it->getName(), name) &&
				equalIgnoreCase(it->getacquisitionDate(), acquisitionDate)) {


				if (!getValidBool("Are you sure you want to delete this animal")) {
					cout << "Deletion cancelled" << endl;
					return;
				}

				//Attempt to delete dog from database
				if (AnimalDatabase::deleteAnimal(db, *it)) {
					dogList.erase(it);
					cout << "Dog successfully deleted" << endl;
				}
				else {
					cout << "Failed to delete dog" << endl;
				}

				return;
			}
		}
	}

	//Search monkey list
	else if (equalIgnoreCase(animalType, "monkey")) {
		for (auto it = monkeyList.begin(); it != monkeyList.end(); it++) {
			if (equalIgnoreCase(it->getinServiceCountry(), inServiceCountry) &&
				equalIgnoreCase(it->getName(), name) &&
				equalIgnoreCase(it->getacquisitionDate(), acquisitionDate)) {

				if (!getValidBool("Are you sure you want to delete this animal")) {
					cout << "Deletion cancelled" << endl;
					return;
				}

				//Attempt to delete monkey from database
				if (AnimalDatabase::deleteAnimal(db, *it)) {
					monkeyList.erase(it);
					cout << "Monkey successfully deleted" << endl;
				}
				else {
					cout << "Failed to delete monkey" << endl;
				}

				return;
			}
		}
	}

	cout << "Animal not found" << endl;
}