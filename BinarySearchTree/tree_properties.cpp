/**
 * @file tree_properties.cpp
 * @brief Реализация функций вычисления характеристик деревьев
 *
 * @details
 * Этот файл содержит реализацию функций для вычисления различных характеристик
 * деревьев поиска: АВЛ-деревьев и ДБД (2-3 деревьев). Характеристики включают
 * размер, контрольную сумму, высоту, среднюю высоту и поддержку операций поиска.
 *
 * Для каждого типа дерева реализованы соответствующие методы, учитывающие
 * особенности их структур.
 */

#include "tree_properties.h"
#include <algorithm>
#include <iostream>
#include <queue>
#include <cmath>
#include <stack>

 // ================== Характеристики АВЛ-деревьев ==================

 /**
  * @brief Вычисление размера (количества узлов) АВЛ-дерева
  *
  * @param root Указатель на корень АВЛ-дерева
  * @return int Количество узлов в дереве (0 для пустого дерева)
  *
  * @details
  * Используется рекурсивный подсчет узлов: размер дерева = 1 (корень) +
  * размер левого поддерева + размер правого поддерева.
  *
  * @note Временная сложность: O(n), где n - количество узлов
  */
int TreeProperties::calculateSize(TreeNode* root) {
    if (root == nullptr) return 0;
    return 1 + calculateSize(root->left) + calculateSize(root->right);
}

/**
 * @brief Вычисление высоты АВЛ-дерева
 *
 * @param root Указатель на корень АВЛ-дерева
 * @return int Высота дерева (0 для пустого дерева)
 *
 * @details
 * Высота дерева определяется как максимальная длина пути от корня до листа.
 * Вычисляется рекурсивно: высота = 1 + max(высота(левое), высота(правое)).
 *
 * @note Для сбалансированного АВЛ-дерева высота ≈ O(log n)
 */
int TreeProperties::calculateHeight(TreeNode* root) {
    if (root == nullptr) return 0;
    int leftHeight = calculateHeight(root->left);
    int rightHeight = calculateHeight(root->right);
    return 1 + std::max(leftHeight, rightHeight);
}

/**
 * @brief Вычисление контрольной суммы АВЛ-дерева
 *
 * @param root Указатель на корень АВЛ-дерева
 * @return int Сумма всех ключей в дереве
 *
 * @details
 * Контрольная сумма используется для проверки корректности построения
 * различных типов деревьев из одного набора данных.
 * Вычисляется рекурсивно: сумма = ключ_корня + сумма(левое) + сумма(правое).
 */
int TreeProperties::calculateCheckSum(TreeNode* root) {
    if (root == nullptr) return 0;
    return root->key + calculateCheckSum(root->left) + calculateCheckSum(root->right);
}

/**
 * @brief Вычисление средней высоты АВЛ-дерева
 *
 * @param root Указатель на корень АВЛ-дерева
 * @return double Средняя высота дерева (средняя длина пути от корня до листа)
 *
 * @details
 * Средняя высота вычисляется как сумма высот всех листьев, деленная на
 * количество листьев. Это важная характеристика, показывающая эффективность
 * структуры данных для операций поиска.
 *
 * @note Меньшая средняя высота означает более эффективную структуру для поиска
 */
double TreeProperties::calculateAverageHeight(TreeNode* root) {
    if (root == nullptr) return 0.0;

    double totalHeight = 0.0;
    int leafCount = 0;

    calculateAverageHeightRecursive(root, 0, totalHeight, leafCount);

    if (leafCount == 0) return 0.0;
    return totalHeight / leafCount;
}

/**
 * @brief Вспомогательная рекурсивная функция для вычисления средней высоты
 *
 * @param node Текущий узел дерева
 * @param currentHeight Высота текущего узла от корня
 * @param totalHeight[out] Суммарная высота всех листьев
 * @param leafCount[out] Количество листьев в дереве
 *
 * @details
 * Функция обходит дерево в глубину, накапливая информацию о листьях.
 * Когда достигается лист (узел без детей), его высота добавляется к totalHeight
 * и увеличивается счетчик leafCount.
 */
void TreeProperties::calculateAverageHeightRecursive(TreeNode* node, int currentHeight,
    double& totalHeight, int& leafCount) {
    if (node == nullptr) return;

    if (node->left == nullptr && node->right == nullptr) {
        totalHeight += currentHeight;
        leafCount++;
        return;
    }

    calculateAverageHeightRecursive(node->left, currentHeight + 1, totalHeight, leafCount);
    calculateAverageHeightRecursive(node->right, currentHeight + 1, totalHeight, leafCount);
}

/**
 * @brief In-order обход АВЛ-дерева
 *
 * @param root Указатель на корень АВЛ-дерева
 * @return std::vector<int> Вектор ключей в порядке возрастания
 *
 * @details
 * In-order обход бинарного дерева поиска всегда возвращает ключи
 * в отсортированном порядке. Это свойство используется для проверки
 * корректности построения дерева.
 *
 * @note Для корректного BST результат всегда должен быть отсортирован
 */
std::vector<int> TreeProperties::inOrderTraversal(TreeNode* root) {
    std::vector<int> result;
    inOrderRecursive(root, result);
    return result;
}

/**
 * @brief Вспомогательная рекурсивная функция для in-order обхода
 *
 * @param node Текущий узел дерева
 * @param result[out] Вектор для накопления ключей в порядке обхода
 */
void TreeProperties::inOrderRecursive(TreeNode* node, std::vector<int>& result) {
    if (node == nullptr) return;

    inOrderRecursive(node->left, result);
    result.push_back(node->key);
    inOrderRecursive(node->right, result);
}

/**
 * @brief Поиск узла с заданным ключом в АВЛ-дереве
 *
 * @param root Указатель на корень АВЛ-дерева
 * @param key Ключ для поиска
 * @return TreeNode* Указатель на найденный узел или nullptr если ключ не найден
 *
 * @details
 * Используется итеративный алгоритм поиска в BST. На каждом шаге:
 * 1. Если ключ равен ключу текущего узла - узел найден
 * 2. Если ключ меньше - переходим в левое поддерево
 * 3. Если ключ больше - переходим в правое поддерево
 *
 * @note Временная сложность: O(h), где h - высота дерева
 * @note Для АВЛ-дерева h = O(log n)
 */
TreeNode* TreeProperties::searchNode(TreeNode* root, int key) {
    TreeNode* current = root;

    while (current != nullptr) {
        if (key == current->key) {
            return current;
        }
        else if (key < current->key) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    return nullptr;
}

// ================== Характеристики ДБД (2-3 дерева) ==================

/**
 * @brief Вычисление размера (количества ключей) ДБД
 *
 * @param root Указатель на корень ДБД
 * @return int Количество ключей в дереве
 *
 * @details
 * Размер ДБД вычисляется рекурсивно: сумма ключей в текущем узле +
 * сумма размеров всех детей. Для ДБД узел может содержать 1 или 2 ключа.
 *
 * @note В отличие от бинарных деревьев, в ДБД узел может содержать несколько ключей
 */
int TreeProperties::calculateSizeDB(DBNode* root) {
    if (!root) return 0;
    int size = root->keyCount;  // Ключи в текущем узле
    for (int i = 0; i <= root->keyCount; ++i) {
        size += calculateSizeDB(root->children[i]);  // Рекурсивно для детей
    }
    return size;
}

/**
 * @brief Вычисление контрольной суммы ДБД
 *
 * @param root Указатель на корень ДБД
 * @return int Сумма всех ключей в дереве
 *
 * @details
 * Контрольная сумма ДБД должна совпадать с контрольной суммой АВЛ-дерева,
 * построенного из того же набора данных. Это проверка корректности реализации.
 *
 * @note Совпадение контрольных сумм подтверждает, что оба дерева содержат
 * одинаковые наборы ключей
 */
int TreeProperties::calculateCheckSumDB(DBNode* root) {
    if (!root) return 0;
    int sum = 0;
    for (int i = 0; i < root->keyCount; ++i) {
        sum += root->keys[i];  // Сумма ключей текущего узла
    }
    for (int i = 0; i <= root->keyCount; ++i) {
        sum += calculateCheckSumDB(root->children[i]);  // Рекурсивно для детей
    }
    return sum;
}

/**
 * @brief Вычисление высоты ДБД как бинарного дерева
 *
 * @param root Указатель на корень ДБД
 * @return int Высота дерева в терминах бинарного дерева
 *
 * @details
 * Для сравнения с АВЛ-деревом ДБД рассматривается как бинарное дерево.
 * Высота вычисляется как максимальная длина пути от корня до самого
 * глубокого узла в бинарном представлении.
 *
 * @note Эта высота используется для сравнения с высотой АВЛ-дерева
 */
int TreeProperties::calculateHeightDB(DBNode* root) {
    if (!root) return 0;
    if (root->isLeaf) return 1;  // Лист имеет высоту 1

    int maxHeight = 0;
    for (int i = 0; i <= root->keyCount; ++i) {
        maxHeight = std::max(maxHeight, calculateHeightDB(root->children[i]));
    }
    return maxHeight + 1;  // +1 для текущего уровня
}

/**
 * @brief Вычисление количества уровней ДБД
 *
 * @param root Указатель на корень ДБД
 * @return int Количество уровней в 2-3 дереве
 *
 * @details
 * Количество уровней ДБД - это глубина дерева в терминах 2-3 дерева,
 * где все листья находятся на одном уровне. Вычисляется спуском по
 * левому краю дерева до листа.
 *
 * @note Для корректного 2-3 дерева все листья находятся на одном уровне,
 * поэтому достаточно спуститься по любому пути до листа
 */
int TreeProperties::calculateLevelsDB(DBNode* root) {
    if (!root) return 0;
    if (root->isLeaf) return 1;

    // Все листья 2-3 дерева на одном уровне, поэтому можно спуститься
    // по левому краю для определения количества уровней
    return 1 + calculateLevelsDB(root->children[0]);
}

/**
 * @brief Вычисление средней высоты ДБД
 *
 * @param root Указатель на корень ДБД
 * @return double Средняя высота дерева
 *
 * @details
 * Средняя высота вычисляется как средняя длина пути от корня до ключа.
 * Используется итеративный обход с явным стеком для избежания рекурсивных
 * ограничений и оптимизации памяти.
 *
 * @note Итеративный подход выбран для эффективной обработки больших деревьев
 */
double TreeProperties::calculateAverageHeightDB(DBNode* root) {
    if (!root) return 0.0;

    double totalDepth = 0.0;
    int totalKeys = 0;

    /**
     * @struct StackItem
     * @brief Элемент стека для итеративного обхода ДБД
     */
    struct StackItem {
        DBNode* node;  ///< Указатель на узел дерева
        int depth;     ///< Глубина узла от корня
    };

    std::vector<StackItem> stack;
    stack.push_back({ root, 1 });

    while (!stack.empty()) {
        StackItem current = stack.back();
        stack.pop_back();

        DBNode* node = current.node;
        int depth = current.depth;

        // Добавляем глубину для каждого ключа в узле
        for (int i = 0; i < node->keyCount; ++i) {
            totalDepth += depth;
            totalKeys++;
        }

        // Добавляем детей в стек для дальнейшего обхода
        if (!node->isLeaf) {
            // Добавляем детей в обратном порядке для обхода в глубину
            for (int i = node->keyCount; i >= 0; --i) {
                if (node->children[i]) {
                    stack.push_back({ node->children[i], depth + 1 });
                }
            }
        }
    }

    return totalKeys > 0 ? totalDepth / totalKeys : 0.0;
}

/**
 * @brief Поиск узла с заданным ключом в ДБД
 *
 * @param node Текущий узел для поиска (начинается с корня)
 * @param key Ключ для поиска
 * @return DBNode* Указатель на узел, содержащий ключ, или nullptr
 *
 * @details
 * Алгоритм поиска в 2-3 дереве:
 * 1. Проверяем ключи в текущем узле
 * 2. Если ключ найден - возвращаем текущий узел
 * 3. Если узел лист и ключ не найден - возвращаем nullptr
 * 4. Определяем, в какого ребенка идти, и рекурсивно продолжаем поиск
 *
 * @note Временная сложность: O(log n), где n - количество ключей
 * @note Все листья находятся на одном уровне, что гарантирует логарифмическую сложность
 */
DBNode* TreeProperties::searchNodeDB(DBNode* node, int key) {
    if (!node) return nullptr;

    // Проверяем ключи в текущем узле
    for (int i = 0; i < node->keyCount; ++i) {
        if (key == node->keys[i]) {
            return node;  // Ключ найден в текущем узле
        }
    }

    // Если узел лист - ключ не найден
    if (node->isLeaf) {
        return nullptr;
    }

    // Находим индекс ребенка для продолжения поиска
    int childIndex = 0;
    while (childIndex < node->keyCount && key > node->keys[childIndex]) {
        childIndex++;
    }

    // Рекурсивный поиск в соответствующем ребенке
    return searchNodeDB(node->children[childIndex], key);
}