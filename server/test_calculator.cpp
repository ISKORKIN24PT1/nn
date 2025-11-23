#include "test_calculator.h"
#include "calculator.h"
#include <UnitTest++/UnitTest++.h>
#include <vector>
#include <limits>
#include <cmath>

using namespace std;

// Тест 1: Нормальный случай
TEST(Calculator_ComputeSumOfSquares_NormalCase) {
    Calculator calc;
    
    vector<uint64_t> input = {1, 2, 3, 4, 5};
    uint64_t result = calc.computeSumOfSquares(input);
    
    // 1² + 2² + 3² + 4² + 5² = 1 + 4 + 9 + 16 + 25 = 55
    CHECK_EQUAL(55, result);
}

// Тест 2: Пустой вектор
TEST(Calculator_ComputeSumOfSquares_EmptyVector) {
    Calculator calc;
    
    vector<uint64_t> input;
    uint64_t result = calc.computeSumOfSquares(input);
    
    CHECK_EQUAL(0, result);
}

// Тест 3: Один элемент
TEST(Calculator_ComputeSumOfSquares_SingleElement) {
    Calculator calc;
    
    vector<uint64_t> input = {10};
    uint64_t result = calc.computeSumOfSquares(input);
    
    CHECK_EQUAL(100, result);
}

// Тест 4: Нулевые значения
TEST(Calculator_ComputeSumOfSquares_ZeroValues) {
    Calculator calc;
    
    vector<uint64_t> input = {0, 0, 0, 0};
    uint64_t result = calc.computeSumOfSquares(input);
    
    CHECK_EQUAL(0, result);
}

// Тест 5: Обнаружение переполнения при умножении
TEST(Calculator_ComputeSumOfSquares_OverflowMultiplication) {
    Calculator calc;
    
    // Число, которое при возведении в квадрат вызовет переполнение
    // sqrt(2^64) ≈ 2^32 ≈ 4294967296
    // Любое число большее чем 2^32 вызовет переполнение при возведении в квадрат
    vector<uint64_t> input = {4294967296ULL}; // 2^32
    
    uint64_t result = calc.computeSumOfSquares(input);
    
    // Должен вернуть 1 при переполнении (согласно ТЗ)
    CHECK_EQUAL(1, result);
}

// Тест 6: Обнаружение переполнения при сложении
TEST(Calculator_ComputeSumOfSquares_OverflowAddition) {
    Calculator calc;
    
    // Используем числа, которые не вызывают переполнение при умножении,
    // но вызовут переполнение при сложении
    vector<uint64_t> input = {
        std::numeric_limits<uint64_t>::max() / 2,
        std::numeric_limits<uint64_t>::max() / 2
    };
    
    uint64_t result = calc.computeSumOfSquares(input);
    
    // Должен вернуть 1 при переполнении (согласно ТЗ)
    CHECK_EQUAL(1, result);
}

// Тест 7: Большие числа без переполнения
TEST(Calculator_ComputeSumOfSquares_LargeNumbers) {
    Calculator calc;
    
    vector<uint64_t> input = {1000000, 2000000, 3000000};
    uint64_t result = calc.computeSumOfSquares(input);
    
    // 1e12 + 4e12 + 9e12 = 14e12
    uint64_t expected = 14000000000000ULL;
    CHECK_EQUAL(expected, result);
}

// Тест 8: Граничный случай - максимальное значение без переполнения
TEST(Calculator_ComputeSumOfSquares_BoundaryCase) {
    Calculator calc;
    
    // Максимальное число, которое можно возвести в квадрат без переполнения
    // sqrt(2^64-1) ≈ 4294967295.999999
    uint64_t max_safe_value = 4294967295ULL; // 2^32 - 1
    
    vector<uint64_t> input = {max_safe_value, 1};
    uint64_t result = calc.computeSumOfSquares(input);
    
    // Проверяем, что переполнения нет
    uint64_t expected = max_safe_value * max_safe_value + 1;
    CHECK_EQUAL(expected, result);
}
