#include "test_logger.h"
#include "logger.h"  // Добавляем заголовок логгера
#include <UnitTest++/UnitTest++.h>
#include <fstream>
#include <thread>
#include <vector>
#include <string>    // Добавляем для std::string

using namespace std;

namespace TestLoggerHelpers {
    const string TEST_LOG_FILE = "test_log.log";

    void cleanupTestFiles() {
        remove(TEST_LOG_FILE.c_str());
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

// Тест 1: Создание логгера
TEST(Logger_Creation) {
    TestLoggerHelpers::cleanupTestFiles();
    
    Logger logger(TestLoggerHelpers::TEST_LOG_FILE);
    
    // Проверяем, что файл создался
    ifstream file(TestLoggerHelpers::TEST_LOG_FILE);
    CHECK_EQUAL(true, file.good());
    
    TestLoggerHelpers::cleanupTestFiles();
}

// Тест 2: Запись информационного сообщения
TEST(Logger_LogInfo) {
    TestLoggerHelpers::cleanupTestFiles();
    
    Logger logger(TestLoggerHelpers::TEST_LOG_FILE);
    string testMessage = "TEST_INFO_MESSAGE_12345";
    
    logger.logInfo(testMessage);
    
    // Проверяем, что сообщение записалось в файл
    bool found = TestLoggerHelpers::fileContainsString(TestLoggerHelpers::TEST_LOG_FILE, testMessage);
    CHECK_EQUAL(true, found);
    
    found = TestLoggerHelpers::fileContainsString(TestLoggerHelpers::TEST_LOG_FILE, "INFO");
    CHECK_EQUAL(true, found);
    
    TestLoggerHelpers::cleanupTestFiles();
}

// Тест 3: Запись сообщения об ошибке
TEST(Logger_LogError) {
    TestLoggerHelpers::cleanupTestFiles();
    
    Logger logger(TestLoggerHelpers::TEST_LOG_FILE);
    string testMessage = "TEST_ERROR_MESSAGE_67890";
    
    logger.logError(testMessage);
    
    // Проверяем, что сообщение записалось в файл
    bool found = TestLoggerHelpers::fileContainsString(TestLoggerHelpers::TEST_LOG_FILE, testMessage);
    CHECK_EQUAL(true, found);
    
    found = TestLoggerHelpers::fileContainsString(TestLoggerHelpers::TEST_LOG_FILE, "ERROR");
    CHECK_EQUAL(true, found);
    
    TestLoggerHelpers::cleanupTestFiles();
}
