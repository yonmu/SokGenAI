// SecOC.cpp
#include "SecOC.hpp"
#include <numeric>

SecOC::SecOC(const std::string& secret_key) : secret_key(secret_key) {}

std::vector<uint8_t> SecOC::signMessage(const std::vector<uint8_t>& message, uint64_t freshness_value) {
    std::vector<uint8_t> data = message;
    data.insert(data.end(), reinterpret_cast<uint8_t*>(&freshness_value),
        reinterpret_cast<uint8_t*>(&freshness_value) + sizeof(freshness_value));

    std::vector<uint8_t> hmac = calculateMockHMAC(data);
    std::vector<uint8_t> signed_message = message;
    signed_message.insert(signed_message.end(), hmac.begin(), hmac.end());

    return signed_message;
}

bool SecOC::verifyMessage(const std::vector<uint8_t>& signed_message, uint64_t freshness_value) {
    if (signed_message.size() < 32) {  // 32 is our mock HMAC size
        return false;
    }

    std::vector<uint8_t> message(signed_message.begin(), signed_message.end() - 32);
    std::vector<uint8_t> received_hmac(signed_message.end() - 32, signed_message.end());

    std::vector<uint8_t> data = message;
    data.insert(data.end(), reinterpret_cast<uint8_t*>(&freshness_value),
        reinterpret_cast<uint8_t*>(&freshness_value) + sizeof(freshness_value));

    std::vector<uint8_t> calculated_hmac = calculateMockHMAC(data);

    return (calculated_hmac == received_hmac);
}

std::vector<uint8_t> SecOC::calculateMockHMAC(const std::vector<uint8_t>& data) {
    // This is a very simple mock HMAC function. Do not use in production!
    std::vector<uint8_t> hmac(32, 0);  // 32-byte mock HMAC
    for (size_t i = 0; i < data.size(); ++i) {
        hmac[i % 32] ^= data[i];
    }
    uint8_t sum = std::accumulate(secret_key.begin(), secret_key.end(), 0);
    for (auto& byte : hmac) {
        byte ^= sum;
    }
    return hmac;
}