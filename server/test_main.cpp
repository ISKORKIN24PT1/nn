#include <UnitTest++/UnitTest++.h>
#include <iostream>

using namespace std;

int main() {
    cout << "=== Запуск модульных тестов сервера ===" << endl;
    
    // Запускаем все тесты
    int result = UnitTest::RunAllTests();
    
    cout << "=== Модульное тестирование завершено ===" << endl;
    
    return result;
}
