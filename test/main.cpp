#include "shared_ptr.hpp"
#include "unique_ptr.hpp"
#include "weak_ptr.hpp"
#include <functional>
#include <iostream>
#include <memory>

int main() {
  std::cout << "=== Testing unique_ptr for single objects ===" << std::endl;
  mo::unique_ptr<int> ptr(new int(42));
  std::cout << "Value: " << *ptr << std::endl;
  std::cout << "Address: " << ptr.get() << std::endl;

  // Test move semantics
  mo::unique_ptr<int> ptr2 = std::move(ptr);
  std::cout << "After move - ptr is null: " << (ptr.get() == nullptr)
            << std::endl;
  std::cout << "After move - ptr2 value: " << *ptr2 << std::endl;

  std::cout << "\n=== Testing shared_ptr for single objects ===" << std::endl;

  // Create shared_ptr
  mo::shared_ptr<int> sh_ptr(new int(100));
  std::cout << "Value: " << *sh_ptr << std::endl;
  std::cout << "Use count: " << sh_ptr.use_count() << std::endl;

  // Test reference counting
  {
    mo::shared_ptr<int> sh_ptr2 = sh_ptr;
    std::cout << "After copy - use count: " << sh_ptr.use_count() << std::endl;
    std::cout << "sh_ptr2 value: " << *sh_ptr2 << std::endl;
  }
  std::cout << "After scope exit - use count: " << sh_ptr.use_count()
            << std::endl;

  std::cout << "\n=== Testing weak_ptr for single objects ===" << std::endl;

  mo::weak_ptr<int> wk_ptr(sh_ptr);
  std::cout << "Weak ptr use count: " << wk_ptr.use_count() << std::endl;
  std::cout << "Weak ptr expired: " << wk_ptr.expired() << std::endl;

  // Lock and access
  if (auto locked = wk_ptr.lock()) {
    std::cout << "Locked value: " << *locked << std::endl;
    std::cout << "Use count after lock: " << locked.use_count() << std::endl;
  }

  // Test expiration
  sh_ptr.reset();
  std::cout << "After reset - weak ptr expired: " << wk_ptr.expired()
            << std::endl;
  std::cout << "After reset - weak ptr use count: " << wk_ptr.use_count()
            << std::endl;

  std::cout << "\n=== Size comparisons ===" << std::endl;
  std::cout << "sizeof(std::shared_ptr<int>): " << sizeof(std::shared_ptr<int>)
            << std::endl;
  std::cout << "sizeof(std::weak_ptr<int>): " << sizeof(std::weak_ptr<int>)
            << std::endl;

  return 0;
}
