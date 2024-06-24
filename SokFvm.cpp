// SokFvm.cpp
#include "SokFvm.hpp"

SokFvm::SokFvm(uint64_t initial_value) : current_value(initial_value) {}

uint64_t SokFvm::getCurrentFreshnessValue() {
    return current_value;
}

void SokFvm::updateFreshnessValue(uint64_t new_value) {
    current_value = new_value;
}

void SokFvm::incrementFreshnessValue(uint64_t increment) {
    current_value += increment;
}
