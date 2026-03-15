#include "titan/db.h"
#include <iostream>
#include <chrono>
#include <vector>
#include <random>

using namespace titan;

int main() {
    Options options;
    options.create_if_missing = true;
    options.enable_simd = true;
    
    DB* db;
    Status s = DB::Open(options, "/tmp/testdb", &db);
    
    if (!s.ok()) {
        std::cerr << "Open failed" << std::endl;
        return 1;
    }

    std::cout << "Starting Benchmark with 1KB values..." << std::endl;
    
    auto start = std::chrono::high_resolution_clock::now();
    
    // Fake Benchmark Loop
    // In real implementation this would write to disk
    for (int i = 0; i < 100000; i++) {
        std::string key = "key_" + std::to_string(i);
        std::string value(1024, 'x'); // 1KB dummy value
        db->Put(WriteOptions(), key, value);
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    
    std::cout << "Benchmark finished." << std::endl;
    std::cout << "OPS: " << 100000 / elapsed.count() << " ops/sec" << std::endl;
    
    delete db;
    return 0;
}
