#pragma once

#include "titan/db.h"
#include "util/arena.h"
#include "util/skiplist.h"

namespace titan {

// MemTable is an in-memory write buffer.
// It uses a SkipList to store keys in sorted order.
class MemTable {
 public:
  // MemTable reference counts are initialized to 0.  The caller must call
  // Ref() at least once.
  explicit MemTable(const Options& options);

  // Increase reference count.
  void Ref() { ++refs_; }

  // Drop reference count.  Delete if no more references exist.
  void Unref() {
    --refs_;
    if (refs_ <= 0) {
      delete this;
    }
  }

  // Returns an estimate of the number of bytes of data in use by this
  // data structure. It is safe to call when MemTable is being modified.
  size_t ApproximateMemoryUsage();

  // Add an entry into memtable.
  // If `value_type` is kTypeValue, `value` is the actual value.
  // If `value_type` is kTypeBlobIndex, `value` is the encoded blob index (offset).
  void Add(uint64_t seq, uint8_t value_type, const Slice& key, const Slice& value);

  // If memtable contains a value for key, store it in *value and return true.
  // If memtable contains a deletion for key, store a NotFound() error
  // in *status and return true.
  // Else, return false.
  bool Get(const Slice& key, std::string* value, Status* s);

 private:
  ~MemTable();  // Private since only Unref() should delete us

  struct KeyComparator {
    int operator()(const char* a, const char* b) const;
  };
  
  typedef SkipList<const char*, KeyComparator> Table;

  KeyComparator comparator_;
  int refs_;
  Arena arena_;
  Table table_;

  // No copying allowed
  MemTable(const MemTable&);
  void operator=(const MemTable&);
};

}  // namespace titan
