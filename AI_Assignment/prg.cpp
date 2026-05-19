#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <numeric>
#include <iomanip>
#include <algorithm>

// ==========================================
// ABSTRACTION: Contract for AI-driven learners
// ==========================================
class ILearnerProfile {
protected:
    std::string id;
    std::string name;
    double attendance;        // 0-100%
    std::vector<double> testScores;
    double submissionRate;    // 0-100%
    double confidenceScore;   // 1-10

public:
    ILearnerProfile(std::string id, std::string name, double attendance,
                    std::vector<double> scores, double subRate, double confidence)
        : id(std::move(id)), name(std::move(name)), attendance(attendance),
          testScores(std::move(scores)), submissionRate(subRate), confidenceScore(confidence) {}

    virtual ~ILearnerProfile() = default; // Essential for safe polymorphic deletion

    // Pure virtual: Enforces implementation in derived classes
    virtual double computeAIIndex() const = 0;
    virtual std::string classify() const = 0;
    virtual std::string recommend() const = 0;

    // ENCAPSULATION: Read-only, safe access
    std::string getName() const { return name; }
    double getAvgScore() const {
        if (testScores.empty()) return 0.0;
        return std::accumulate(testScores.begin(), testScores.end(), 0.0) / testScores.size();
    }
};

// ==========================================
// INHERITANCE: STEM Domain Implementation
// ==========================================
class STEMStudent : public ILearnerProfile {
private:
    double labPerformance; // 0-100

public:
    STEMStudent(std::string id, std::string name, double attendance,
                std::vector<double> scores, double subRate, double confidence, double lab)
        : ILearnerProfile(id, name, attendance, scores, subRate, confidence), labPerformance(lab) {}

    // HEURISTIC AI LOGIC: Weighted multi-criteria scoring
    double computeAIIndex() const override {
        double avg = getAvgScore();
        // STEM heuristic: Heavy on practical application & consistency
        double index = (avg * 0.30) + (attendance * 0.15) + (submissionRate * 0.20) +
                       (confidenceScore * 10.0) + (labPerformance * 0.35);
        
        // Clamp to valid AI Index range [0, 100]
        return (index < 0.0) ? 0.0 : (index > 100.0) ? 100.0 : index;
    }

    std::string classify() const override {
        double idx = computeAIIndex();
        if (idx >= 85) return "High Performer";
        if (idx >= 65) return "Steady Progress";
        return "Needs Intervention";
    }

    std::string recommend() const override {
        std::string status = classify();
        std::string rec = "[" + status + "] ";

        // Rule-based AI recommendations
        if (getAvgScore() < 60) rec += "Revise foundational theory. Use spaced repetition. ";
        if (submissionRate < 80) rec += "Optimize time management. Break tasks into sprints. ";
        if (labPerformance < 70) rec += "Increase hands-on practice. Pair with lab mentors. ";
        if (confidenceScore <= 5) rec += "Join peer-review groups to build technical confidence. ";
        if (status == "High Performer") rec += "Eligible for research assistantships & hackathons. ";

        return rec;
    }
};

// ==========================================
// INHERITANCE: Management Domain Implementation
// (Different heuristic weights & rules)
// ==========================================
class ManagementStudent : public ILearnerProfile {
private:
    double groupProjectScore; // 0-100

public:
    ManagementStudent(std::string id, std::string name, double attendance,
                      std::vector<double> scores, double subRate, double confidence, double group)
        : ILearnerProfile(id, name, attendance, scores, subRate, confidence), groupProjectScore(group) {}

    double computeAIIndex() const override {
        double avg = getAvgScore();
        // Management heuristic: Heavy on collaboration & presentation
        double index = (avg * 0.25) + (attendance * 0.20) + (submissionRate * 0.15) +
                       (confidenceScore * 10.0) + (groupProjectScore * 0.40);
        return (index < 0.0) ? 0.0 : (index > 100.0) ? 100.0 : index;
    }

    std::string classify() const override {
        double idx = computeAIIndex();
        if (idx >= 80) return "Strategic Leader";
        if (idx >= 60) return "Developing Professional";
        return "Requires Coaching";
    }

    std::string recommend() const override {
        std::string status = classify();
        std::string rec = "[" + status + "] ";
        if (groupProjectScore < 65) rec += "Strengthen teamwork & conflict resolution skills. ";
        if (attendance < 75) rec += "Consistent presence is critical for networking. ";
        if (confidenceScore <= 4) rec += "Practice public speaking & case study presentations. ";
        if (status == "Strategic Leader") rec += "Ready for consulting internships & leadership roles. ";
        return rec;
    }
};

// ==========================================
// SYSTEM RUNNER: Demonstrates Polymorphism
// ==========================================
class AIIntelligenceEngine {
public:
    void processBatch(const std::vector<std::unique_ptr<ILearnerProfile>>& learners) const {
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "\n=== AI INTELLIGENCE SYSTEM REPORT ===\n";
        for (const auto& learner : learners) {
            std::cout << "\n👤 " << learner->getName() << "\n";
            std::cout << "📊 AI Index: " << learner->computeAIIndex() << "/100\n";
            std::cout << "🏷️  Classification: " << learner->classify() << "\n";
            std::cout << "💡 Recommendation: " << learner->recommend() << "\n";
            std::cout << "-----------------------------------\n";
        }
    }
};

int main() {
    // POLYMORPHISM: Base class pointers hold derived objects
    std::vector<std::unique_ptr<ILearnerProfile>> cohort;

    cohort.push_back(std::make_unique<STEMStudent>(
        "S001", "Aarav Sharma", 88, std::vector<double>{78, 85, 92, 80}, 90, 7, 85
    ));

    cohort.push_back(std::make_unique<ManagementStudent>(
        "M002", "Priya Deshmukh", 72, std::vector<double>{68, 74, 80}, 65, 6, 88
    ));

    cohort.push_back(std::make_unique<STEMStudent>(
        "S003", "Rohan Patil", 55, std::vector<double>{45, 50, 42}, 40, 4, 60
    ));

    AIIntelligenceEngine analyzer;
    analyzer.processBatch(cohort);

    return 0;
}