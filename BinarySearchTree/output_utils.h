/**
 * @file output_utils.h
 * @brief Утилиты для вывода данных и форматирования результатов
 *
 * Этот файл содержит функции для красивого вывода деревьев,
 * таблиц результатов и других данных.
 */

#ifndef OUTPUT_UTILS_H
#define OUTPUT_UTILS_H

#include "tree_node.h"
#include <vector>
#include <string>

class OutputUtils {
public:


    /**
     * @brief Вывод заголовка таблицы для сравнения АВЛ и ДБД
     *
     * Выводит форматированный заголовок таблицы для лабораторной работы 3.
     * Таблица содержит сравнение характеристик АВЛ-деревьев и B-деревьев.
     */
    static void printDBTableHeader();

    /**
     * @brief Вывод строки таблицы для сравнения АВЛ и ДБД
     * @param size Размер дерева (количество элементов)
     * @param avlCheckSum Контрольная сумма АВЛ-дерева
     * @param avlHeight Фактическая высота АВЛ-дерева
     * @param avlAvg Теоретическая средняя высота АВЛ-дерева
     * @param dbCheckSum Контрольная сумма B-дерева
     * @param dbLevels Фактическое количество уровней B-дерева
     * @param dbHeightTheo Теоретическая высота B-дерева
     * @param dbAvgTheo Теоретическая средняя высота B-дерева
     */
    static void printDBTableRow(int size,
        int avlCheckSum, int avlHeight, double avlAvg,
        int dbCheckSum, int dbLevels, double dbHeightTheo, double dbAvgTheo);

};

#endif // OUTPUT_UTILS_H