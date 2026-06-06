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
