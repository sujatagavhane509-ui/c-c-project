#include <iostream>
#include <string>
#include <limits>
#include "InventoryManager.h"

// -------------------------------------------------------
// Input helpers with validation
// -------------------------------------------------------

static int readPositiveInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value > 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "[INVALID] Please enter a positive integer.\n";
    }
}

static int readNonNegativeInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "[INVALID] Please enter 0 or more.\n";
    }
}

static float readNonNegativeFloat(const std::string& prompt) {
    float value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= 0.0f) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "[INVALID] Please enter 0 or more.\n";
    }
}

static std::string readNonEmptyString(const std::string& prompt) {
    std::string value;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, value);
        if (!value.empty()) return value;
        std::cout << "[INVALID] Name must not be empty.\n";
    }
}

// -------------------------------------------------------
// Menu display
// -------------------------------------------------------
static void showMenu() {
    std::cout << "\n========== Hybrid Inventory Manager ==========\n"
              << "  1. Add Item\n"
              << "  2. View Item\n"
              << "  3. Update Item\n"
              << "  4. Delete Item\n"
              << "  5. List All\n"
              << "  6. Exit\n"
              << "===============================================\n"
              << "Choice: ";
}

// -------------------------------------------------------
// Main
// -------------------------------------------------------
int main() {
    InventoryManager mgr;
    int choice;

    std::cout << "Welcome to the Hybrid Inventory Manager!\n";

    while (true) {
        showMenu();

        // Read menu choice
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "[INVALID] Please enter a number from 1 to 6.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {

        // ---- 1. Add Item ----
        case 1: {
            std::cout << "\n-- Add New Item --\n";
            int id         = readPositiveInt("Enter ID (positive int): ");
            std::string nm = readNonEmptyString("Enter Name: ");
            int qty        = readNonNegativeInt("Enter Quantity (>=0): ");
            float pr       = readNonNegativeFloat("Enter Price (>=0): ");
            mgr.addItem(id, nm, qty, pr);
            break;
        }

        // ---- 2. View Item ----
        case 2: {
            std::cout << "\n-- View Item by ID --\n";
            int id = readPositiveInt("Enter ID: ");
            mgr.viewItem(id);
            break;
        }

        // ---- 3. Update Item ----
        case 3: {
            std::cout << "\n-- Update Item --\n";
            int id         = readPositiveInt("Enter ID to update: ");
            std::string nm = readNonEmptyString("Enter new Name: ");
            int qty        = readNonNegativeInt("Enter new Quantity (>=0): ");
            float pr       = readNonNegativeFloat("Enter new Price (>=0): ");
            mgr.updateItem(id, nm, qty, pr);
            break;
        }

        // ---- 4. Delete Item ----
        case 4: {
            std::cout << "\n-- Delete Item --\n";
            int id = readPositiveInt("Enter ID to delete: ");
            mgr.deleteItem(id);
            break;
        }

        // ---- 5. List All ----
        case 5: {
            std::cout << "\n-- List All Active Items --\n";
            std::cout << "Sort by (1) ID  (2) Name: ";
            int sortChoice;
            std::string sortBy = "id";
            if (std::cin >> sortChoice) {
                if (sortChoice == 2) sortBy = "name";
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            mgr.listItems(sortBy);
            break;
        }

        // ---- 6. Exit ----
        case 6:
            std::cout << "Goodbye!\n";
            return 0;

        default:
            std::cout << "[INVALID] Please choose between 1 and 6.\n";
        }
    }
}
