#ifndef DB_NODE_H
#define DB_NODE_H

#include <algorithm>  // Добавляем для std::swap

/**
 * @struct DBNode
 * @brief Узел 2-3 дерева (ДБД)
 */
struct DBNode {
    int keys[3];          ///< Ключи (keys[0], keys[1] - актуальные, keys[2] - буфер при split)
    DBNode* children[4];  ///< Дочерние узлы
    int keyCount;         ///< Количество ключей (1 или 2)
    bool isLeaf;          ///< Флаг листа

    /**
     * @brief Конструктор узла
     * @param leaf Флаг, является ли узел листом (по умолчанию true)
     */
    DBNode(bool leaf = true) : keyCount(0), isLeaf(leaf) {
        for (int i = 0; i < 3; i++) keys[i] = 0;
        for (int i = 0; i < 4; i++) children[i] = nullptr;
    }

    /**
     * @brief Проверяет, есть ли два ключа
     * @return true если узел содержит 2 ключа
     */
    bool hasTwoKeys() const { return keyCount == 2; }

    /**
     * @brief Проверяет, полон ли узел
     * @return true если узел содержит 2 ключа
     */
    bool isFull() const { return keyCount == 2; }

    /**
     * @brief Добавляет ключ в узел
     * @param key Ключ для добавления
     * @return true если произошло переполнение (3 ключа)
     */
    bool addKey(int key) {
        if (keyCount == 0) {
            keys[0] = key;
            keyCount = 1;
            return false;
        }
        else if (keyCount == 1) {
            // Добавляем второй ключ с сортировкой
            if (key < keys[0]) {
                keys[1] = keys[0];
                keys[0] = key;
            }
            else {
                keys[1] = key;
            }
            keyCount = 2;
            return false;
        }
        else {
            // Временное переполнение - 3 ключа
            keys[2] = key;
            // Сортируем три ключа
            if (keys[0] > keys[1]) std::swap(keys[0], keys[1]);
            if (keys[1] > keys[2]) std::swap(keys[1], keys[2]);
            if (keys[0] > keys[1]) std::swap(keys[0], keys[1]);
            return true; // Произошло переполнение
        }
    }
};

#endif // DB_NODE_H