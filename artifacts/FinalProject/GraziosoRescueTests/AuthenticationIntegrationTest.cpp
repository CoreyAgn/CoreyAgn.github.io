#include "pch.h"
#include "Authentication.h"
#include "UserDatabase.h"
#include "DatabaseInitialization.h"

#include <mongocxx/instance.hpp>
#include <mongocxx/uri.hpp>
#include <mongocxx/client.hpp>

class AuthenticationIntegrationTest : public testing::Test {

protected:
	static mongocxx::instance instance;

	mongocxx::client client{
				mongocxx::uri{"mongodb://localhost:27017"}
	};

	mongocxx::database db;
	Authentication auth;

	void SetUp() {

		db = client["GraziosoRescueTest"];

		client["admin"].run_command(bsoncxx::builder::basic::make_document(
			bsoncxx::builder::basic::kvp("ping", 1)
		));

		DatabaseInitialization::initializeDatabase(db);
	}

	void TearDown() {
		db.drop();
	}
};

mongocxx::instance AuthenticationIntegrationTest::instance{};

TEST_F(AuthenticationIntegrationTest, ValidRegistration) {
	EXPECT_TRUE(auth.registerUser(db, "testUser", "Testing123!"));
}

TEST_F(AuthenticationIntegrationTest, DuplicateUsernameCapitilization) {
	ASSERT_TRUE(auth.registerUser(db, "testUser", "Testing123!"));
	EXPECT_FALSE(auth.registerUser(db, "TESTUSER", "Password123!"));
}

TEST_F(AuthenticationIntegrationTest, DuplicateUsernamesRegister) {
	ASSERT_TRUE(auth.registerUser(db, "testUser", "Testing123!"));
	EXPECT_FALSE(auth.registerUser(db, "testUser", "Password123!"));
}

TEST_F(AuthenticationIntegrationTest, EmptyUsernameRegister) {
	EXPECT_FALSE(auth.registerUser(db, "", "Testing123!"));
}

TEST_F(AuthenticationIntegrationTest, InvalidPasswordRegister) {
	EXPECT_FALSE(auth.registerUser(db, "testUser", "Testing123"));
}

TEST_F(AuthenticationIntegrationTest, ValidLogin) {
	ASSERT_TRUE(auth.registerUser(db, "testUser", "Testing123!"));
	EXPECT_TRUE(auth.loginUser(db, "testUser", "Testing123!"));
}

TEST_F(AuthenticationIntegrationTest, IncorrectPassword) {
	ASSERT_TRUE(auth.registerUser(db, "testUser", "Testing123!"));
	EXPECT_FALSE(auth.loginUser(db, "testUser", "WrongPassword123!"));
}

TEST_F(AuthenticationIntegrationTest, NonexistantUsername) {
	EXPECT_FALSE(auth.loginUser(db, "testUser", "Testing123!"));
}

TEST_F(AuthenticationIntegrationTest, EmptyLoginUsername) {
	EXPECT_FALSE(auth.loginUser(db, "", "Testing123!"));
}

TEST_F(AuthenticationIntegrationTest, EmptyLoginPassword) {
	ASSERT_TRUE(auth.registerUser(db, "testUser", "Testing123!"));
	EXPECT_FALSE(auth.loginUser(db, "testUser", ""));
}

TEST_F(AuthenticationIntegrationTest, CaseInsensitiveLogin) {
	ASSERT_TRUE(auth.registerUser(db, "testUser", "Testing123!"));
	EXPECT_TRUE(auth.loginUser(db, "TESTUser", "Testing123!"));
}

TEST_F(AuthenticationIntegrationTest, CaseSensitivePassword) {
	ASSERT_TRUE(auth.registerUser(db, "testUser", "TESTING123!"));
	EXPECT_FALSE(auth.loginUser(db, "testUser", "Testing123!"));
}

