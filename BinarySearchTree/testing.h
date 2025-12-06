#ifndef TESTING_H
#define TESTING_H

#include "db_node.h"
#include <vector>

/**
 * @class Testing
 * @brief Класс для демонстрации работы алгоритмов построения деревьев
 */
class Testing {
public:
    /**
     * @brief Демонстрация построения Двоичного Б-дерева (ДБД)
     *
     * @details
     * Строит ДБД (2-3 дерево) из небольшого набора данных и демонстрирует
     * его свойства и характеристики согласно лекции.
     * Использует алгоритм с VR/HR переменными.
     */
    static void demonstrateDBTree();

    /**
     * @brief Демонстрация обхода ДБД
     * @param root Корень ДБД
     *
     * @details
     * Выполняет и выводит результаты различных обходов ДБД.
     */
    static void demonstrateDBTraversal(DBNode* root);

    /**
     * @brief Демонстрация поиска в ДБД
     * @param root Корень ДБД
     *
     * @details
     * Демонстрирует работу поиска ключей в ДБД.
     */
    static void demonstrateDBSearch(DBNode* root);
};

#endif // TESTING_H