# Hybrid Inventory Manager

A capstone portfolio project demonstrating a hybrid C/C++ architecture:

- **C layer** (`inventory.c`) — binary file I/O with `fread`/`fwrite`/`fseek`
- **C++ layer** (`InventoryManager.cpp`) — class wrapping C functions, STL `vector` + `sort`
- **Main** (`main.cpp`) — interactive menu with full input validation

---

## Project Structure

```
hybrid_inventory_manager/
├── include/
│   ├── inventory.h          # C struct + extern "C" function declarations
│   └── InventoryManager.h   # C++ class declaration
├── src/
│   ├── inventory.c          # C backend: binary file CRUD with fread/fwrite/fseek
│   ├── InventoryManager.cpp # C++ layer: calls C functions, uses STL
│   └── main.cpp             # Menu, input validation, re-ask loops
├── Makefile
├── CMakeLists.txt
└── README.md
```

---

## Build & Run Steps

### Using Make (recommended)

```bash
# Build
make

# Run
./inventory_manager

# Clean all build artifacts and data file
make clean
```

### Using CMake

```bash
mkdir build_cmake && cd build_cmake
cmake ..
make
./inventory_manager
```

### Requirements

- GCC / G++ with C11 and C++17 support
- Make or CMake ≥ 3.10

---

## Short Test Cases

### Test 1 – Add 3 items, exit, restart, list all
```
# Session 1
> 1  (Add)  ID=1, Name=Apple, Qty=10, Price=0.99
> 1  (Add)  ID=2, Name=Banana, Qty=5, Price=0.49
> 1  (Add)  ID=3, Name=Cherry, Qty=20, Price=1.99
> 6  (Exit)

# Session 2 – restart
> 5  (List all)
Expected: Apple, Banana, Cherry all appear ✓
```

### Test 2 – Update persists after restart
```
# Session 1
> 3  (Update)  ID=1, Name=Apple, Qty=99, Price=1.11
> 6  (Exit)

# Session 2 – restart
> 2  (View)  ID=1
Expected: Quantity=99, Price=1.11 ✓
```

### Test 3 – Deleted items do not appear in list or view
```
> 4  (Delete)  ID=2
> 5  (List all)
Expected: Banana does NOT appear ✓
> 2  (View)  ID=2
Expected: "[ERROR] Item ... not found or deleted" ✓
```

### Test 4 – Duplicate IDs are rejected
```
> 1  (Add)  ID=1, Name=Duplicate, Qty=1, Price=1.00
Expected: "[ERROR] Failed to add item. ID may already exist..." ✓
```

### Test 5 – Invalid inputs are re-asked, not crashed
```
> Enter ID: -5     → re-asked
> Enter ID: abc    → re-asked
> Enter Quantity: -1 → re-asked
> Enter Price: -0.5 → re-asked
> Enter Name: (blank) → re-asked
Expected: Prompts re-appear, no crash ✓
```

---

## Design Notes

- Data persists in `inventory.dat` (binary, same directory as executable).
- Soft delete sets `is_deleted = 1`; the record stays on disk but never appears in list/view.
- `list_items` loads all active records into a `std::vector`, then uses `std::sort` to sort by **ID** or **Name**.
- All C functions are guarded with `extern "C"` in the header so they link correctly from C++.
