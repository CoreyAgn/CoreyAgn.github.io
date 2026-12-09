#include "InputValidation.h"
#include <iostream>
#include <limits>

using namespace std;


/*
* input validation for strings
*
* @param string with user prompt
* @param size_t max acceptable length of input
*/
string getValidString(const string& prompt, size_t maxLength) {
	string input;

	while (true) {
		cout << prompt << endl;

		if (!getline(cin, input)) {
			throw runtime_error("Input stream unavailable");
		}

		//Verify input string is not empty and does not exceed max length
		if (input.find_first_not_of(" \t\r\n\f\v") == string::npos || input.length() > maxLength) {
			cout << "Input must be between 1 and " << maxLength << " characters" << endl;
			continue;
		}

		return input;
	}
}

/*
* input validation for double
*
* @param string with user prompt
* @param double with max acceptable weight
*/
double getValidWeight(const string& prompt, double max) {
	double input;

	while (true) {
		cout << prompt << endl;

		//Validate input is whole or double number
		while (!(cin >> input)) {

			//Edge case if reaches EOF
			if (cin.eof() || cin.bad()) {
				throw runtime_error("Input stream unavailable");
			}

			cout << "Invalid input enter a number" << endl;
			cin.clear();
			cin.ignore(numeric_limits <streamsize>::max(), '\n');
		}

		cin.ignore(numeric_limits <streamsize>::max(), '\n');

		//Ensures input is finite and within threshold
		if (!isfinite(input) || input <= 0 || input > max) {
			cout << "Weight must be greater than 0 and less than " << max << endl;
			continue;
		}

		return input;
	}
}

/*
* input validation for bool
*
* @param string with user prompt
*/
bool getValidBool(const string& prompt) {
	string input;

	while (true) {
		cout << prompt << " answer True or False" << endl;

		if (!getline(cin, input)) {
			throw runtime_error("Input stream unavailable");
		}

		//Ensures input is true or false
		if (equalIgnoreCase(input, "true")) {
			return true;
		}

		if (equalIgnoreCase(input, "false")) {
			return false;
		}

		cout << "input must be True or False" << endl;
	}
}

/*
* input validation for age
*
* @param string with user prompt
* @param int with max acceptable age
*/
int getValidAge(const string& prompt, int max) {

	int input;

	while (true) {
		cout << prompt << endl;


		//Verify input is integer
		while (!(cin >> input)) {

			//Edge case if reaches EOF
			if (cin.eof() || cin.bad()) {
				throw runtime_error("Input stream unavailable");
			}

			cout << "Invalid input enter a whole number" << endl;
			cin.clear();
			cin.ignore(numeric_limits <streamsize>::max(), '\n');
		}

		cin.ignore(numeric_limits <streamsize>::max(), '\n');

		//Validate age is within thresholds
		if (input < 0 || input > max) {
			cout << "Age must be between 0 and " << max << endl;
			continue;
		}

		return input;
	}
}

/*
* compare two strings for equality regardless of
* capitalization
*
* @param string str1
* @param string str2
*/
bool equalIgnoreCase(const string& str1, const string& str2) {

	//If strings not same length cannot be equal
	if (str1.length() != str2.length()) {
		return false;
	}

	/* Goes character by character to determine equality
	* O(n) time but strings should be limited in size from
	* getValidString
	*/
	for (int i = 0; i < str1.length(); i++) {
		if (tolower(static_cast<unsigned char>(str1[i]))
			!= tolower(static_cast<unsigned char>(str2[i]))) {

			return false;
		}
	}

	//Return true if found equal
	return true;
}
