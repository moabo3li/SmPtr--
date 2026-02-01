# SmPtr--

Custom C++ smart pointer implementation featuring `unique_ptr`, `shared_ptr`, and `weak_ptr`.

## Build & Run

```bash
make        # Build
./main      # Run tests
make clean  # Clean
```

## Features

- **unique_ptr**: Exclusive ownership, move-only
- **shared_ptr**: Reference counting with thread-safe atomic operations
- **weak_ptr**: Non-owning observer to break circular references

All types are in the `mo` namespace.

## Example

```cpp
#include "shared_ptr.hpp"

mo::shared_ptr<int> ptr(new int(42));
mo::shared_ptr<int> copy = ptr;  // Reference count = 2
```

## Note

Educational implementation - not for production use.
