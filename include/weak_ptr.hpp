#pragma once

#include "shared_ptr.hpp"
#include <cstddef>

namespace mo {

template <typename T> class weak_ptr {
private:
  T *m_ptr{};
  control_block<T> *cb_ptr{};

  void release() {
    if (!cb_ptr)
      return;

    cb_ptr->weak_count--;
    if (cb_ptr->weak_count == 0 && cb_ptr->strong_count == 0)
      delete cb_ptr;
  }

  friend class shared_ptr<T>;

public:
  // Constructors
  weak_ptr() = default;

  weak_ptr(const shared_ptr<T> &sh_ptr)
      : m_ptr(sh_ptr.m_ptr), cb_ptr(sh_ptr.cb_ptr) {
    if (cb_ptr)
      cb_ptr->weak_count++;
  }

  weak_ptr(const weak_ptr &other) : m_ptr(other.m_ptr), cb_ptr(other.cb_ptr) {
    if (cb_ptr)
      cb_ptr->weak_count++;
  }

  weak_ptr(weak_ptr &&other) noexcept
      : m_ptr(other.m_ptr), cb_ptr(other.cb_ptr) {
    other.m_ptr = nullptr;
    other.cb_ptr = nullptr;
  }

  // Destructor
  ~weak_ptr() { release(); }

  // Assignment operators
  weak_ptr &operator=(const weak_ptr &other) {
    if (this == &other)
      return *this;

    release();
    m_ptr = other.m_ptr;
    cb_ptr = other.cb_ptr;

    if (cb_ptr)
      cb_ptr->weak_count++;

    return *this;
  }

  weak_ptr &operator=(weak_ptr &&other) noexcept {
    if (this == &other)
      return *this;

    release();
    m_ptr = other.m_ptr;
    cb_ptr = other.cb_ptr;
    other.m_ptr = nullptr;
    other.cb_ptr = nullptr;

    return *this;
  }

  // Modifiers
  shared_ptr<T> lock() {
    if (!cb_ptr)
      return shared_ptr<T>();

    std::size_t old_count = cb_ptr->strong_count.load();
    while (old_count) {
      if (cb_ptr->strong_count.compare_exchange_weak(old_count,
                                                     old_count + 1)) {
        shared_ptr<T> sh_ptr;
        sh_ptr.m_ptr = m_ptr;
        sh_ptr.cb_ptr = cb_ptr;
        return sh_ptr;
      }
    }

    return shared_ptr<T>();
  }

  // Observers
  bool expired() const { return !cb_ptr || cb_ptr->strong_count == 0; }

  size_t use_count() const { return cb_ptr ? cb_ptr->strong_count.load() : 0; }
};

} // namespace mo
