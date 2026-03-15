#include "titan/env.h"
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <errno.h>

namespace titan {

namespace {

// POSIX implementation of Env
class PosixSequentialFile : public SequentialFile {
 private:
  std::string filename_;
  FILE* file_;

 public:
  PosixSequentialFile(const std::string& fname, FILE* f)
      : filename_(fname), file_(f) {}
  ~PosixSequentialFile() override { fclose(file_); }

  Status Read(size_t n, Slice* result, char* scratch) override {
    Status s;
    size_t r = fread(scratch, 1, n, file_);
    *result = Slice(scratch, r);
    if (r < n) {
      if (feof(file_)) {
        // We leave status as ok if we hit the end of the file
      } else {
        // A partial read with an error: return a non-ok status
        s = Status::IOError(filename_, strerror(errno));
      }
    }
    return s;
  }

  Status Skip(uint64_t n) override {
    if (fseek(file_, n, SEEK_CUR)) {
      return Status::IOError(filename_, strerror(errno));
    }
    return Status::OK();
  }
};

class PosixRandomAccessFile : public RandomAccessFile {
 private:
  std::string filename_;
  int fd_;

 public:
  PosixRandomAccessFile(const std::string& fname, int fd)
      : filename_(fname), fd_(fd) {}
  ~PosixRandomAccessFile() override { close(fd_); }

  Status Read(uint64_t offset, size_t n, Slice* result,
              char* scratch) const override {
    Status s;
    ssize_t r = pread(fd_, scratch, n, static_cast<off_t>(offset));
    *result = Slice(scratch, (r < 0) ? 0 : r);
    if (r < 0) {
      // An error: return a non-ok status
      s = Status::IOError(filename_, strerror(errno));
    }
    return s;
  }
};

class PosixWritableFile : public WritableFile {
 private:
  std::string filename_;
  FILE* file_;

 public:
  PosixWritableFile(const std::string& fname, FILE* f)
      : filename_(fname), file_(f) {}

  ~PosixWritableFile() override {
    if (file_ != nullptr) {
      // Ignoring any potential errors
      fclose(file_);
    }
  }

  Status Append(const Slice& data) override {
    size_t r = fwrite(data.data(), 1, data.size(), file_);
    if (r != data.size()) {
      return Status::IOError(filename_, strerror(errno));
    }
    return Status::OK();
  }

  Status Close() override {
    Status result;
    if (fclose(file_) != 0) {
      result = Status::IOError(filename_, strerror(errno));
    }
    file_ = nullptr;
    return result;
  }

  Status Flush() override {
    if (fflush(file_) != 0) {
      return Status::IOError(filename_, strerror(errno));
    }
    return Status::OK();
  }

  Status Sync() override {
    if (fflush(file_) != 0 ||
        fsync(fileno(file_)) != 0) {
      return Status::IOError(filename_, strerror(errno));
    }
    return Status::OK();
  }
};

class PosixEnv : public Env {
 public:
  PosixEnv() = default;
  ~PosixEnv() override = default;

  Status NewSequentialFile(const std::string& fname,
                           SequentialFile** result) override {
    FILE* f = fopen(fname.c_str(), "r");
    if (f == nullptr) {
      *result = nullptr;
      return Status::IOError(fname, strerror(errno));
    } else {
      *result = new PosixSequentialFile(fname, f);
      return Status::OK();
    }
  }

  Status NewRandomAccessFile(const std::string& fname,
                             RandomAccessFile** result) override {
    int fd = open(fname.c_str(), O_RDONLY);
    if (fd < 0) {
      *result = nullptr;
      return Status::IOError(fname, strerror(errno));
    }
    *result = new PosixRandomAccessFile(fname, fd);
    return Status::OK();
  }

  Status NewWritableFile(const std::string& fname,
                         WritableFile** result) override {
    FILE* f = fopen(fname.c_str(), "w");
    if (f == nullptr) {
      *result = nullptr;
      return Status::IOError(fname, strerror(errno));
    } else {
      *result = new PosixWritableFile(fname, f);
      return Status::OK();
    }
  }

  bool FileExists(const std::string& fname) override {
    return access(fname.c_str(), F_OK) == 0;
  }

  Status GetChildren(const std::string& dir,
                     std::vector<std::string>* result) override {
    result->clear();
    DIR* d = opendir(dir.c_str());
    if (d == nullptr) {
      return Status::IOError(dir, strerror(errno));
    }
    struct dirent* entry;
    while ((entry = readdir(d)) != nullptr) {
      result->push_back(entry->d_name);
    }
    closedir(d);
    return Status::OK();
  }

  Status DeleteFile(const std::string& fname) override {
    if (unlink(fname.c_str()) != 0) {
      return Status::IOError(fname, strerror(errno));
    }
    return Status::OK();
  }

  Status CreateDir(const std::string& name) override {
    if (mkdir(name.c_str(), 0755) != 0) {
      return Status::IOError(name, strerror(errno));
    }
    return Status::OK();
  }

  Status DeleteDir(const std::string& name) override {
    if (rmdir(name.c_str()) != 0) {
      return Status::IOError(name, strerror(errno));
    }
    return Status::OK();
  }

  Status GetFileSize(const std::string& fname, uint64_t* file_size) override {
    struct stat sbuf;
    if (stat(fname.c_str(), &sbuf) != 0) {
      *file_size = 0;
      return Status::IOError(fname, strerror(errno));
    } else {
      *file_size = sbuf.st_size;
    }
    return Status::OK();
  }

  Status RenameFile(const std::string& src, const std::string& target) override {
    if (rename(src.c_str(), target.c_str()) != 0) {
      return Status::IOError(src, strerror(errno));
    }
    return Status::OK();
  }
};

}  // namespace

Env* Env::Default() {
  static PosixEnv default_env;
  return &default_env;
}

}  // namespace titan
