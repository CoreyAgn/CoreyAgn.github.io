#pragma once
#include <string>


std::string getValidString(const std::string& prompt, size_t maxLength);
double getValidWeight(const std::string& prompt, double max);
bool getValidBool(const std::string& prompt);
int getValidAge(const std::string& prompt, int max);
bool equalIgnoreCase(const std::string& str1, const std::string& str2);