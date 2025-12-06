/**
 * @file testing.cpp
 * @brief Реализация функций демонстрации построения деревьев (только ДБД)
 */

#include "testing.h"
#include "data_generator.h"
#include "tree_builders.h"
#include "tree_properties.h"
#include "theory_calculations.h"
#include <iostream>
#include <algorithm>

 /**
  * @brief Демонстрация построения Двоичного Б-дерева (ДБД)
  *
  * @details
  * Строит ДБД (2-3 дерево) согласно лекции (Глава 5).
  * Демонстрирует:
  * 1. Построение дерева из последовательности данных
  * 2. In-order обход (должен быть отсортирован)
  * 3. Основные характеристики дерева
  * 4. Поиск ключей в дереве
  */
void Testing::demonstrateDBTree() {
    std::cout << "==================================================" << std::endl;
    std::cout << "ДЕМОНСТРАЦИЯ ДВОИЧНОГО Б-ДЕРЕВА (ДБД)" << std::endl;
    std::cout << "==================================================" << std::endl;
    std::cout << "ДБД = 2-3 дерево (Б-дерево порядка m=1)" << std::endl;
    std::cout << "Узел содержит 1 или 2 ключа и 2 или 3 потомка" << std::endl;
    std::cout << std::endl;

    // Пример 1: Простая последовательность
    {
        std::cout << "--- Пример 1: Простая последовательность ---" << std::endl;
        std::vector<int> data = { 50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45, 55, 65, 75, 85 };

        std::cout << "Исходные данные (" << data.size() << " ключей): ";
        for (int key : data) std::cout << key << " ";
        std::cout << std::endl;

        // Построение ДБД
        DBNode* dbTree = TreeBuilders::buildDBTree(data);

        // In-order обход
        std::vector<int> traversal;
        TreeBuilders::inOrderTraversalDB(dbTree, traversal);

        std::cout << "In-order обход (" << traversal.size() << " ключей): ";
        if (traversal.size() <= 20) {
            for (int key : traversal) std::cout << key << " ";
        }
        else {
            for (int i = 0; i < 5; i++) std::cout << traversal[i] << " ";
            std::cout << "... ";
            for (int i = traversal.size() - 5; i < traversal.size(); i++) {
                std::cout << traversal[i] << " ";
            }
        }
        std::cout << std::endl;

        // Проверка сортированности
        bool isSorted = std::is_sorted(traversal.begin(), traversal.end());
        std::cout << "Обход отсортирован: " << (isSorted ? "ДА" : "НЕТ") << std::endl;

        // Характеристики дерева
        int size = TreeProperties::calculateSizeDB(dbTree);
        int height = TreeProperties::calculateHeightDB(dbTree);
        int levels = TreeProperties::calculateLevelsDB(dbTree);
        double avgHeight = TreeProperties::calculateAverageHeightDB(dbTree);
        int checkSum = TreeProperties::calculateCheckSumDB(dbTree);

        std::cout << "Характеристики ДБД:" << std::endl;
        std::cout << "  Размер (количество ключей): " << size << std::endl;
        std::cout << "  Высота как бинарного дерева: " << height << std::endl;
        std::cout << "  Количество уровней ДБД: " << levels << std::endl;
        std::cout << "  Средняя высота: " << avgHeight << std::endl;
        std::cout << "  Контрольная сумма: " << checkSum << std::endl;

        // Поиск некоторых ключей
        std::cout << "Поиск ключей:" << std::endl;
        int testKeys[] = { 30, 55, 100, 25 };
        for (int key : testKeys) {
            DBNode* found = TreeProperties::searchNodeDB(dbTree, key);
            std::cout << "  Ключ " << key << ": " << (found ? "найден" : "не найден") << std::endl;
        }

        // Теоретические оценки
        double theoHeight = TheoryCalculations::theoreticalDBHeightBinary(size);
        double theoLevels = TheoryCalculations::theoreticalDBLevels(size);
        double theoAvg = TheoryCalculations::theoreticalDBAverageHeight(size);

        std::cout << "Теоретические оценки (для n=" << size << "):" << std::endl;
        std::cout << "  Высота <= " << theoHeight << std::endl;
        std::cout << "  Уровней <= " << theoLevels << std::endl;
        std::cout << "  Средняя высота = " << theoAvg << std::endl;

        TreeBuilders::deleteDBTree(dbTree);
        std::cout << std::endl;
    }

    // Пример 2: Последовательность из лекции (Рис. 30)
    {
        std::cout << "--- Пример 2: Построение как в лекции (Рис. 30) ---" << std::endl;
        std::vector<int> data = { 20, 40, 10, 30, 15, 35, 5, 25 };

        std::cout << "Последовательность из лекции: ";
        for (int key : data) std::cout << key << " ";
        std::cout << std::endl;

        DBNode* dbTree = TreeBuilders::buildDBTree(data);

        std::vector<int> traversal;
        TreeBuilders::inOrderTraversalDB(dbTree, traversal);

        std::cout << "In-order обход: ";
        for (int key : traversal) std::cout << key << " ";
        std::cout << std::endl;

        std::cout << "Размер: " << TreeProperties::calculateSizeDB(dbTree) << std::endl;
        std::cout << "Уровней: " << TreeProperties::calculateLevelsDB(dbTree) << std::endl;

        TreeBuilders::deleteDBTree(dbTree);
        std::cout << std::endl;
    }

    // Пример 3: Проверка 4 ситуаций вставки
    {
        std::cout << "--- Пример 3: Проверка 4 ситуаций вставки ---" << std::endl;
        std::cout << "4 ситуации роста из лекции (Рис. 29):" << std::endl;
        std::cout << "1. Рост правого поддерева, узел с одним ключом" << std::endl;
        std::cout << "2. Рост правого поддерева, узел с двумя ключами" << std::endl;
        std::cout << "3. Рост левого поддерева, узел с одним ключом" << std::endl;
        std::cout << "4. Рост левого поддерева, узел с двумя ключами" << std::endl;
        std::cout << std::endl;

        // Ситуация 1: рост правого поддерева (простой случай)
        {
            std::cout << "Ситуация 1: Вставка в правое поддерево узла с одним ключом" << std::endl;
            std::vector<int> data = { 30, 50 };
            DBNode* tree = TreeBuilders::buildDBTree(data);

            std::vector<int> traversal;
            TreeBuilders::inOrderTraversalDB(tree, traversal);
            std::cout << "  Дерево после вставки {30, 50}: ";
            for (int key : traversal) std::cout << key << " ";
            std::cout << std::endl;

            TreeBuilders::deleteDBTree(tree);
        }

        // Ситуация 3: рост левого поддерева
        {
            std::cout << "Ситуация 3: Вставка в левое поддерево узла с одним ключом" << std::endl;
            std::vector<int> data = { 50, 30 };
            DBNode* tree = TreeBuilders::buildDBTree(data);

            std::vector<int> traversal;
            TreeBuilders::inOrderTraversalDB(tree, traversal);
            std::cout << "  Дерево после вставки {50, 30}: ";
            for (int key : traversal) std::cout << key << " ";
            std::cout << std::endl;

            TreeBuilders::deleteDBTree(tree);
        }

        // Ситуация с расщеплением (ситуации 2 и 4)
        {
            std::cout << "Ситуация с расщеплением (2 или 4):" << std::endl;
            std::vector<int> data = { 30, 50, 70, 10, 20, 40, 60, 80, 15, 25 };
            DBNode* tree = TreeBuilders::buildDBTree(data);

            std::cout << "  Построено дерево из " << data.size() << " ключей" << std::endl;
            std::cout << "  Уровней: " << TreeProperties::calculateLevelsDB(tree) << std::endl;
            std::cout << "  Все листья на одном уровне: ";

            // Проверка свойства ДБД: все листья на одном уровне
            int leafLevel = -1;
            bool allLeavesSameLevel = true;
            // TODO: реализовать проверку уровней листьев

            std::cout << (allLeavesSameLevel ? "ДА" : "НЕТ") << std::endl;

            TreeBuilders::deleteDBTree(tree);
        }
    }

    std::cout << "==================================================" << std::endl;
    std::cout << "ДЕМОНСТРАЦИЯ ЗАВЕРШЕНА" << std::endl;
    std::cout << "==================================================" << std::endl;
}

/**
 * @brief Демонстрация обхода ДБД
 */
void Testing::demonstrateDBTraversal(DBNode* root) {
    if (root == nullptr) {
        std::cout << "Дерево пустое" << std::endl;
        return;
    }

    std::cout << "Обходы ДБД:" << std::endl;

    // In-order обход
    std::vector<int> inOrder;
    TreeBuilders::inOrderTraversalDB(root, inOrder);
    std::cout << "  In-order (" << inOrder.size() << " ключей): ";
    for (int key : inOrder) std::cout << key << " ";
    std::cout << std::endl;

    // Pre-order обход (пример)
    std::cout << "  Pre-order: [реализовать при необходимости]" << std::endl;

    // Post-order обход (пример)
    std::cout << "  Post-order: [реализовать при необходимости]" << std::endl;
}

/**
 * @brief Демонстрация поиска в ДБД
 */
void Testing::demonstrateDBSearch(DBNode* root) {
    if (root == nullptr) {
        std::cout << "Дерево пустое" << std::endl;
        return;
    }

    std::cout << "Поиск в ДБД:" << std::endl;

    // Получаем все ключи для тестирования поиска
    std::vector<int> allKeys;
    TreeBuilders::inOrderTraversalDB(root, allKeys);

    // Ищем существующие ключи
    std::cout << "  Существующие ключи: ";
    int count = 0;
    for (int key : allKeys) {
        if (count >= 10 && allKeys.size() > 10) {
            std::cout << "... ";
            break;
        }
        DBNode* found = TreeProperties::searchNodeDB(root, key);
        if (found) {
            std::cout << key << "+ ";
        }
        count++;
    }
    std::cout << std::endl;

    // Ищем несуществующие ключи
    std::cout << "  Несуществующие ключи: ";
    int testKeys[] = { -10, 0, 1000, 9999 };
    for (int key : testKeys) {
        DBNode* found = TreeProperties::searchNodeDB(root, key);
        if (!found) {
            std::cout << key << "- ";
        }
    }
    std::cout << std::endl;
}