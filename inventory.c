#include <stdio.h>
#include <string.h>
#include "inventory.h"

#define DATA_FILE "inventory.dat"

// -------------------------------------------------------
// Helper: open the data file
// -------------------------------------------------------
static FILE* open_file(const char* mode) {
    return fopen(DATA_FILE, mode);
}

// -------------------------------------------------------
// add_item – append a new record; reject duplicate IDs
// Returns 1 on success, 0 on failure
// -------------------------------------------------------
int add_item(const Item* item) {
    if (!item || item->id <= 0) return 0;

    // Check for duplicate ID
    Item tmp;
    if (get_item(item->id, &tmp)) return 0; // ID already exists

    FILE* f = open_file("ab");
    if (!f) return 0;

    size_t written = fwrite(item, sizeof(Item), 1, f);
    fclose(f);
    return (written == 1) ? 1 : 0;
}

// -------------------------------------------------------
// get_item – find an active item by ID
// Returns 1 if found and active, 0 otherwise
// -------------------------------------------------------
int get_item(int id, Item* out) {
    if (!out || id <= 0) return 0;

    FILE* f = open_file("rb");
    if (!f) return 0;

    Item tmp;
    while (fread(&tmp, sizeof(Item), 1, f) == 1) {
        if (tmp.id == id && tmp.is_deleted == 0) {
            *out = tmp;
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

// -------------------------------------------------------
// update_item – overwrite the matching record in-place
// Returns 1 on success, 0 on failure
// -------------------------------------------------------
int update_item(int id, const Item* updated) {
    if (!updated || id <= 0) return 0;

    FILE* f = open_file("r+b");
    if (!f) return 0;

    Item tmp;
    long pos;
    int found = 0;

    while (1) {
        pos = ftell(f);
        if (fread(&tmp, sizeof(Item), 1, f) != 1) break;
        if (tmp.id == id && tmp.is_deleted == 0) {
            // Seek back and overwrite
            fseek(f, pos, SEEK_SET);
            Item new_item = *updated;
            new_item.id = id; // preserve original ID
            fwrite(&new_item, sizeof(Item), 1, f);
            found = 1;
            break;
        }
    }
    fclose(f);
    return found;
}

// -------------------------------------------------------
// delete_item – soft delete: set is_deleted = 1
// Returns 1 on success, 0 on failure
// -------------------------------------------------------
int delete_item(int id) {
    if (id <= 0) return 0;

    FILE* f = open_file("r+b");
    if (!f) return 0;

    Item tmp;
    long pos;
    int found = 0;

    while (1) {
        pos = ftell(f);
        if (fread(&tmp, sizeof(Item), 1, f) != 1) break;
        if (tmp.id == id && tmp.is_deleted == 0) {
            tmp.is_deleted = 1;
            fseek(f, pos, SEEK_SET);
            fwrite(&tmp, sizeof(Item), 1, f);
            found = 1;
            break;
        }
    }
    fclose(f);
    return found;
}

// -------------------------------------------------------
// list_items – copy all active items into buffer
// Returns number of items copied
// -------------------------------------------------------
int list_items(Item* buffer, int max_items) {
    if (!buffer || max_items <= 0) return 0;

    FILE* f = open_file("rb");
    if (!f) return 0;

    Item tmp;
    int count = 0;

    while (count < max_items && fread(&tmp, sizeof(Item), 1, f) == 1) {
        if (tmp.is_deleted == 0) {
            buffer[count++] = tmp;
        }
    }
    fclose(f);
    return count;
}
