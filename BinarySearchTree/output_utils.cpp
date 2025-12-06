#include "output_utils.h"
#include "tree_properties.h"
#include "theory_calculations.h"
#include <iostream>
#include <iomanip>





/**
 * @brief Вывод заголовка таблицы для сравнения АВЛ и ДБД
 *
 * @details
 * Форматирует и выводит заголовок таблицы для лабораторной работы 3.
 * Таблица содержит сравнение характеристик АВЛ-деревьев и B-деревьев.
 *
 * Структура заголовка:
 * 1. Общий заголовок с названиями групп (АВЛ и ДБД)
 * 2. Подзаголовки с названиями столбцов
 * 3. Разделительная линия
 */
void OutputUtils::printDBTableHeader() {
    std::cout
        << std::setw(6) << "" << " | "
        << std::setw(32) << "АВЛ              " << " | "
        << std::setw(30) << "ДБД"
        << std::endl;

    std::cout << std::right
        << std::setw(6) << "" << " | "
        << std::setw(12) << "Контр."
        << std::setw(8) << "Факт."
        << std::setw(12) << "Теор. ср." << " | "
        << std::setw(15) << "Контр."
        << std::setw(10) << ""
        << std::setw(9) << "Теор."
        << std::setw(12) << "Теор. ср"
        << std::endl;

    std::cout << std::right
        << std::setw(6) << "Размер" << " | "
        << std::setw(12) << "сумма."
        << std::setw(8) << "высота"
        << std::setw(12) << "высота" << " | "
        << std::setw(15) << "сумма."
        << std::setw(10) << "Уровни"
        << std::setw(9) << "высота"
        << std::setw(12) << "высота"
        << std::endl;

    std::cout << std::string(90, '-') << std::endl;
}

/**
 * @brief Вывод строки таблицы для сравнения АВЛ и ДБД
 *
 * @param size Размер дерева (количество элементов)
 * @param avlCheckSum Контрольная сумма АВЛ-дерева
 * @param avlHeight Фактическая высота АВЛ-дерева
 * @param avlAvg Теоретическая средняя высота АВЛ-дерева
 * @param dbCheckSum Контрольная сумма B-дерева
 * @param dbLevels Фактическое количество уровней B-дерева
 * @param dbHeightTheo Теоретическая высота B-дерева
 * @param dbAvgTheo Теоретическая средняя высота B-дерева
 *
 * @details
 * Форматирует и выводит одну строку таблицы с результатами для конкретного размера.
 * Используется для сравнения характеристик АВЛ-деревьев и B-деревьев (ДБД).
 * Все числовые значения выравниваются для удобства сравнения.
 */
void OutputUtils::printDBTableRow(int size,
    int avlCheckSum, int avlHeight, double avlAvg,
    int dbCheckSum, int dbLevels, double dbHeightTheo, double dbAvgTheo) {
    std::cout << std::right
        << std::setw(6) << size << " | "
        << std::setw(12) << avlCheckSum
        << std::setw(8) << avlHeight
        << std::setw(12) << std::fixed << std::setprecision(2) << avlAvg << " | "
        << std::setw(15) << dbCheckSum
        << std::setw(10) << dbLevels
        << std::setw(9) << dbHeightTheo
        << std::setw(12) << dbAvgTheo
        << std::endl;
}

