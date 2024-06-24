// SecOC.hpp
#ifndef SECOC_HPP
#define SECOC_HPP

#include <vector>
#include <cstdint>
#include <string>

class SecOC {
public:
    SecOC(const std::string& secret_key);
    std::vector<uint8_t> signMessage(const std::vector<uint8_t>& message, uint64_t freshness_value);
    bool verifyMessage(const std::vector<uint8_t>& signed_message, uint64_t freshness_value);

private:
    std::string secret_key;
    std::vector<uint8_t> calculateMockHMAC(const std::vector<uint8_t>& data);
};

#endif // SECOC_HPP