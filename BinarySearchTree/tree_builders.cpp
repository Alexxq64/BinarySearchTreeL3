/**
 * @file tree_builders.cpp
 * @brief Реализация функций построения АВЛ и ДБД
 *
 * @details
 * Этот файл содержит реализацию алгоритмов построения двух типов сбалансированных деревьев поиска:
 * 1. АВЛ-дерево (Adelson-Velsky and Landis Tree) - сбалансированное по высоте двоичное дерево поиска
 * 2. ДБД (2-3 дерево) - частный случай Б-дерева порядка 1, где узел содержит 1 или 2 ключа
 *
 * Обе реализации обеспечивают логарифмическую сложность операций поиска и вставки.
 */

#include "tree_builders.h"
#include <algorithm>
#include <iostream>
#include <climits>
#include <stack>
#include <cassert>

 // ================== ДБД (2-3 дерево) ==================

 /**
  * @brief Построение ДБД из последовательности ключей
  *
  * @param data Вектор целых чисел (ключи для вставки)
  * @return DBNode* Указатель на корень построенного 2-3 дерева
  *
  * @details
  * Функция последовательно вставляет все ключи из входного вектора в ДБД,
  * используя алгоритм вставки с расщеплением переполненных узлов.
  *
  * @note Временная сложность: O(n log n), где n - количество ключей
  * @note Все ключи должны быть различными
  */
DBNode* TreeBuilders::buildDBTree(const std::vector<int>& data) {
    DBNode* root = nullptr;
    for (int key : data) {
        root = insertDBNode(root, key);
    }
    return root;
}

/**
 * @brief Вставка одного ключа в ДБД
 *
 * @param root Указатель на корень ДБД (может быть nullptr)
 * @param key Ключ для вставки
 * @return DBNode* Указатель на новый корень дерева после вставки
 *
 * @details
 * Алгоритм вставки:
 * 1. Если дерево пустое - создаем новый листовой узел
 * 2. Рекурсивно вставляем ключ с помощью insertRecursive
 * 3. Если произошло расщепление корня - создаем новый корень
 *
 * @warning Ключ key не должен уже присутствовать в дереве
 */
DBNode* TreeBuilders::insertDBNode(DBNode* root, int key) {
    if (!root) {
        DBNode* newNode = new DBNode(true);
        newNode->keys[0] = key;
        newNode->keyCount = 1;
        return newNode;
    }

    int promotedKey = 0;
    DBNode* newChild = nullptr;
    bool wasSplit = false;

    root = insertRecursive(root, key, promotedKey, newChild, wasSplit);

    if (wasSplit) {
        DBNode* newRoot = new DBNode(false);
        newRoot->keys[0] = promotedKey;
        newRoot->keyCount = 1;
        newRoot->children[0] = root;
        newRoot->children[1] = newChild;
        newRoot->isLeaf = false;
        return newRoot;
    }

    return root;
}

/**
 * @brief Рекурсивная вставка ключа в ДБД
 *
 * @param node Текущий узел для обработки
 * @param key Ключ для вставки
 * @param promotedKey[out] Ссылка для возврата ключа, поднимаемого при расщеплении
 * @param newChild[out] Ссылка для возврата нового правого ребенка при расщеплении
 * @param wasSplit[out] Ссылка для возврата флага расщепления
 * @return DBNode* Указатель на левую часть узла после возможного расщепления
 *
 * @details
 * Алгоритм рекурсивной вставки:
 *
 * СЛУЧАЙ 1: ЛИСТ
 *   - Если есть место (keyCount < 2): вставляем ключ с сохранением порядка
 *   - Если переполнение (keyCount == 2): расщепляем узел
 *      * Сортируем 3 ключа (2 старых + новый)
 *      * Средний ключ поднимается (promotedKey)
 *      * Левая часть остается в node, правая создается как newChild
 *
 * СЛУЧАЙ 2: ВНУТРЕННИЙ УЗЕЛ
 *   - Находим индекс ребенка для рекурсивной вставки
 *   - Рекурсивно вставляем в ребенка
 *   - Если ребенок расщепился:
 *     * Если есть место в текущем узле: вставляем promotedKey и newChild
 *     * Если переполнение: расщепляем текущий узел
 *
 * @note Функция использует assert для проверки корректности указателей
 * @note Все операции расщепления сохраняют свойства 2-3 дерева
 */
DBNode* TreeBuilders::insertRecursive(DBNode* node, int key, int& promotedKey,
    DBNode*& newChild, bool& wasSplit) {
    assert(node != nullptr);

    // ---------- Лист ----------
    if (node->isLeaf) {
        if (node->keyCount < 2) {
            // Вставка в лист с местом
            int pos = node->keyCount;
            while (pos > 0 && node->keys[pos - 1] > key) {
                node->keys[pos] = node->keys[pos - 1];
                pos--;
            }
            node->keys[pos] = key;
            node->keyCount++;
            wasSplit = false;
            return node;
        }
        else {
            // Переполнение листа: 3 ключа - требуется расщепление
            int all[3] = { node->keys[0], node->keys[1], key };
            std::sort(all, all + 3);

            // Левая часть (node) - наименьший ключ
            node->keys[0] = all[0];
            node->keyCount = 1;
            node->keys[1] = 0;

            // Правая часть (newChild) - наибольший ключ
            newChild = new DBNode(true);
            newChild->keys[0] = all[2];
            newChild->keyCount = 1;

            promotedKey = all[1];  // Средний ключ поднимается
            wasSplit = true;
            return node;
        }
    }

    // ---------- Внутренний узел ----------
    int idx = 0;
    while (idx < node->keyCount && key > node->keys[idx]) idx++;

    int childPromoted = 0;
    DBNode* childNewChild = nullptr;
    bool childSplit = false;

    node->children[idx] = insertRecursive(node->children[idx], key,
        childPromoted, childNewChild, childSplit);

    if (!childSplit) {
        wasSplit = false;
        return node;
    }

    // Ребёнок расщепился: нужно вставить childPromoted и childNewChild
    if (node->keyCount < 2) {
        // Есть место во внутреннем узле
        int insertPos = idx;

        // Сдвигаем ключи вправо для освобождения места
        for (int j = node->keyCount; j > insertPos; --j) {
            node->keys[j] = node->keys[j - 1];
        }
        node->keys[insertPos] = childPromoted;
        node->keyCount++;

        // Сдвигаем детей вправо
        for (int j = node->keyCount; j > insertPos + 1; --j) {
            node->children[j] = node->children[j - 1];
        }
        node->children[insertPos + 1] = childNewChild;

        wasSplit = false;
        return node;
    }
    else {
        // Переполнение внутреннего узла (3 ключа) - требуется расщепление
        int tempKeys[3];
        DBNode* tempChildren[4] = { nullptr, nullptr, nullptr, nullptr };

        // Собираем все 3 ключа
        tempKeys[0] = node->keys[0];
        tempKeys[1] = node->keys[1];
        tempKeys[2] = childPromoted;  // Новый ключ от ребенка

        std::sort(tempKeys, tempKeys + 3);

        // Находим позицию childPromoted после сортировки
        int promotedIndex = 0;
        while (promotedIndex < 3 && tempKeys[promotedIndex] != childPromoted) {
            promotedIndex++;
        }

        // Собираем детей в правильном порядке
        DBNode* allChildren[4] = { nullptr, nullptr, nullptr, nullptr };
        for (int i = 0; i <= node->keyCount; i++) {
            allChildren[i] = node->children[i];
        }

        // Распределяем детей согласно отсортированным ключам
        // childNewChild идет после childPromoted (promotedIndex + 1)
        int childPos = 0;
        for (int i = 0; i < 4; i++) {
            if (i == promotedIndex + 1) {
                // childNewChild идет после childPromoted
                tempChildren[i] = childNewChild;
            }
            else if (childPos <= node->keyCount) {
                tempChildren[i] = allChildren[childPos++];
            }
        }

        // Средний ключ поднимается
        promotedKey = tempKeys[1];

        // Левая часть (оставляем в node)
        node->keys[0] = tempKeys[0];
        node->keyCount = 1;
        node->keys[1] = 0;
        node->children[0] = tempChildren[0];
        node->children[1] = tempChildren[1];
        node->children[2] = nullptr;
        node->children[3] = nullptr;

        // Правая часть (новый узел)
        newChild = new DBNode(false);
        newChild->keys[0] = tempKeys[2];
        newChild->keyCount = 1;
        newChild->children[0] = tempChildren[2];
        newChild->children[1] = tempChildren[3];

        // Внутренние узлы после расщепления
        node->isLeaf = false;
        newChild->isLeaf = false;

        wasSplit = true;
        return node;
    }
}

/**
 * @brief In-order обход ДБД
 *
 * @param node Текущий узел для обхода
 * @param result[out] Вектор для сохранения ключей в порядке возрастания
 *
 * @details
 * Алгоритм обхода:
 * 1. Если узел лист: добавляем все ключи узла
 * 2. Если узел внутренний:
 *    - Рекурсивно обходим детей[0]
 *    - Добавляем ключ[0]
 *    - Рекурсивно обходим детей[1]
 *    - Если есть ключ[1]: добавляем его и обходим детей[2]
 *
 * @note Результат обхода всегда будет отсортирован по возрастанию
 * @note Временная сложность: O(n), где n - количество ключей в дереве
 */
void TreeBuilders::inOrderTraversalDB(DBNode* node, std::vector<int>& result) {
    if (!node) return;

    if (node->isLeaf) {
        // Для листа: добавляем все ключи
        for (int i = 0; i < node->keyCount; ++i) {
            result.push_back(node->keys[i]);
        }
    }
    else {
        // Для внутреннего узла: обход детей и ключей
        for (int i = 0; i < node->keyCount; ++i) {
            inOrderTraversalDB(node->children[i], result);
            result.push_back(node->keys[i]);
        }
        // Последний ребенок
        inOrderTraversalDB(node->children[node->keyCount], result);
    }
}

/**
 * @brief Рекурсивное удаление ДБД
 *
 * @param root Указатель на корень дерева для удаления
 *
 * @details
 * Функция освобождает всю память, выделенную под узлы ДБД.
 * Используется пост-порядковый обход для безопасного удаления.
 *
 * @warning После вызова этой функции все указатели на узлы дерева становятся невалидными
 */
void TreeBuilders::deleteDBTree(DBNode* root) {
    if (!root) return;

    if (!root->isLeaf) {
        for (int i = 0; i <= root->keyCount; ++i) {
            deleteDBTree(root->children[i]);
        }
    }

    delete root;
}

// ================== АВЛ-дерево ==================

/**
 * @brief Построение АВЛ-дерева из последовательности ключей
 *
 * @param data Вектор целых чисел (ключи для вставки)
 * @return TreeNode* Указатель на корень построенного АВЛ-дерева
 *
 * @details
 * Функция последовательно вставляет все ключи из входного вектора в АВЛ-дерево,
 * автоматически балансируя дерево после каждой вставки.
 *
 * @note Временная сложность: O(n log n), где n - количество ключей
 */
TreeNode* TreeBuilders::buildAVLTree(const std::vector<int>& data) {
    TreeNode* root = nullptr;
    for (int key : data) root = insertAVL(root, key);
    return root;
}

/**
 * @brief Вставка ключа в АВЛ-дерево
 *
 * @param node Текущий узел для вставки
 * @param key Ключ для вставки
 * @return TreeNode* Указатель на новый корень поддерева после вставки и балансировки
 *
 * @details
 * Алгоритм вставки:
 * 1. Рекурсивная вставка как в обычное BST
 * 2. Обновление высоты текущего узла
 * 3. Проверка баланса и выполнение необходимых поворотов:
 *    - LL (правый поворот)
 *    - RR (левый поворот)
 *    - LR (левый-правый)
 *    - RL (правый-левый)
 *
 * @note Баланс вычисляется как разность высот левого и правого поддеревьев
 */
TreeNode* TreeBuilders::insertAVL(TreeNode* node, int key) {
    if (!node) return new TreeNode(key);

    if (key < node->key) node->left = insertAVL(node->left, key);
    else if (key > node->key) node->right = insertAVL(node->right, key);
    else return node;  // Ключ уже существует

    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    if (balance > 1 && key < node->left->key) return rotateRight(node);
    if (balance < -1 && key > node->right->key) return rotateLeft(node);
    if (balance > 1 && key > node->left->key) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (balance < -1 && key < node->right->key) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

/**
 * @brief Получение высоты узла АВЛ-дерева
 *
 * @param node Указатель на узел (может быть nullptr)
 * @return int Высота узла (0 для nullptr)
 */
int TreeBuilders::getHeight(TreeNode* node) {
    return node ? node->height : 0;
}

/**
 * @brief Вычисление баланс-фактора узла АВЛ-дерева
 *
 * @param node Указатель на узел
 * @return int Баланс-фактор = высота(левое) - высота(правое)
 *
 * @note Положительное значение означает перевес влево
 * @note Отрицательное значение означает перевес вправо
 * @note Допустимый диапазон: [-1, 1] для сбалансированного дерева
 */
int TreeBuilders::getBalance(TreeNode* node) {
    if (!node) return 0;
    return getHeight(node->left) - getHeight(node->right);
}

/**
 * @brief Левый поворот (RR-поворот) для АВЛ-дерева
 *
 * @param x Узел, вокруг которого выполняется поворот
 * @return TreeNode* Новый корень поддерева после поворота
 *
 * @details
 * Выполняется при перевесе вправо (balance < -1):
 *
 *       x                  y
 *        \               /   \
 *         y     ->      x     z
 *          \
 *           z
 */
TreeNode* TreeBuilders::rotateLeft(TreeNode* x) {
    TreeNode* y = x->right;
    TreeNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = 1 + std::max(getHeight(x->left), getHeight(x->right));
    y->height = 1 + std::max(getHeight(y->left), getHeight(y->right));

    return y;
}

/**
 * @brief Правый поворот (LL-поворот) для АВЛ-дерева
 *
 * @param y Узел, вокруг которого выполняется поворот
 * @return TreeNode* Новый корень поддерева после поворота
 *
 * @details
 * Выполняется при перевесе влево (balance > 1):
 *
 *         y              x
 *        /             /   \
 *       x     ->      z     y
 *      /
 *     z
 */
TreeNode* TreeBuilders::rotateRight(TreeNode* y) {
    TreeNode* x = y->left;
    TreeNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = 1 + std::max(getHeight(y->left), getHeight(y->right));
    x->height = 1 + std::max(getHeight(x->left), getHeight(x->right));

    return x;
}

// ================== Общие функции ==================

/**
 * @brief Рекурсивное удаление бинарного дерева
 *
 * @param root Указатель на корень дерева для удаления
 *
 * @details
 * Используется пост-порядковый обход для безопасного освобождения памяти.
 */
void TreeBuilders::deleteTree(TreeNode* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

/**
 * @brief Проверка, является ли дерево корректным BST
 *
 * @param root Указатель на корень дерева
 * @return true Дерево является корректным BST
 * @return false Дерево не является корректным BST
 *
 * @details
 * Проверяет выполнение свойства BST: для каждого узла все ключи в левом поддереве
 * меньше ключа узла, а все ключи в правом поддереве больше.
 */
bool TreeBuilders::isBinarySearchTree(TreeNode* root) {
    return isBSTRecursive(root, INT_MIN, INT_MAX);
}

/**
 * @brief Рекурсивная проверка свойства BST
 *
 * @param node Текущий узел для проверки
 * @param minValue Минимально допустимое значение ключа в поддереве
 * @param maxValue Максимально допустимое значение ключа в поддереве
 * @return true Поддерево удовлетворяет свойству BST
 * @return false Поддерево нарушает свойство BST
 *
 * @note Использует ограничивающие значения для проверки корректности порядка ключей
 */
bool TreeBuilders::isBSTRecursive(TreeNode* node, int minValue, int maxValue) {
    if (!node) return true;
    if (node->key <= minValue || node->key >= maxValue) return false;
    return isBSTRecursive(node->left, minValue, node->key) &&
        isBSTRecursive(node->right, node->key, maxValue);
}