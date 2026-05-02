#include "InventoryManager.h"
#include "inventory.h"

#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <cstring>

// -------------------------------------------------------
// addItem
// -------------------------------------------------------
bool InventoryManager::addItem(int id, const std::string& name,
                               int quantity, float price) {
    Item item;
    item.id         = id;
    item.quantity   = quantity;
    item.price      = price;
    item.is_deleted = 0;

    // Copy name safely
    std::strncpy(item.name, name.c_str(), sizeof(item.name) - 1);
    item.name[sizeof(item.name) - 1] = '\0';

    int result = add_item(&item);
    if (result) {
        std::cout << "[OK] Item added successfully (ID=" << id << ").\n";
    } else {
        std::cout << "[ERROR] Failed to add item. ID may already exist or be invalid.\n";
    }
    return result == 1;
}

// -------------------------------------------------------
// viewItem
// -------------------------------------------------------
bool InventoryManager::viewItem(int id) {
    Item item;
    int result = get_item(id, &item);
    if (result) {
        std::cout << "\n--- Item Details ---\n";
        printItem(item);
        std::cout << "--------------------\n";
    } else {
        std::cout << "[ERROR] Item with ID=" << id << " not found or deleted.\n";
    }
    return result == 1;
}

// -------------------------------------------------------
// updateItem
// -------------------------------------------------------
bool InventoryManager::updateItem(int id, const std::string& name,
                                  int quantity, float price) {
    Item updated;
    updated.id         = id;
    updated.quantity   = quantity;
    updated.price      = price;
    updated.is_deleted = 0;

    std::strncpy(updated.name, name.c_str(), sizeof(updated.name) - 1);
    updated.name[sizeof(updated.name) - 1] = '\0';

    int result = update_item(id, &updated);
    if (result) {
        std::cout << "[OK] Item updated successfully (ID=" << id << ").\n";
    } else {
        std::cout << "[ERROR] Item with ID=" << id << " not found or deleted.\n";
    }
    return result == 1;
}

// -------------------------------------------------------
// deleteItem
// -------------------------------------------------------
bool InventoryManager::deleteItem(int id) {
    int result = delete_item(id);
    if (result) {
        std::cout << "[OK] Item soft-deleted (ID=" << id << ").\n";
    } else {
        std::cout << "[ERROR] Item with ID=" << id << " not found or already deleted.\n";
    }
    return result == 1;
}

// -------------------------------------------------------
// listItems – uses std::vector and std::sort (STL)
// -------------------------------------------------------
void InventoryManager::listItems(const std::string& sortBy) {
    const int MAX = 1000;
    Item buffer[MAX];
    int count = list_items(buffer, MAX);

    if (count == 0) {
        std::cout << "[INFO] No active items found.\n";
        return;
    }

    // Load into STL vector
    std::vector<Item> items(buffer, buffer + count);

    // Sort using std::sort
    if (sortBy == "name") {
        std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
            return std::string(a.name) < std::string(b.name);
        });
    } else {
        // Default: sort by ID
        std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
            return a.id < b.id;
        });
    }

    std::cout << "\n"
              << std::left
              << std::setw(6)  << "ID"
              << std::setw(42) << "Name"
              << std::setw(10) << "Quantity"
              << std::setw(10) << "Price"
              << "\n"
              << std::string(68, '-') << "\n";

    for (const auto& item : items) {
        printItem(item);
    }
    std::cout << std::string(68, '-') << "\n";
    std::cout << "Total active items: " << count << "\n\n";
}

// -------------------------------------------------------
// printItem (private helper)
// -------------------------------------------------------
void InventoryManager::printItem(const Item& item) const {
    std::cout << std::left
              << std::setw(6)  << item.id
              << std::setw(42) << item.name
              << std::setw(10) << item.quantity
              << std::fixed << std::setprecision(2)
              << item.price << "\n";
}
