#include <iostream>
#include <thread>
#include <chrono>
#include <iomanip>
#include <string>
#include <limits>
#include "SecOC.hpp"
#include "SokFvm.hpp"

void printHex(const std::vector<uint8_t>& data) {
    for (uint8_t c : data) {
        std::cout << std::setw(2) << std::setfill('0') << std::hex << static_cast<int>(c) << " ";
    }
    std::cout << std::dec << std::endl;
}

bool simulateCommunication(SecOC& sender_secoc, SecOC& receiver_secoc, SokFvm& sender_fvm, SokFvm& receiver_fvm, const std::vector<uint8_t>& message, bool should_succeed = true) {
    uint64_t sender_freshness = sender_fvm.getCurrentFreshnessValue();
    std::vector<uint8_t> signed_message = sender_secoc.signMessage(message, sender_freshness);

    std::cout << "Original message: ";
    for (uint8_t c : message) {
        std::cout << c;
    }
    std::cout << std::endl;

    std::cout << "Signed message (hex): ";
    printHex(signed_message);

    std::cout << "Sender freshness: " << sender_freshness << std::endl;
    std::cout << "Receiver freshness: " << receiver_fvm.getCurrentFreshnessValue() << std::endl;

    bool verification_result = receiver_secoc.verifyMessage(signed_message, receiver_fvm.getCurrentFreshnessValue());

    std::cout << "Verification result: " << (verification_result ? "Success" : "Failure");
    std::cout << (verification_result == should_succeed ? " (Expected)" : " (Unexpected)") << std::endl;

    return verification_result == should_succeed;
}

std::string getUserInput(const std::string& prompt) {
    std::string input;
    std::cout << prompt;
    std::getline(std::cin, input);
    return input;
}

uint64_t getUserInputUint64(const std::string& prompt) {
    while (true) {
        std::string input = getUserInput(prompt);
        try {
            return std::stoull(input);
        }
        catch (const std::exception&) {
            std::cout << "Invalid input. Please enter a valid unsigned 64-bit integer." << std::endl;
        }
    }
}

void runAutomatedScenarios() {
    SecOC sender_secoc("sender_secret_key");
    SecOC receiver_secoc("sender_secret_key");  // In real scenarios, keys would be securely exchanged
    SokFvm sender_fvm(1000);  // Start with a non-zero initial value
    SokFvm receiver_fvm(1000);  // Ensure both FVMs start with the same value

    std::vector<uint8_t> message1 = { 'H', 'e', 'l', 'l', 'o', ' ', 'W', 'o', 'r', 'l', 'd' };
    std::vector<uint8_t> message2 = { 'S', 'e', 'c', 'u', 'r', 'e', ' ', 'C', 'o', 'm', 'm' };

    int passed_scenarios = 0;
    int total_scenarios = 5;

    std::cout << "Scenario 1: Normal Communication" << std::endl;
    if (simulateCommunication(sender_secoc, receiver_secoc, sender_fvm, receiver_fvm, message1)) {
        passed_scenarios++;
    }
    sender_fvm.incrementFreshnessValue();
    receiver_fvm.incrementFreshnessValue();
    std::cout << std::endl;

    std::cout << "Scenario 2: Multiple Messages" << std::endl;
    if (simulateCommunication(sender_secoc, receiver_secoc, sender_fvm, receiver_fvm, message2)) {
        passed_scenarios++;
    }
    sender_fvm.incrementFreshnessValue();
    receiver_fvm.incrementFreshnessValue();
    std::cout << std::endl;

    std::cout << "Scenario 3: Replay Attack Simulation" << std::endl;
    uint64_t old_sender_freshness = sender_fvm.getCurrentFreshnessValue();
    std::vector<uint8_t> signed_message = sender_secoc.signMessage(message1, old_sender_freshness);

    // Simulate time passing and freshness values increasing
    sender_fvm.incrementFreshnessValue(1000);
    receiver_fvm.incrementFreshnessValue(1000);

    bool replay_verification = receiver_secoc.verifyMessage(signed_message, receiver_fvm.getCurrentFreshnessValue());

    std::cout << "Replay attack verification result: " << (replay_verification ? "Success (Bad!)" : "Failure (Good!)") << std::endl;
    if (!replay_verification) {
        passed_scenarios++;
    }
    std::cout << std::endl;

    std::cout << "Scenario 4: Freshness Value Synchronization" << std::endl;
    // Simulate receiver getting out of sync
    receiver_fvm.updateFreshnessValue(sender_fvm.getCurrentFreshnessValue() - 1000);

    bool sync_scenario_passed = true;
    if (simulateCommunication(sender_secoc, receiver_secoc, sender_fvm, receiver_fvm, message1, false)) {
        // Synchronize freshness values
        receiver_fvm.updateFreshnessValue(sender_fvm.getCurrentFreshnessValue());
        std::cout << "Freshness values synchronized" << std::endl;

        if (simulateCommunication(sender_secoc, receiver_secoc, sender_fvm, receiver_fvm, message1)) {
            passed_scenarios++;
        }
        else {
            sync_scenario_passed = false;
        }
    }
    else {
        sync_scenario_passed = false;
    }
    if (!sync_scenario_passed) {
        std::cout << "Synchronization scenario did not behave as expected" << std::endl;
    }
    std::cout << std::endl;

    std::cout << "Scenario 5: Different Keys" << std::endl;
    SecOC different_key_secoc("different_secret_key");
    if (simulateCommunication(sender_secoc, different_key_secoc, sender_fvm, receiver_fvm, message1, false)) {
        passed_scenarios++;
    }
    std::cout << std::endl;

    std::cout << passed_scenarios << " out of " << total_scenarios << " scenarios passed." << std::endl;
}

void runInteractiveMode() {
    std::string sender_key = "sender_secret_key";
    std::string receiver_key = "sender_secret_key";
    uint64_t initial_freshness = 1000;
    std::vector<uint8_t> message = { 'H', 'e', 'l', 'l', 'o', ' ', 'W', 'o', 'r', 'l', 'd' };

    while (true) {
        std::cout << "\n--- SecOC Interactive Demo Menu ---" << std::endl;
        std::cout << "1. Set sender key" << std::endl;
        std::cout << "2. Set receiver key" << std::endl;
        std::cout << "3. Set initial freshness value" << std::endl;
        std::cout << "4. Set message" << std::endl;
        std::cout << "5. Run normal communication" << std::endl;
        std::cout << "6. Run replay attack simulation" << std::endl;
        std::cout << "7. Run freshness value synchronization" << std::endl;
        std::cout << "8. Exit" << std::endl;
        std::cout << "Enter your choice: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
        case 1:
            sender_key = getUserInput("Enter sender key (any string): ");
            break;
        case 2:
            receiver_key = getUserInput("Enter receiver key (any string): ");
            break;
        case 3:
            initial_freshness = getUserInputUint64("Enter initial freshness value (non-negative integer): ");
            break;
        case 4:
        {
            std::string msg = getUserInput("Enter message (any string): ");
            message = std::vector<uint8_t>(msg.begin(), msg.end());
        }
        break;
        case 5:
        {
            std::cout << "Running normal communication with current settings..." << std::endl;
            SecOC sender_secoc(sender_key);
            SecOC receiver_secoc(receiver_key);
            SokFvm sender_fvm(initial_freshness);
            SokFvm receiver_fvm(initial_freshness);
            simulateCommunication(sender_secoc, receiver_secoc, sender_fvm, receiver_fvm, message);
        }
        break;
        case 6:
        {
            std::cout << "Simulating replay attack..." << std::endl;
            SecOC sender_secoc(sender_key);
            SecOC receiver_secoc(receiver_key);
            SokFvm sender_fvm(initial_freshness);
            SokFvm receiver_fvm(initial_freshness);

            uint64_t old_sender_freshness = sender_fvm.getCurrentFreshnessValue();
            std::vector<uint8_t> signed_message = sender_secoc.signMessage(message, old_sender_freshness);

            uint64_t time_passed = getUserInputUint64("Enter time passed (non-negative integer, represents freshness value increments): ");
            sender_fvm.incrementFreshnessValue(time_passed);
            receiver_fvm.incrementFreshnessValue(time_passed);

            bool replay_verification = receiver_secoc.verifyMessage(signed_message, receiver_fvm.getCurrentFreshnessValue());

            std::cout << "Replay attack verification result: " << (replay_verification ? "Success (Bad!)" : "Failure (Good!)") << std::endl;
        }
        break;
        case 7:
        {
            std::cout << "Simulating freshness value synchronization..." << std::endl;
            SecOC sender_secoc(sender_key);
            SecOC receiver_secoc(receiver_key);
            SokFvm sender_fvm(initial_freshness);
            SokFvm receiver_fvm(initial_freshness);

            uint64_t sync_diff = getUserInputUint64("Enter freshness value difference for desynchronization (non-negative integer): ");
            receiver_fvm.updateFreshnessValue(sender_fvm.getCurrentFreshnessValue() - sync_diff);

            std::cout << "Before synchronization:" << std::endl;
            simulateCommunication(sender_secoc, receiver_secoc, sender_fvm, receiver_fvm, message, false);

            std::cout << "Synchronizing freshness values..." << std::endl;
            receiver_fvm.updateFreshnessValue(sender_fvm.getCurrentFreshnessValue());

            std::cout << "After synchronization:" << std::endl;
            simulateCommunication(sender_secoc, receiver_secoc, sender_fvm, receiver_fvm, message);
        }
        break;
        case 8:
            std::cout << "Exiting interactive mode..." << std::endl;
            return;
        default:
            std::cout << "Invalid choice. Please try again." << std::endl;
        }
    }
}

int main() {
    std::cout << "Running automated scenarios..." << std::endl;
    runAutomatedScenarios();

    std::cout << "\nEntering interactive mode..." << std::endl;
    runInteractiveMode();

    return 0;
}