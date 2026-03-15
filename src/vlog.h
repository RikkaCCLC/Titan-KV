#pragma once

#include <string>
#include <memory>
#include "titan/status.h"
#include "titan/env.h"
#include "titan/db.h"

namespace titan {

// vLog Writer handles writing values to append-only log files.
// It manages file rotation and writes headers/footers for recovery.
class VLogWriter {
public:
    VLogWriter(const std::string& vlog_dir, const Options& options);
    ~VLogWriter();

    // Appends a value to the log and returns the file offset.
    // The offset encodes both file number and offset within file.
    Status AddRecord(const Slice& key, const Slice& value, uint64_t* offset);

    Status Sync();

private:
    std::string vlog_dir_;
    Options options_;
    uint64_t current_file_number_;
    uint64_t current_file_offset_;
    WritableFile* current_file_;

    Status RotateLogFile();
    std::string LogFileName(uint64_t number);
};

// vLog Reader handles reading values from log files based on offsets.
class VLogReader {
public:
    VLogReader(const std::string& vlog_dir, const Options& options);
    ~VLogReader();

    Status ReadRecord(uint64_t offset, std::string* value);

private:
    std::string vlog_dir_;
    Options options_;
    // Cache of open RandomAccessFiles to avoid opening/closing frequently
    // In a real implementation, this would be an LRU cache.
    // std::unordered_map<uint64_t, RandomAccessFile*> file_cache_;
};

} // namespace titan
