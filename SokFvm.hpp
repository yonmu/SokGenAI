// SokFvm.hpp
#ifndef SOKFVM_HPP
#define SOKFVM_HPP

#include <cstdint>

class SokFvm {
public:
    SokFvm(uint64_t initial_value = 0);
    uint64_t getCurrentFreshnessValue();
    void updateFreshnessValue(uint64_t new_value);
    void incrementFreshnessValue(uint64_t increment = 1);

private:
    uint64_t current_value;
};

#endif // SOKFVM_HPP
