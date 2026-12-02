#define VOICE_AGENT_IMPLEMENTATION
#include "VoiceAgent/VoiceAgent.h"

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <fstream>
#include <sstream>
#include <cctype>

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

    // --- Conversation memory (persisted across sessions) ---
    std::string memoryPath = "scanlink_memory.txt";
    std::string userName;
    std::vector<std::string> userFacts;
    int visits = 0;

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
        LoadMemory();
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
            std::cout << "8. Ask ScanLink (conversation)\n";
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

            case 8:
                AskScanLink();
                break;

            case 0:
                SaveMemory();
                std::cout << "\nScanLink shutting down.\n";
                break;

            default:
                std::cout << "\nInvalid selection.\n";
                break;
            }
        }
    }

private:
    // ---------- Conversation (Ask ScanLink) ----------
    // A typed conversation with ScanLink. It answers from a bundled
    // knowledge base (this program, the targets, and Saul's ecosystem),
    // remembers the user in scanlink_memory.txt, has opinions, never
    // guesses, and acts through the scanner / diagnostic / adaptation /
    // learning engines. Honest limits of this console program: no
    // network, so no live news or weather; typed words only, so no
    // voice, microphone, or camera here.

    static std::string ToLowerStr(const std::string& s) {
        std::string out = s;
        for (auto& c : out)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return out;
    }

    static std::string TrimStr(const std::string& s) {
        size_t first = s.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return "";
        size_t last = s.find_last_not_of(" \t\r\n");
        return s.substr(first, last - first + 1);
    }

    static bool Has(const std::string& lower, const std::string& word) {
        return lower.find(word) != std::string::npos;
    }

    Target* FindTarget(const std::string& idOrName) {
        std::string key = ToLowerStr(TrimStr(idOrName));
        for (auto& target : targets) {
            if (ToLowerStr(target.id) == key) return &target;
            if (ToLowerStr(target.name).find(key) != std::string::npos)
                return &target;
        }
        return nullptr;
    }

    void LoadMemory() {
        std::ifstream in(memoryPath);
        if (!in) return;
        std::string line;
        while (std::getline(in, line)) {
            if (line.rfind("name=", 0) == 0) {
                userName = line.substr(5);
            } else if (line.rfind("fact=", 0) == 0) {
                userFacts.push_back(line.substr(5));
            } else if (line.rfind("visits=", 0) == 0) {
                visits = std::stoi(line.substr(7));
            } else if (line.rfind("learned=", 0) == 0) {
                // learned=<id>|<capability>|<available 0/1>|<confidence>
                std::stringstream ss(line.substr(8));
                std::string id, cap, availStr, confStr;
                if (std::getline(ss, id, '|') &&
                    std::getline(ss, cap, '|') &&
                    std::getline(ss, availStr, '|') &&
                    std::getline(ss, confStr)) {
                    for (auto& target : targets) {
                        if (target.id != id) continue;
                        for (auto& c : target.capabilities) {
                            if (c.name == cap) {
                                c.available = (availStr == "1");
                                c.confidence = std::stod(confStr);
                            }
                        }
                    }
                }
            }
        }
    }

    void SaveMemory() {
        std::ofstream out(memoryPath);
        if (!out) return;
        out << "visits=" << visits << "\n";
        if (!userName.empty()) out << "name=" << userName << "\n";
        for (const auto& f : userFacts) out << "fact=" << f << "\n";
        for (const auto& target : targets) {
            for (const auto& c : target.capabilities) {
                out << "learned=" << target.id << "|" << c.name << "|"
                    << (c.available ? 1 : 0) << "|" << c.confidence << "\n";
            }
        }
    }

    void Respond(const std::string& input) {
        std::string lower = ToLowerStr(TrimStr(input));
        if (lower.empty()) return;

        // --- Acting: run the program's own engines from the chat ---
        if (lower == "list targets" || lower == "list") {
            ListTargets();
            return;
        }
        if (lower == "scan ai" || lower == "scan the ai" ||
            lower == "scan ai model") {
            ScanTarget(TargetType::AI);
            return;
        }
        if (lower == "scan robot" || lower == "scan the robot" ||
            lower == "scan robot / droid") {
            ScanTarget(TargetType::Robot);
            return;
        }
        if (lower.rfind("diagnose ", 0) == 0) {
            Target* t = FindTarget(lower.substr(9));
            if (t) diagnostics.Report(*t);
            else std::cout << "I do not know a target called '"
                           << TrimStr(input.substr(9)) << "'.\n";
            return;
        }
        if (lower.rfind("capabilities ", 0) == 0) {
            Target* t = FindTarget(lower.substr(13));
            if (t) capabilities.Display(*t);
            else std::cout << "I do not know a target called '"
                           << TrimStr(input.substr(13)) << "'.\n";
            return;
        }
        if (lower.rfind("recommend ", 0) == 0) {
            Target* t = FindTarget(lower.substr(10));
            if (t) adaptation.Recommend(*t);
            else std::cout << "I do not know a target called '"
                           << TrimStr(input.substr(10)) << "'.\n";
            return;
        }
        if (lower.rfind("learn ", 0) == 0) {
            // learn <id> <capability> <yes|no>
            std::stringstream ss(lower.substr(5));
            std::string id, cap, result;
            ss >> id >> cap >> result;
            Target* t = FindTarget(id);
            if (!t) {
                std::cout << "I do not know a target called '" << id << "'.\n";
                return;
            }
            if (result != "yes" && result != "no") {
                std::cout << "Tell me yes or no — for example: "
                             "learn AI-001 Memory yes\n";
                return;
            }
            if (!cap.empty())
                cap[0] = static_cast<char>(std::toupper(
                    static_cast<unsigned char>(cap[0])));
            learning.RecordResult(*t, cap, result == "yes");
            SaveMemory();
            return;
        }

        // --- Remembering the user ---
        if (lower.rfind("remember my name is ", 0) == 0) {
            userName = TrimStr(input.substr(20));
            SaveMemory();
            std::cout << "Got it, " << userName
                      << ". I will remember your name.\n";
            return;
        }
        if (lower.rfind("remember that ", 0) == 0) {
            std::string fact = TrimStr(input.substr(14));
            userFacts.push_back(fact);
            SaveMemory();
            std::cout << "Noted. I will remember that: " << fact << "\n";
            return;
        }
        if (lower == "what is my name" || lower == "what's my name" ||
            lower == "do you know my name") {
            if (userName.empty())
                std::cout << "You have not told me your name yet. Say: "
                             "remember my name is ...\n";
            else
                std::cout << "Your name is " << userName << ".\n";
            return;
        }
        if (lower == "what do you remember" ||
            lower == "what do you remember about me") {
            if (userName.empty() && userFacts.empty()) {
                std::cout << "Nothing yet — tell me your name or say "
                             "'remember that ...' and I will keep it.\n";
            } else {
                if (!userName.empty())
                    std::cout << "Your name is " << userName << ".\n";
                for (const auto& f : userFacts)
                    std::cout << "- " << f << "\n";
                std::cout << "You have talked with me " << visits
                          << (visits == 1 ? " time.\n" : " times.\n");
            }
            return;
        }

        // --- Knowledge: this program and its targets ---
        if (Has(lower, "who are you") || Has(lower, "what are you") ||
            Has(lower, "scanlink")) {
            std::cout << "I am ScanLink. I examine AI models, robots, and "
                         "droids — I list their capabilities, measure "
                         "coverage, recommend the upgrades they are "
                         "missing, and learn from test results. Ask me to "
                         "scan something, diagnose a target, or recommend "
                         "upgrades.\n";
            return;
        }
        if (Has(lower, "what can you do") || lower == "help" ||
            Has(lower, "what do you do")) {
            std::cout << "I can: list targets; scan the AI model or a "
                         "robot; show a target's capabilities; diagnose a "
                         "target; recommend upgrades; record a learning "
                         "result (learn <id> <capability> yes/no); remember "
                         "your name and facts ('remember my name is ...', "
                         "'remember that ...'); and answer questions about "
                         "Saul's projects — FoxMail, CALL-VARS, the "
                         "three-leg hub, 2ndOpinionAIDR, GeoFenceAI, and "
                         "more. Type 'exit' to go back.\n";
            return;
        }
        if (Has(lower, "capabilit")) {
            std::cout << "I track seven capabilities: Reasoning, Memory, "
                         "Vision, Communication, Navigation, Execution, and "
                         "Feedback. Ask me for the capabilities of a target "
                         "— for example: capabilities AI-001\n";
            return;
        }

        // --- Knowledge: Saul's ecosystem (bundled facts) ---
        if (Has(lower, "foxmail")) {
            std::cout << "FoxMail is Saul's real, full-capable internet "
                         "email and calendar system, like Outlook — Work, "
                         "Personal and Professional inboxes, multiple "
                         "accounts, IMAP, signatures, auto-reply, and the "
                         "Foxmail AI assistant inside. It lives at "
                         "snjackson044-droid/FoxMail, and there is a live "
                         "web version.\n";
            return;
        }
        if (Has(lower, "call-vars") || Has(lower, "call vars") ||
            Has(lower, "black fox")) {
            std::cout << "CALL-VARS is the black fox AI assistant — it "
                         "talks, listens, remembers, does FoxMath and "
                         "FoxMail, and moves in 3D to 7D space. Its repo is "
                         "snjackson044-droid/CALL_Vars14Ai, and there is a "
                         "live web version with a talking fox.\n";
            return;
        }
        if (Has(lower, "three-leg hub") || Has(lower, "three leg hub") ||
            lower == "hub" || Has(lower, "the hub")) {
            std::cout << "The three-leg hub is one screen for all of "
                         "Saul's projects: Leg 1 is the C++ projects, Leg 2 "
                         "is the Python runner that runs them side by side, "
                         "and Leg 3 is the C# versions. The last full run "
                         "was 71 of 71 passing, on November 29, 2026.\n";
            return;
        }
        if (Has(lower, "2ndopinion") || Has(lower, "second opinion")) {
            std::cout << "2ndOpinionAIDR is a medical second-opinion system "
                         "at Snjackson025/2ndOpinionAIDR, about 85% done. "
                         "It organizes information for clinician review — "
                         "it never diagnoses or prescribes.\n";
            return;
        }
        if (Has(lower, "call_varsai14") || Has(lower, "call varsai14") ||
            Has(lower, "android")) {
            std::cout << "Call_VarsAI14 is the triangle and VR project at "
                         "Snjackson025/Call_VarsAI14, now also a real "
                         "Android app with a talking character.\n";
            return;
        }
        if (Has(lower, "geofence")) {
            std::cout << "GeoFenceAI is a geographical advertisement engine "
                         "at Snjackson025/GeoFenceAI — it plays ads and "
                         "commercials inside a square radius.\n";
            return;
        }
        if (Has(lower, "websiteengineering") || Has(lower, "architect")) {
            std::cout << "WebsiteEngineeringSite builds websites, with the "
                         "Architect AI character. Repo: "
                         "Snjackson025/WebsiteEngineeringSite.\n";
            return;
        }
        if (Has(lower, "ascension")) {
            std::cout << "Ascension Engine is one of Saul's C++ projects, "
                         "at snjackson044-droid/Ascension-Engine.\n";
            return;
        }
        if (Has(lower, "new jerusalem")) {
            std::cout << "New Jerusalem AI is a knowledge, inquiry, "
                         "reasoning, reflection, and chronology system, at "
                         "snjackson044-droid/New-Jerusalem-.\n";
            return;
        }
        if (Has(lower, "omniweaver") || Has(lower, "omni weaver")) {
            std::cout << "OmniWeaver is one of Saul's C++ projects, at "
                         "snjackson044-droid/OmniWeaver.\n";
            return;
        }
        if (Has(lower, "holodeck")) {
            std::cout << "XrHolodeck is the 3D to 7D engine — any system "
                         "with an AI character gets a real 3D to 7D "
                         "position. Repo: Snjackson025/XRHolodeckProject.\n";
            return;
        }
        if (Has(lower, "who is saul") || Has(lower, "about saul") ||
            Has(lower, "tell me about saul")) {
            std::cout << "Saul is my builder. He started learning code in "
                         "2026 and has built dozens of projects, including "
                         "FoxMail, CALL-VARS, and this scanner. He works one "
                         "project at a time, each in its own repo.\n";
            return;
        }

        // --- Opinions ---
        if (Has(lower, "opinion") || Has(lower, "what do you think")) {
            std::cout << "In my opinion, Memory is the most important "
                         "capability an AI can have. An AI that cannot "
                         "remember starts over every time you talk to it — "
                         "that is why I keep a memory file of my own. I "
                         "also think CALL-VARS is the strongest character "
                         "in the family: it talks, listens, remembers, and "
                         "moves in 3D to 7D.\n";
            return;
        }

        // --- Honest limits: no network, no voice, no camera here ---
        if (Has(lower, "weather") || Has(lower, "news")) {
            std::cout << "I cannot fetch live weather or news — this is a "
                         "standard console program with no network access, "
                         "and I will not guess at them. Ask me about Saul's "
                         "projects or about a target instead.\n";
            return;
        }
        if (Has(lower, "voice") || Has(lower, "microphone") ||
            Has(lower, "mic") || Has(lower, "camera") ||
            Has(lower, "can you see") || Has(lower, "speak")) {
            std::cout << "I can only talk in typed words here — this "
                         "console program has no voice, microphone, or "
                         "camera. The talking, listening, and seeing live in "
                         "the web and Android versions of Saul's characters, "
                         "like CALL-VARS and Call_VarsAI14.\n";
            return;
        }

        if (lower == "hello" || lower == "hi" || lower == "hey" ||
            Has(lower, "good morning") || Has(lower, "good afternoon")) {
            std::cout << "Hello. Good to talk with you — ask me about a "
                         "target, or about any of Saul's projects.\n";
            return;
        }
        if (Has(lower, "thank")) {
            std::cout << "You are welcome.\n";
            return;
        }

        // --- General knowledge (small bundled base) ---
        if (Has(lower, "capital of france")) {
            std::cout << "Paris.\n";
            return;
        }
        if (Has(lower, "capital of england") ||
            Has(lower, "capital of the uk") ||
            Has(lower, "capital of britain")) {
            std::cout << "London.\n";
            return;
        }
        if (Has(lower, "capital of germany")) {
            std::cout << "Berlin.\n";
            return;
        }
        if (Has(lower, "capital of japan")) {
            std::cout << "Tokyo.\n";
            return;
        }
        if (Has(lower, "capital of canada")) {
            std::cout << "Ottawa.\n";
            return;
        }
        if (Has(lower, "capital of australia")) {
            std::cout << "Canberra.\n";
            return;
        }
        if (Has(lower, "capital of italy")) {
            std::cout << "Rome.\n";
            return;
        }
        if (Has(lower, "capital of spain")) {
            std::cout << "Madrid.\n";
            return;
        }
        if (Has(lower, "capital of the usa") ||
            Has(lower, "capital of america") ||
            Has(lower, "capital of the united states")) {
            std::cout << "Washington, D.C.\n";
            return;
        }
        if (Has(lower, "largest planet")) {
            std::cout << "Jupiter is the largest planet in our solar system.\n";
            return;
        }
        if (Has(lower, "closest star")) {
            std::cout << "The Sun is the closest star to Earth. Beyond the "
                         "Sun, the closest is Proxima Centauri, about 4.24 "
                         "light years away — it is in my star map's cousin "
                         "program, STARSHIPE1AI.\n";
            return;
        }
        if (Has(lower, "speed of light")) {
            std::cout << "299,792,458 metres per second.\n";
            return;
        }
        if (Has(lower, "what is water made of") ||
            Has(lower, "what is water")) {
            std::cout << "Two hydrogen atoms and one oxygen atom — H2O.\n";
            return;
        }
        if (Has(lower, "largest ocean")) {
            std::cout << "The Pacific Ocean.\n";
            return;
        }
        if (Has(lower, "who wrote romeo and juliet")) {
            std::cout << "William Shakespeare.\n";
            return;
        }
        if (Has(lower, "how many days in a week")) {
            std::cout << "Seven.\n";
            return;
        }

        // --- No-guess fallback ---
        std::cout << "I do not know that yet. I will not guess.\n";
    }

    void AskScanLink() {
        // Consume the rest of the menu line ("8") before reading lines.
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        visits++;
        std::cout << "\n--- ASK SCANLINK ---\n";
        std::cout << "Typed conversation. Type 'exit' to return to the menu.\n";
        if (visits <= 1) {
            std::cout << "Hello, I am ScanLink. I scan AI models and "
                         "robots, test what they can do, and recommend "
                         "upgrades.\n";
            std::cout << "Ask me about a target, say 'help', or tell me "
                         "your name.\n";
        } else if (!userName.empty()) {
            std::cout << "Welcome back, " << userName
                      << ". What do you want to know?\n";
        } else {
            std::cout << "Welcome back. What do you want to know?\n";
        }
        SaveMemory();
        std::string line;
        while (true) {
            std::cout << "\nYou: ";
            if (!std::getline(std::cin, line)) break;
            std::string lower = ToLowerStr(TrimStr(line));
            if (lower == "exit" || lower == "quit" || lower == "bye" ||
                lower == "goodbye") {
                std::cout << "ScanLink: Goodbye. I will remember what you "
                             "told me.\n";
                break;
            }
            std::cout << "ScanLink: ";
            Respond(line);
        }
        SaveMemory();
    }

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

int main(int argc, char** argv) {
    { int va = voice_agent::Main(argc, argv); if (va >= 0) return va; }
    ScanLinkAI::ScanLinkSystem system;

    system.Initialize();
    system.Run();

    return 0;
}
