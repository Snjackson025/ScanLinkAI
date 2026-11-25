#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <limits>

namespace ScanLinkAI {

enum class TargetType {
    AI,
    Robot,
    Droid
};

struct Capability {
    std::string name;
    bool available = false;
    double confidence = 0.0;
};

struct Target {
    std::string id;
    std::string name;
    TargetType type;
    std::vector<Capability> capabilities;
    int scans = 0;
};

struct Upgrade {
    std::string name;
    std::string description;
    std::string capability;
};

class ScannerEngine {
public:
    Target Scan(Target target) {
        std::cout << "\n[SCANNER] Examining: "
                  << target.name << "\n";

        target.scans++;

        std::cout << "[SCANNER] Capability records: "
                  << target.capabilities.size() << "\n";

        std::cout << "[SCANNER] Scan complete.\n";

        return target;
    }
};

class CapabilityEngine {
public:
    void Display(const Target& target) {
        std::cout << "\n--- CAPABILITY PROFILE ---\n";

        for (const auto& capability : target.capabilities) {
            std::cout
                << std::left << std::setw(22)
                << capability.name
                << " Available: "
                << (capability.available ? "YES" : "NO")
                << " | Confidence: "
                << capability.confidence
                << "%\n";
        }
    }

    bool HasCapability(
        const Target& target,
        const std::string& name
    ) {
        for (const auto& capability : target.capabilities) {
            if (capability.name == name &&
                capability.available) {
                return true;
            }
        }
        return false;
    }
};

class DiagnosticEngine {
public:
    double Evaluate(const Target& target) {
        if (target.capabilities.empty())
            return 0.0;

        int available = 0;

        for (const auto& capability : target.capabilities) {
            if (capability.available)
                available++;
        }

        return 100.0 * available /
            target.capabilities.size();
    }

    void Report(const Target& target) {
        std::cout << "\n--- DIAGNOSTIC REPORT ---\n";
        std::cout << "Target: " << target.name << "\n";

        std::cout << "Capability coverage: "
                  << std::fixed << std::setprecision(1)
                  << Evaluate(target) << "%\n";
    }
};

class AdaptationEngine {
private:
    std::vector<Upgrade> upgrades = {
        {"Memory Bridge",
         "Adds an external persistent memory interface.",
         "Memory"},

        {"Vision Bridge",
         "Connects supported camera and image inputs.",
         "Vision"},

        {"Communication Bridge",
         "Adds supported communication interfaces.",
         "Communication"},

        {"Navigation Module",
         "Adds navigation and localization support.",
         "Navigation"},

        {"Execution Bridge",
         "Enables authorized external task execution.",
         "Execution"},

        {"Feedback Engine",
         "Adds testing and performance feedback.",
         "Feedback"}
    };

public:
    void Recommend(const Target& target) {
        std::cout << "\n--- ADAPTATION RECOMMENDATIONS ---\n";

        bool found = false;

        for (const auto& upgrade : upgrades) {
            bool exists = false;

            for (const auto& capability : target.capabilities) {
                if (capability.name == upgrade.capability &&
                    capability.available) {
                    exists = true;
                    break;
                }
            }

            if (!exists) {
                std::cout << "\nUpgrade: "
                          << upgrade.name << "\n";

                std::cout << upgrade.description << "\n";

                found = true;
            }
        }

        if (!found)
            std::cout << "No missing listed capabilities.\n";
    }
};

class LearningEngine {
public:
    void RecordResult(
        Target& target,
        const std::string& capability,
        bool successful
    ) {
        for (auto& item : target.capabilities) {
            if (item.name == capability) {
                if (successful) {
                    item.available = true;
                    item.confidence =
                        std::min(100.0, item.confidence + 10.0);
                }
                else {
                    item.confidence =
                        std::max(0.0, item.confidence - 10.0);
                }

                std::cout << "\n[LEARNING] "
                          << capability
                          << " updated.\n";
                return;
            }
        }

        std::cout << "\n[LEARNING] Unknown capability.\n";
    }
};

class ScanLinkSystem {
private:
    ScannerEngine scanner;
    CapabilityEngine capabilities;
    DiagnosticEngine diagnostics;
    AdaptationEngine adaptation;
    LearningEngine learning;

    std::vector<Target> targets;

public:
    void Initialize() {
        Target ai{
            "AI-001",
            "Sample AI Model",
            TargetType::AI,
            {
                {"Reasoning", true, 90.0},
                {"Memory", false, 0.0},
                {"Vision", true, 80.0},
                {"Communication", true, 90.0},
                {"Navigation", false, 0.0},
                {"Execution", false, 0.0},
                {"Feedback", true, 75.0}
            }
        };

        Target robot{
            "BOT-001",
            "Sample Robotics Unit",
            TargetType::Robot,
            {
                {"Reasoning", false, 0.0},
                {"Memory", true, 70.0},
                {"Vision", true, 85.0},
                {"Communication", true, 90.0},
                {"Navigation", true, 80.0},
                {"Execution", true, 90.0},
                {"Feedback", false, 0.0}
            }
        };

        targets.push_back(ai);
        targets.push_back(robot);
    }

    void Run() {
        int choice = -1;

        while (choice != 0) {
            std::cout << "\n================================\n";
            std::cout << "       SCANLINK AI v0.1\n";
            std::cout << "================================\n";

            std::cout << "1. List registered targets\n";
            std::cout << "2. Scan AI model\n";
            std::cout << "3. Scan robot / droid\n";
            std::cout << "4. View capabilities\n";
            std::cout << "5. Run diagnostics\n";
            std::cout << "6. Recommend upgrades\n";
            std::cout << "7. Record learning result\n";
            std::cout << "0. Exit\n";

            std::cout << "\nSelect: ";

            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(),
                    '\n'
                );
                choice = -1;
                continue;
            }

            switch (choice) {
            case 1:
                ListTargets();
                break;

            case 2:
                ScanTarget(TargetType::AI);
                break;

            case 3:
                ScanTarget(TargetType::Robot);
                break;

            case 4:
                ViewCapabilities();
                break;

            case 5:
                RunDiagnostics();
                break;

            case 6:
                RecommendUpgrades();
                break;

            case 7:
                RecordLearning();
                break;

            case 0:
                std::cout << "\nScanLink shutting down.\n";
                break;

            default:
                std::cout << "\nInvalid selection.\n";
                break;
            }
        }
    }

private:
    void ListTargets() {
        std::cout << "\n--- REGISTERED TARGETS ---\n";

        for (const auto& target : targets) {
            std::cout << target.id
                      << " | " << target.name << "\n";
        }
    }

    void ScanTarget(TargetType type) {
        for (auto& target : targets) {
            if (target.type == type) {
                target = scanner.Scan(target);
                return;
            }
        }

        std::cout << "No matching target registered.\n";
    }

    Target* SelectTarget() {
        ListTargets();

        std::string id;
        std::cout << "\nEnter target ID: ";
        std::cin >> id;

        for (auto& target : targets) {
            if (target.id == id)
                return &target;
        }

        std::cout << "Target not found.\n";
        return nullptr;
    }

    void ViewCapabilities() {
        Target* target = SelectTarget();

        if (target)
            capabilities.Display(*target);
    }

    void RunDiagnostics() {
        Target* target = SelectTarget();

        if (target)
            diagnostics.Report(*target);
    }

    void RecommendUpgrades() {
        Target* target = SelectTarget();

        if (target)
            adaptation.Recommend(*target);
    }

    void RecordLearning() {
        Target* target = SelectTarget();

        if (!target)
            return;

        std::string name;
        int result;

        std::cout << "Capability name: ";
        std::cin >> name;

        std::cout << "Test successful? (1=yes, 0=no): ";

        if (!(std::cin >> result) ||
            (result != 0 && result != 1)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );
            std::cout << "Invalid test result.\n";
            return;
        }

        learning.RecordResult(*target, name, result == 1);

        capabilities.Display(*target);
    }
};

}

int main() {
    ScanLinkAI::ScanLinkSystem system;

    system.Initialize();
    system.Run();

    return 0;
}
