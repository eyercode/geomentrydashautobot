#pragma once
#include <vector>
#include <string>
#include <utility>

class MusicAnalyzer {
private:
    std::vector<float> m_audioData;
    std::vector<float> m_beatPositions;
    std::vector<int> m_energyLevels;
    
public:
    struct AnalysisResult {
        std::vector<float> beatPositions;
        std::vector<std::pair<float, float>> segments; // {startTime, endTime}
        std::vector<int> energyPattern;
        float bpm;
        float duration;
    };

    AnalysisResult analyzeMusic(const std::string& musicPath);
    std::vector<float> extractFeatures(const std::vector<float>& audioData);
    std::vector<float> detectBeats(const std::vector<float>& features, float sampleRate = 44100.0f);
};