#pragma once

#include <cstddef>

namespace mo {

template <typename T> class unique_ptr {
private:
  T *m_ptr{};

public:
  // Constructors
  explicit unique_ptr(T *ptr = nullptr) : m_ptr(ptr) {}

  unique_ptr(const unique_ptr &) = delete;

  unique_ptr(unique_ptr &&other) noexcept : m_ptr(other.m_ptr) {
    other.m_ptr = nullptr;
  }

  // Destructor
  ~unique_ptr() { delete m_ptr; }

  // Assignment operators
  unique_ptr &operator=(const unique_ptr &) = delete;

  unique_ptr &operator=(unique_ptr &&other) noexcept {
    if (this == &other)
      return *this;

    delete m_ptr;
    m_ptr = other.m_ptr;
    other.m_ptr = nullptr;

    return *this;
  }

  // Member access operators
  T &operator*() const { return *m_ptr; }
  T *operator->() const { return m_ptr; }

  // Modifiers
  void reset() {
    delete m_ptr;
    m_ptr = nullptr;
  }

  void reset(T *ptr) {
    delete m_ptr;
    m_ptr = ptr;
  }

  T *release() {
    T *ptr = m_ptr;
    m_ptr = nullptr;
    return ptr;
  }

  // Observers
  T *get() const { return m_ptr; }
};

} // namespace mo
