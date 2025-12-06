/**
 * @file main.cpp
 * @brief Лабораторная работа 3: Двоичное Б-дерево поиска (ДБД)
 */

#include "data_generator.h"
#include "tree_builders.h"
#include "tree_properties.h"
#include "output_utils.h"
#include "theory_calculations.h"
#include "testing.h"

#include <iostream>
#include <vector>
#include <iomanip>
#include <locale>

 /**
  * @brief Выводит обходы деревьев (требование задания)
  */
void printTraversals(int size, TreeNode* avl, DBNode* db) {
    std::cout << "Размер: " << size << std::endl;

    // Обход АВЛ
    std::vector<int> avlTraversal = TreeProperties::inOrderTraversal(avl);
    std::cout << "АВЛ обход: ";
    for (size_t i = 0; i < std::min(avlTraversal.size(), size_t(10)); i++) {
        std::cout << avlTraversal[i] << " ";
    }
    if (avlTraversal.size() > 10) std::cout << "...";
    std::cout << std::endl;

    // Обход ДБД
    std::vector<int> dbTraversal;
    TreeBuilders::inOrderTraversalDB(db, dbTraversal);
    std::cout << "ДБД обход: ";
    for (size_t i = 0; i < std::min(dbTraversal.size(), size_t(10)); i++) {
        std::cout << dbTraversal[i] << " ";
    }
    if (dbTraversal.size() > 10) std::cout << "...";
    std::cout << std::endl << std::endl;
}

/**
 * @brief Основная функция сравнения АВЛ и ДБД
 */
void compareAVLandDBD() {
    std::vector<int> sizes = { 100, 200, 300, 400, 500 };

    // 1. Демонстрация работы ДБД
    std::cout << "==================================================" << std::endl;
    std::cout << "ДЕМОНСТРАЦИЯ ДБД" << std::endl;
    std::cout << "==================================================" << std::endl;
    Testing::demonstrateDBTree();

    // 2. Вывод обходов (требование задания)
    std::cout << "==================================================" << std::endl;
    std::cout << "ОБХОДЫ ДЕРЕВЬЕВ" << std::endl;
    std::cout << "==================================================" << std::endl;

    for (int size : sizes) {
        std::vector<int> data = DataGenerator::generateUniqueNumbers(size, 1, size * 10);

        TreeNode* avl = TreeBuilders::buildAVLTree(data);
        DBNode* db = TreeBuilders::buildDBTree(data);

        printTraversals(size, avl, db);

        TreeBuilders::deleteTree(avl);
        TreeBuilders::deleteDBTree(db);
    }

    // 3. Таблица сравнения характеристик
    std::cout << "==================================================" << std::endl;
    std::cout << "ТАБЛИЦА 3: СРАВНЕНИЕ АВЛ И ДБД" << std::endl;
    std::cout << "==================================================" << std::endl;

    OutputUtils::printDBTableHeader();

    for (int size : sizes) {
        std::vector<int> data = DataGenerator::generateUniqueNumbers(size, 1, size * 10);

        // АВЛ
        TreeNode* avl = TreeBuilders::buildAVLTree(data);
        int avlCheckSum = TreeProperties::calculateCheckSum(avl);
        int avlHeight = TreeProperties::calculateHeight(avl);
        double avlAvgHeight = TreeProperties::calculateAverageHeight(avl);

        // ДБД
        DBNode* db = TreeBuilders::buildDBTree(data);
        int dbCheckSum = TreeProperties::calculateCheckSumDB(db);
        int dbHeight = TreeProperties::calculateHeightDB(db);
        int dbLevels = TreeProperties::calculateLevelsDB(db);
        double dbAvgHeight = TreeProperties::calculateAverageHeightDB(db);

        // Теоретические оценки - ИСПРАВЛЕНО!
        double avlTheoAvg = TheoryCalculations::theoreticalAverageHeightBalanced(size);
        double dbTheoLevels = TheoryCalculations::theoreticalDBLevels(size);       // Теор. высота ДБД (уровни)
        double dbTheoAvg = TheoryCalculations::theoreticalDBAverageHeight(size);   // Теор. ср. высота двоичного

        // Вывод строки таблицы - ИСПРАВЛЕНО!
        OutputUtils::printDBTableRow(
            size,
            avlCheckSum, avlHeight, avlTheoAvg,    // АВЛ: контр. сумма, факт. высота, теор. ср. высота
            dbCheckSum, dbLevels,                  // ДБД: контр. сумма, факт. кол-во уровней
            dbTheoLevels,                          // ДБД: теор. оценки для высоты ДБД
            dbTheoAvg                              // ДБД: теор. оценки для ср. высоты двоичного дерева
        );

        TreeBuilders::deleteTree(avl);
        TreeBuilders::deleteDBTree(db);
    }

    std::cout << std::string(90, '=') << std::endl;
}

/**
 * @brief Вывод теоретических оценок для анализа
 */
void printTheoreticalAnalysis(const std::vector<int>& sizes) {
    std::cout << std::endl;
    std::cout << "==================================================" << std::endl;
    std::cout << "ТЕОРЕТИЧЕСКИЕ ОЦЕНКИ" << std::endl;
    std::cout << "==================================================" << std::endl;
    std::cout << std::endl;

    std::cout << std::setw(8) << "Размер" << " | ";
    std::cout << std::setw(12) << "AVL теор.ср" << " | ";
    std::cout << std::setw(12) << "ДБД уровни" << " | ";
    std::cout << std::setw(12) << "ДБД теор.ср" << std::endl;
    std::cout << std::string(70, '-') << std::endl;

    for (int size : sizes) {
        double avlTheo = TheoryCalculations::theoreticalAverageHeightBalanced(size);
        double dbLevels = TheoryCalculations::theoreticalDBLevels(size);
        double dbAvg = TheoryCalculations::theoreticalDBAverageHeight(size);

        std::cout << std::setw(8) << size << " | ";
        std::cout << std::setw(12) << std::fixed << std::setprecision(2) << avlTheo << " | ";
        std::cout << std::setw(12) << std::fixed << std::setprecision(2) << dbLevels << " | ";
        std::cout << std::setw(12) << std::fixed << std::setprecision(2) << dbAvg << std::endl;
    }
}

/**
 * @brief Главная функция
 */
int main() {
    std::locale::global(std::locale(""));
    std::cout.imbue(std::locale());

    std::cout << "==================================================" << std::endl;
    std::cout << "ЛАБОРАТОРНАЯ РАБОТА 3: ДВОИЧНОЕ Б-ДЕРЕВО (ДБД)" << std::endl;
    std::cout << "==================================================" << std::endl;
    std::cout << std::endl;

    compareAVLandDBD();

    // 4. Дополнительный анализ теоретических оценок
    std::vector<int> sizes = { 100, 200, 300, 400, 500 };
    printTheoreticalAnalysis(sizes);

    return 0;
}