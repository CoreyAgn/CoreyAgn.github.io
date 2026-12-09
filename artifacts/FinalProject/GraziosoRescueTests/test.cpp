#include "pch.h"
#include "Authentication.h"

TEST(AuthenticationTests, ValidPassword) {
	EXPECT_TRUE(Authentication::isValidPassword("Testing123!"));
}

TEST(AuthenticationTests, ValidPasswordMaximumLength) {
	EXPECT_TRUE(Authentication::isValidPassword(std::string(29,'a') + "!"));
}

TEST(AuthenticationTests, ValidSymbols) {
	EXPECT_TRUE(Authentication::isValidPassword("Testing123!"));
	EXPECT_TRUE(Authentication::isValidPassword("Testing123@"));
	EXPECT_TRUE(Authentication::isValidPassword("Testing123#"));
	EXPECT_TRUE(Authentication::isValidPassword("Testing123$"));
	EXPECT_TRUE(Authentication::isValidPassword("Testing123%"));
}

TEST(AuthenticationTests, ShortPasswordLength) {
	EXPECT_FALSE(Authentication::isValidPassword("T123!"));
}

TEST(AuthenticationTests, InvalidPasswordSymbol) {
	EXPECT_FALSE(Authentication::isValidPassword("TestingWithNoSymbol"));
}

TEST(AuthenticationTests, EmptyPassword) {
	EXPECT_FALSE(Authentication::isValidPassword(""));
}

TEST(AuthenticationTests, OverMaximumPasswordLength) {
	EXPECT_FALSE(Authentication::isValidPassword(std::string(30, 'a') + "!"));
}

