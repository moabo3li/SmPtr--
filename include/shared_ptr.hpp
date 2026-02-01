#pragma once

#include <atomic>
#include <cstddef>

namespace mo {

// Forward declarations
template <typename T> class shared_ptr;
template <typename T> class weak_ptr;

// Control block for reference counting
template <typename T> struct control_block {
  T *m_ptr{};
  std::atomic_size_t strong_count{};
  std::atomic_size_t weak_count{};

  control_block(T *ptr) : m_ptr(ptr), strong_count(1), weak_count(0) {}
  ~control_block() {}
};

// Shared pointer implementation
template <typename T> class shared_ptr {
private:
  T *m_ptr{};
  control_block<T> *cb_ptr{};

  void release() {
    if (!cb_ptr)
      return;

    cb_ptr->strong_count--;
    if (cb_ptr->strong_count == 0) {
      delete m_ptr;
      if (cb_ptr->weak_count == 0)
        delete cb_ptr;
    }
    m_ptr = nullptr;
    cb_ptr = nullptr;
  }

  friend class weak_ptr<T>;

public:
  // Constructors
  explicit shared_ptr(T *ptr = nullptr) : m_ptr(ptr) {
    if (m_ptr)
      cb_ptr = new control_block<T>(ptr);
    else
      cb_ptr = nullptr;
  }

  shared_ptr(const shared_ptr &other) {
    m_ptr = other.m_ptr;
    cb_ptr = other.cb_ptr;
    if (cb_ptr)
      cb_ptr->strong_count++;
  }

  shared_ptr(shared_ptr &&other) noexcept
      : m_ptr(other.m_ptr), cb_ptr(other.cb_ptr) {
    other.m_ptr = nullptr;
    other.cb_ptr = nullptr;
  }

  // Destructor
  ~shared_ptr() { release(); }

  // Assignment operators
  shared_ptr &operator=(const shared_ptr &other) {
    if (this == &other)
      return *this;

    release();
    m_ptr = other.m_ptr;
    cb_ptr = other.cb_ptr;

    if (cb_ptr)
      cb_ptr->strong_count++;

    return *this;
  }

  shared_ptr &operator=(shared_ptr &&other) noexcept {
    if (this == &other)
      return *this;

    release();
    m_ptr = other.m_ptr;
    cb_ptr = other.cb_ptr;
    other.m_ptr = nullptr;
    other.cb_ptr = nullptr;

    return *this;
  }

  // Member access operators
  T &operator*() const { return *m_ptr; }
  T *operator->() const { return m_ptr; }

  // Conversion operators
  explicit operator bool() const { return m_ptr != nullptr; }

  // Modifiers
  void reset(T *ptr = nullptr) {
    release();
    m_ptr = ptr;
    if (ptr) {
      cb_ptr = new control_block<T>(ptr);
    } else {
      cb_ptr = nullptr;
    }
  }

  // Observers
  T *get() const { return m_ptr; }

  size_t use_count() const { return cb_ptr ? cb_ptr->strong_count.load() : 0; }
};

} // namespace mo
