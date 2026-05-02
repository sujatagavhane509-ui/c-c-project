#ifndef INVENTORY_H
#define INVENTORY_H

#ifdef __cplusplus
extern "C" {
#endif

// Item data structure (C struct)
typedef struct {
    int id;
    char name[40];
    int quantity;
    float price;
    int is_deleted; // 0 = active, 1 = deleted
} Item;

// C backend function declarations
// Returns 1 for success, 0 for failure
int add_item(const Item* item);
int get_item(int id, Item* out);
int update_item(int id, const Item* updated);
int delete_item(int id);

// Returns the number of items copied into the buffer
int list_items(Item* buffer, int max_items);

#ifdef __cplusplus
}
#endif

#endif // INVENTORY_H
