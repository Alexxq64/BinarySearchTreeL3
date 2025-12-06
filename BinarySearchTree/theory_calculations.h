#ifndef THEORY_CALCULATIONS_H
#define THEORY_CALCULATIONS_H

#include <cmath>

/**
 * @class TheoryCalculations
 * @brief Класс для теоретических расчетов характеристик деревьев
 */
class TheoryCalculations {
public:
    // ================== Функции для АВЛ и общие ==================

    /**
     * @brief Теоретическая оценка высоты ИСДП
     * @param n Количество узлов в дереве
     * @return Теоретическая высота идеально сбалансированного дерева
     */
    static double theoreticalHeightBalanced(int n);

    /**
     * @brief Теоретическая оценка средней высоты ИСДП
     * @param n Количество узлов в дереве
     * @return Теоретическая средняя высота узлов
     */
    static double theoreticalAverageHeightBalanced(int n);

    /**
     * @brief Теоретическая оценка высоты СДП
     * @param n Количество узлов в дереве
     * @return Теоретическая высота случайного дерева поиска
     */
    static double theoreticalHeightRandomBST(int n);

    /**
     * @brief Теоретическая оценка средней высоты СДП
     * @param n Количество узлов в дереве
     * @return Теоретическая средняя высота узлов в случайном BST
     */
    static double theoreticalAverageHeightRandomBST(int n);

    /**
     * @brief Вычисление логарифма по основанию 2
     * @param x Аргумент логарифма
     * @return log₂(x), или 0 если x ≤ 0
     */
    static double log2(double x);

    /**
     * @brief Вычисление натурального логарифма
     * @param x Аргумент логарифма
     * @return ln(x), или 0 если x ≤ 0
     */
    static double ln(double x);

    // ================== Функции для ДБД (2-3 дерева) ==================

    /**
     * @brief Теоретическая высота ДБД как бинарного дерева
     * @param n Количество ключей в дереве
     * @return Теоретическая оценка высоты ДБД в бинарном представлении
     *
     * @details
     * По лекции (Глава 5): высота ДБД как двоичного дерева
     * оценивается как h_двоичное ≤ 2·log₂n
     */
    static double theoreticalDBHeightBinary(int n);

    /**
     * @brief Теоретическое количество уровней ДБД
     * @param n Количество ключей в дереве
     * @return Теоретическая оценка количества уровней ДБД
     *
     * @details
     * По лекции (Глава 5): количество уровней ДБД (все листья на одном уровне)
     * оценивается как h_ДБД ≤ log₂n
     */
    static double theoreticalDBLevels(int n);

    /**
     * @brief Теоретическая средняя высота ДБД как двоичного дерева
     * @param n Количество ключей в дереве
     * @return Теоретическая оценка средней высоты узлов ДБД
     *
     * @details
     * Средняя высота ДБД в бинарном представлении.
     * Можно использовать оценку для случайного BST: ~2·ln(n)
     */
    static double theoreticalDBAverageHeight(int n);

    /**
     * @brief Теоретическая оценка высоты ДБД (устаревшая версия)
     * @param n Количество ключей в дереве
     * @param t Минимальная степень B-дерева
     * @return Теоретическая высота B-дерева
     *
     * @deprecated
     * Эта функция для общего Б-дерева, а не для ДБД.
     * Оставлена для совместимости, но не должна использоваться.
     */
    static int theoreticalDBHeight(int n, int t);
};

#endif // THEORY_CALCULATIONS_H