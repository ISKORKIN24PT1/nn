#include "test_authenticator.h"
#include <UnitTest++/UnitTest++.h>
#include <iostream>
#include <cstdio>

using namespace std;

namespace TestAuthenticatorHelpers {
    const string TEST_USERS_FILE = "test_users.txt";
    const string TEST_EMPTY_FILE = "test_empty.txt";
    const string TEST_CORRUPTED_FILE = "test_corrupted.txt";

    void createTestUsersFile() {
        ofstream file(TEST_USERS_FILE);
        file << "testuser:TestPassword123\n";
        file << "admin:Admin@123\n";
        file << "user1:Password1\n";
        file.close();
    }

    void createCorruptedUsersFile() {
        ofstream file(TEST_CORRUPTED_FILE);
        file << "user_without_colon\n";
        file << ":password_only\n";
        file << "only_login:\n";
        file.close();
    }

    void cleanupTestFiles() {
        remove(TEST_USERS_FILE.c_str());
        remove(TEST_EMPTY_FILE.c_str());
        remove(TEST_CORRUPTED_FILE.c_str());
    }

    bool fileContainsString(const string& filename, const string& searchString) {
        ifstream file(filename);
        string line;
        
        while (getline(file, line)) {
            if (line.find(searchString) != string::npos) {
                return true;
            }
        }
        return false;
    }
}

// Тест 1: Загрузка пользователей из корректного файла
TEST(Authenticator_LoadUsersFromFile) {
    TestAuthenticatorHelpers::createTestUsersFile();
    
    Authenticator auth;
    bool result = auth.loadUsersFromFile(TestAuthenticatorHelpers::TEST_USERS_FILE);
    
    CHECK_EQUAL(true, result);
    
    TestAuthenticatorHelpers::cleanupTestFiles();
}

// Тест 2: Загрузка из несуществующего файла
TEST(Authenticator_LoadUsersFromNonExistentFile) {
    Authenticator auth;
    bool result = auth.loadUsersFromFile("non_existent_file.txt");
    
    CHECK_EQUAL(false, result);
}

// Тест 3: Загрузка из битого файла
TEST(Authenticator_LoadUsersFromCorruptedFile) {
    TestAuthenticatorHelpers::createCorruptedUsersFile();
    
    Authenticator auth;
    bool result = auth.loadUsersFromFile(TestAuthenticatorHelpers::TEST_CORRUPTED_FILE);
    
    // Должен вернуть true, так как корректные строки все равно загрузятся
    CHECK_EQUAL(true, result);
    
    TestAuthenticatorHelpers::cleanupTestFiles();
}

// Тест 4: Проверка вычисления хеша
TEST(Authenticator_ComputeHash) {
    Authenticator auth;
    
    string salt = "4F9C429F5C6884DB";
    string password = "TestPassword123";
    
    string hash = auth.computeHash(salt, password);
    
    // Проверяем, что хеш имеет правильную длину для SHA-256 (64 hex символа)
    CHECK_EQUAL(64, hash.length());
    
    // Проверяем, что хеш состоит только из hex символов
    for (char c : hash) {
        bool isHex = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
        CHECK_EQUAL(true, isHex);
    }
}

// Тест 5: Успешная аутентификация
TEST(Authenticator_AuthenticateSuccess) {
    TestAuthenticatorHelpers::createTestUsersFile();
    
    Authenticator auth;
    auth.loadUsersFromFile(TestAuthenticatorHelpers::TEST_USERS_FILE);
    
    string login = "testuser";
    string salt = "4F9C429F5C6884DB";
    string password = "TestPassword123";
    
    // Вычисляем хеш на клиенте (эмулируем клиентскую часть)
    string clientHash = auth.computeHash(salt, password);
    
    bool result = auth.authenticate(login, salt, clientHash);
    
    CHECK_EQUAL(true, result);
    
    TestAuthenticatorHelpers::cleanupTestFiles();
}

// Тест 6: Неуспешная аутентификация (неверный пароль)
TEST(Authenticator_AuthenticateWrongPassword) {
    TestAuthenticatorHelpers::createTestUsersFile();
    
    Authenticator auth;
    auth.loadUsersFromFile(TestAuthenticatorHelpers::TEST_USERS_FILE);
    
    string login = "testuser";
    string salt = "4F9C429F5C6884DB";
    string wrongPassword = "WrongPassword";
    
    string clientHash = auth.computeHash(salt, wrongPassword);
    bool result = auth.authenticate(login, salt, clientHash);
    
    CHECK_EQUAL(false, result);
    
    TestAuthenticatorHelpers::cleanupTestFiles();
}

// Тест 7: Неуспешная аутентификация (неверный логин)
TEST(Authenticator_AuthenticateWrongLogin) {
    TestAuthenticatorHelpers::createTestUsersFile();
    
    Authenticator auth;
    auth.loadUsersFromFile(TestAuthenticatorHelpers::TEST_USERS_FILE);
    
    string wrongLogin = "nonexistentuser";
    string salt = "4F9C429F5C6884DB";
    string password = "TestPassword123";
    
    string clientHash = auth.computeHash(salt, password);
    bool result = auth.authenticate(wrongLogin, salt, clientHash);
    
    CHECK_EQUAL(false, result);
    
    TestAuthenticatorHelpers::cleanupTestFiles();
}
