/**
 * @file theory_calculations.cpp
 * @brief Реализация теоретических расчетов для деревьев поиска
 */

#include "theory_calculations.h"
#include <cmath>
#include <algorithm>

 // ================== Функции для ДБД (2-3 дерева) ==================

 /**
  * @brief Теоретическая высота ДБД как бинарного дерева
  *
  * @details
  * По лекции (Глава 5): "Если рассматривать двоичное Б-дерево как обычное
  * двоичное дерево, то его высота может увеличиться вдвое, т.е. h ≤ 2·log₂n"
  */
double TheoryCalculations::theoreticalDBHeightBinary(int n) {
    if (n <= 0) return 0.0;

    // h ≤ 2·log₂n
    return 2.0 * log2(n);
}

/**
 * @brief Теоретическое количество уровней ДБД
 *
 * @details
 * По лекции (Глава 5): высота ДБД как многоточного дерева
 * оценивается как h_ДБД ≤ log₂n
 * Это количество уровней (страниц) ДБД.
 */
double TheoryCalculations::theoreticalDBLevels(int n) {
    if (n <= 0) return 0.0;

    // h_ДБД ≤ log₂n
    return log2(n);
}

/**
 * @brief Теоретическая средняя высота ДБД как двоичного дерева
 *
 * @details
 * Для ДБД в бинарном представлении средняя высота узлов
 * можно оценить аналогично случайному BST: ~2·ln(n)
 * Это консервативная оценка.
 */
double TheoryCalculations::theoreticalDBAverageHeight(int n) {
    if (n <= 1) return 0.0;

    // ~2·ln(n) как для случайного BST
    return 2.0 * ln(n);
}

// ================== Существующие функции (оставить без изменений) ==================

/**
 * @brief Теоретическая оценка высоты ИСДП
 */
double TheoryCalculations::theoreticalHeightBalanced(int n) {
    if (n <= 0) return 0.0;
    return std::floor(log2(n));
}

/**
 * @brief Теоретическая оценка средней высоты ИСДП
 */
double TheoryCalculations::theoreticalAverageHeightBalanced(int n) {
    if (n <= 0) return 0.0;

    long long nodes_remaining = n;
    long long level = 1;
    long double sum = 0.0L;

    while (nodes_remaining > 0) {
        long long possible = 1LL << (level - 1);
        long long use = (possible < nodes_remaining) ? possible : nodes_remaining;

        sum += (long double)level * (long double)use;

        nodes_remaining -= use;
        level++;
    }

    return (double)(sum / (long double)n);
}

/**
 * @brief Теоретическая оценка высоты СДП
 */
double TheoryCalculations::theoreticalHeightRandomBST(int n) {
    if (n <= 1) return 0.0;
    return 2.99 * log2(n);
}

/**
 * @brief Теоретическая оценка средней высоты СДП
 */
double TheoryCalculations::theoreticalAverageHeightRandomBST(int n) {
    if (n <= 1) return 0.0;
    return 2.0 * ln(n);
}

/**
 * @brief Теоретическая оценка высоты B-дерева (устаревшая)
 *
 * @deprecated Не использовать для ДБД!
 */
int TheoryCalculations::theoreticalDBHeight(int n, int t) {
    if (n == 0) return 0;

    // Эта функция для общего Б-дерева, а не для ДБД
    int minKeysPerNode = std::max(2, (int)std::ceil(t / 2.0));

    return (int)std::ceil(std::log(static_cast<double>(n)) / std::log(static_cast<double>(minKeysPerNode)));
}

/**
 * @brief Вычисление логарифма по основанию 2
 */
double TheoryCalculations::log2(double x) {
    if (x <= 0.0) return 0.0;
    return std::log(x) / std::log(2.0);
}

/**
 * @brief Вычисление натурального логарифма
 */
double TheoryCalculations::ln(double x) {
    if (x <= 0.0) return 0.0;
    return std::log(x);
}