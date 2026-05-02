#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include <vector>
#include <string>
#include "inventory.h"

class InventoryManager {
public:
    // Add a new item; returns true on success
    bool addItem(int id, const std::string& name, int quantity, float price);

    // View a single item by ID; returns true if found
    bool viewItem(int id);

    // Update an existing item; returns true on success
    bool updateItem(int id, const std::string& name, int quantity, float price);

    // Soft-delete an item; returns true on success
    bool deleteItem(int id);

    // List all active items, sorted by id or name
    void listItems(const std::string& sortBy = "id");

private:
    // Helper: print a single item row
    void printItem(const Item& item) const;
};

#endif // INVENTORY_MANAGER_H
