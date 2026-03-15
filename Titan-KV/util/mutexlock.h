#pragma once
#include <mutex>

namespace titan {

// A simple wrapper for mutex
class Mutex {
 public:
  Mutex() = default;
  ~Mutex() = default;

  void Lock() { mu_.lock(); }
  void Unlock() { mu_.unlock(); }
  void AssertHeld() {} // No-op in release build

 private:
  std::mutex mu_;
  
  // No copying
  Mutex(const Mutex&);
  void operator=(const Mutex&);
};

class MutexLock {
 public:
  explicit MutexLock(Mutex* mu) : mu_(mu) {
    this->mu_->Lock();
  }
  ~MutexLock() { this->mu_->Unlock(); }

 private:
  Mutex* const mu_;
  // No copying allowed
  MutexLock(const MutexLock&);
  void operator=(const MutexLock&);
};

} // namespace titan
