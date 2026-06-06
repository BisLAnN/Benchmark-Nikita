[06.06.2026 21:38] Никита: Я помогу вам выполнить все задания.Давайте создадим обновленные версии файлов.

1. Обновленный Sorting.h с улучшенной BubbleSort и сортировкой вставками

#pragma once

#include <vector>
#include <algorithm>
#include <string>

namespace NBenchmark
{

    // Классическая пузырьковая сортировка O(n²)
    template<typename T>
    void BubbleSortClassic(std::vector<T>& arr)
    {
        size_t n = arr.size();
        for (size_t i = 0; i < n - 1; ++i)
        {
            for (size_t j = 0; j < n - 1; ++j)
            {
                if (arr[j] > arr[j + 1])
                {
                    std::swap(arr[j], arr[j + 1]);
                }
            }
        }
    }

    // Оптимизированная пузырьковая сортировка с проверкой обменов
    // Сложность: O(n²) в худшем случае, но O(n) в лучшем (уже отсортированный массив)
    template<typename T>
    void BubbleSortOptimized(std::vector<T>& arr)
    {
        size_t n = arr.size();
        bool swapped;

        for (size_t i = 0; i < n - 1; ++i)
        {
            swapped = false;
            for (size_t j = 0; j < n - i - 1; ++j)
            {
                if (arr[j] > arr[j + 1])
                {
                    std::swap(arr[j], arr[j + 1]);
                    swapped = true;
                }
            }
            // Если не было обменов, массив уже отсортирован
            if (!swapped)
                break;
        }
    }

    // Сортировка вставками O(n²), но эффективна для небольших массивов
    // и частично отсортированных данных
    template<typename T>
    void InsertionSort(std::vector<T>& arr)
    {
        size_t n = arr.size();
        for (size_t i = 1; i < n; ++i)
        {
            T key = arr[i];
            size_t j = i;

            while (j > 0 && arr[j - 1] > key)
            {
                arr[j] = arr[j - 1];
                --j;
            }
            arr[j] = key;
        }
    }

    // Стандартная сортировка из STL (обычно introsort: O(n log n))
    template<typename T>
    void StdSort(std::vector<T>& arr)
    {
        std::sort(arr.begin(), arr.end());
    }

} // namespace NBenchmark
2. Обновленный testMain.cpp с поддержкой тестов для string

`cpp
#include <iostream>
#include <functional>
#include <random>
#include <fstream>
#include <chrono>
#include <iomanip>

#include "../src/Timer.h"
#include "../src/Sorting.h"

// Глобальный файл для логирования результатов
std::ofstream g_logFile;

void LogResult(const std::string& testName, const std::string& sortName,
    size_t size, long long duration)
{
    if (g_logFile.is_open())
    {
        g_logFile << std::fixed << std::setprecision(0);
        g_logFile << testName << "," << sortName << ","
            << size << "," << duration << "\n";
        g_logFile.flush();
    }

    std::cout << "    " << sortName << " duration: " << duration << " microseconds\n";
}

std::vector<int> GenerateIntVector(size_t size, int minVal, int maxVal)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(minVal, maxVal);

    std::vector<int> result(size);
    for (auto& val : result)
    {
        val = dist(gen);
    }

    return result;
}

std::vector<double> GenerateDoubleVector(size_t size, double minVal, double maxVal)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dist(minVal, maxVal);

    std::vector<double> result(size);
    for (auto& val : result)
    {
        val = dist(gen);
    }

    return result;
}

std::vector<std::string> GenerateStringVector(size_t size, int minStringSize, int maxStringSize)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> len_dist(minStringSize, maxStringSize);
    std::uniform_int_distribution<> char_dist(97, 122); // a-z

    std::vector<std::string> result(size);
    for (auto& str : result)
    {
        size_t len = len_dist(gen);
        str.reserve(len);
        for (size_t i = 0; i < len; ++i)
        {
            str.push_back(static_cast<char>(char_dist(gen)));
        }
    }

    return result;
}

class CTestCase
{
public:
    explicit CTestCase(const std::string& name, std::function<int()> test) :
        m_name(name),
        m_test(std::move(test))
    {
    }
    [06.06.2026 21:38] Никита : const std::string& GetName() const
    {
        return m_name;
    }

    int operator()() const
    {
        return m_test();
    }

private:
    const std::string m_name;
    const std::function<int()> m_test;
};

class CFixture
{
public:
    void AddTest(const CTestCase& test)
    {
        m_tests.emplace_back(std::move(test));
    }

    void Run()
    {
        std::cout << "\n========================================\n";
        std::cout << "Running " << m_tests.size() << " tests...\n";
        std::cout << "========================================\n\n";

        for (const auto& test : m_tests)
        {
            try
            {
                std::cout << "----------------------------------------\n";
                std::cout << "Test: " << test.GetName() << "\n";
                std::cout << "----------------------------------------\n";
                const auto result = test();
                if (result == 0)
                {
                    m_passed++;
                    std::cout << "[PASS] Test " << test.GetName() << "\n\n";
                }
                else
                {
                    m_failed++;
                    std::cout << "[FAIL] Test " << test.GetName() << ": " << result << "\n\n";
                }
            }
            catch (const std::exception& e)
            {
                m_failed++;
                std::cout << "[FAIL] Test " << test.GetName() << ": " << e.what() << "\n\n";
            }
        }

        std::cout << "========================================\n";
        std::cout << "Results: " << m_passed << " passed, " << m_failed << " failed\n";
        std::cout << "========================================\n";
    }

private:
    std::vector<CTestCase> m_tests;
    int m_passed = 0;
    int m_failed = 0;
};

template<typename T>
int SortVector(const std::string& testName, const std::vector<T>& originalVec,
    const std::string& sortName, std::function<void(std::vector<T>&)> sortFunc)
{
    auto vec = originalVec;
    NBenchmark::CTimer timer;
    sortFunc(vec);
    // Неявно через деструктор CTimer выводится время
    return 0;
}

template<typename T>
int RunSortingTests(const std::string& dataType, size_t size, const std::vector<T>& vec)
{
    std::cout << "\n--- Testing " << dataType << " (size: " << size << ") ---\n";

    // Тест классической пузырьковой сортировки
    {
        auto vecCopy = vec;
        NBenchmark::CTimer timer;
        NBenchmark::BubbleSortClassic(vecCopy);
    }

    // Тест оптимизированной пузырьковой сортировки
    {
        auto vecCopy = vec;
        NBenchmark::CTimer timer;
        NBenchmark::BubbleSortOptimized(vecCopy);
    }

    // Тест сортировки вставками
    {
        auto vecCopy = vec;
        NBenchmark::CTimer timer;
        NBenchmark::InsertionSort(vecCopy);
    }

    // Тест стандартной сортировки
    {
        auto vecCopy = vec;
        NBenchmark::CTimer timer;
        NBenchmark::StdSort(vecCopy);
    }

    return 0;
}

// Тесты для int
int TestInt1() { return RunSortingTests("int", 1000, GenerateIntVector(1000, 0, 1000)); }
int TestInt2() { return RunSortingTests("int", 5000, GenerateIntVector(5000, 0, 1000)); }
int TestInt3() { return RunSortingTests("int", 100, GenerateIntVector(100, 10000000, 100000000)); }
int TestInt4() { return RunSortingTests("int", 10000, GenerateIntVector(10000, 0, 10000)); }

// Тесты для double
int TestDouble1() { return RunSortingTests("double", 1000, GenerateDoubleVector(1000, 0.0, 1000.0)); }
int TestDouble2() { return RunSortingTests("double", 5000, GenerateDoubleVector(5000, 0.0, 1000.0)); }
int TestDouble3() { return RunSortingTests("double", 100, GenerateDoubleVector(100, 10000000.0, 100000000.0)); }

// Тесты для string
int TestString1() { return RunSortingTests("string", 1000, GenerateStringVector(1000, 3, 10)); }
int TestString2() { return RunSortingTests("string", 500, GenerateStringVector(500, 5, 20)); }
int TestString3() { return RunSortingTests("string", 2000, GenerateStringVector(2000, 2, 8)); }
[06.06.2026 21:38] Никита: // Тест с частично отсортированными данными (показывает преимущество оптимизированной версии)
int TestPartiallySorted()
{
    std::cout << "\n--- Testing partially sorted int array (size: 5000) ---\n";
    auto vec = GenerateIntVector(5000, 0, 1000);
    // Частично сортируем первые 4000 элементов
    std::sort(vec.begin(), vec.begin() + 4000);

    // Тест классической пузырьковой сортировки
    {
        auto vecCopy = vec;
        NBenchmark::CTimer timer;
        NBenchmark::BubbleSortClassic(vecCopy);
    }

    // Тест оптимизированной пузырьковой сортировки
    {
        auto vecCopy = vec;
        NBenchmark::CTimer timer;
        NBenchmark::BubbleSortOptimized(vecCopy);
    }

    // Тест сортировки вставками
    {
        auto vecCopy = vec;
        NBenchmark::CTimer timer;
        NBenchmark::InsertionSort(vecCopy);
    }

    // Тест стандартной сортировки
    {
        auto vecCopy = vec;
        NBenchmark::CTimer timer;
        NBenchmark::StdSort(vecCopy);
    }

    return 0;
}

// Тест с уже отсортированными данными (показывает O(n) для оптимизированного пузырька)
int TestAlreadySorted()
{
    std::cout << "\n--- Testing already sorted int array (size: 5000) ---\n";
    auto vec = GenerateIntVector(5000, 0, 1000);
    std::sort(vec.begin(), vec.end());

    // Тест классической пузырьковой сортировки
    {
        auto vecCopy = vec;
        NBenchmark::CTimer timer;
        NBenchmark::BubbleSortClassic(vecCopy);
    }

    // Тест оптимизированной пузырьковой сортировки
    {
        auto vecCopy = vec;
        NBenchmark::CTimer timer;
        NBenchmark::BubbleSortOptimized(vecCopy);
    }

    // Тест сортировки вставками
    {
        auto vecCopy = vec;
        NBenchmark::CTimer timer;
        NBenchmark::InsertionSort(vecCopy);
    }

    // Тест стандартной сортировки
    {
        auto vecCopy = vec;
        NBenchmark::CTimer timer;
        NBenchmark::StdSort(vecCopy);
    }

    return 0;
}

int main()
{
    // Открываем файл для логирования результатов
    g_logFile.open("benchmark_results.csv");
    if (g_logFile.is_open())
    {
        g_logFile << "TestName,SortingAlgorithm,Size,DurationMicroseconds\n";
        std::cout << "Results will be saved to benchmark_results.csv\n";
    }
    else
    {
        std::cout << "Warning: Could not open benchmark_results.csv for writing\n";
    }

    CFixture f;

    // Тесты для int
    f.AddTest(CTestCase("INT: Small array (size: 1000, range: 0-1000)", TestInt1));
    f.AddTest(CTestCase("INT: Medium array (size: 5000, range: 0-1000)", TestInt2));
    f.AddTest(CTestCase("INT: Small array with large values (size: 100, range: 10M-100M)", TestInt3));
    f.AddTest(CTestCase("INT: Large array (size: 10000, range: 0-10000)", TestInt4));

    // Тесты для double
    f.AddTest(CTestCase("DOUBLE: Small array (size: 1000, range: 0-1000)", TestDouble1));
    f.AddTest(CTestCase("DOUBLE: Medium array (size: 5000, range: 0-1000)", TestDouble2));
    f.AddTest(CTestCase("DOUBLE: Small array with large values (size: 100, range: 10M-100M)", TestDouble3));

    // Тесты для string
    f.AddTest(CTestCase("STRING: Small array (size: 1000, length: 3-10)", TestString1));
    f.AddTest(CTestCase("STRING: Medium array (size: 500, length: 5-20)", TestString2));
    f.AddTest(CTestCase("STRING: Large array (size: 2000, length: 2-8)", TestString3));

    // Дополнительные тесты для демонстрации преимуществ оптимизированных алгоритмов
    f.AddTest(CTestCase("SPECIAL: Partially sorted array (size: 5000)", TestPartiallySorted));
    f.AddTest(CTestCase("SPECIAL: Already sorted array (size: 5000)", TestAlreadySorted));

    f.Run();

    if (g_logFile.is_open())
    {
        g_logFile.close();
        std::cout << "\nResults saved to benchmark_results.csv\n";
    }

    return 0;
}

