#pragma once

#include <string>
#include <memory>
#include <vector>
#include "titan/status.h"
#include "titan/slice.h"

namespace titan {

struct Options {
    // If true, the database will be created if it is missing.
    bool create_if_missing = true;

    // If true, an error is raised if the database already exists.
    bool error_if_exists = false;

    // Amount of data to build up in memory (backed by an unsorted log
    // on disk) before converting to a sorted on-disk file.
    // Larger values increase performance, especially during bulk loads.
    // Up to two write buffers may be held in memory at the same time,
    // so you may wish to adjust this parameter to control memory usage.
    // Also, a larger write buffer will result in a longer recovery time
    // the next time the database is opened.
    size_t write_buffer_size = 64 * 1024 * 1024; // 64MB

    // Enable SIMD optimization for key comparison in memtable
    bool enable_simd = true;

    // Path to store value logs (vLogs). If empty, same as DB path.
    std::string v_log_dir;
    
    // Threshold size for separating value from LSM-tree.
    // Values larger than this will be stored in vLog.
    size_t min_blob_size = 1024; // 1KB
};

struct ReadOptions {
    // If true, all data read from underlying storage will be
    // verified against corresponding checksums.
    bool verify_checksums = false;

    // Should the data be cached in memory?
    bool fill_cache = true;
};

struct WriteOptions {
    // If true, the write will be flushed from the operating system
    // buffer cache (by calling WritableFile::Sync()) before the write
    // is considered complete.  If this flag is true, writes will be
    // slower.
    //
    // If this flag is false, and the machine crashes, some recent
    // writes may be lost.  Note that if it is just the process that
    // crashes (i.e., the machine does not reboot), no writes will be
    // lost even if sync==false.
    //
    // In other words, a DB write with sync==false has similar
    // crash semantics as the "write()" system call.  A DB write
    // with sync==true has similar crash semantics as the "write()"
    // system call followed by "fsync()".
    bool sync = false;
};

class DB {
public:
    static Status Open(const Options& options, const std::string& name, DB** dbptr);
    
    virtual ~DB();

    virtual Status Put(const WriteOptions& options, const Slice& key, const Slice& value) = 0;
    virtual Status Get(const ReadOptions& options, const Slice& key, std::string* value) = 0;
    virtual Status Delete(const WriteOptions& options, const Slice& key) = 0;

    // Trigger manual garbage collection for vLogs
    virtual Status RunGC() = 0;
};

} // namespace titan
