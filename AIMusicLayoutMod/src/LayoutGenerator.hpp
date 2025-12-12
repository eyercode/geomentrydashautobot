#pragma once
#include "MusicAnalyzer.hpp"
#include <Geode/Geode.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>

using namespace geode::prelude;

class LayoutGenerator {
private:
    LevelEditorLayer* m_editor;
    MusicAnalyzer m_analyzer;
    
public:
    LayoutGenerator(LevelEditorLayer* editor);
    void generateFromMusic(const std::string& musicPath);

private:
    void generateLayout(const MusicAnalyzer::AnalysisResult& analysis);
    void generateSegmentContent(float startX, float startTime, float endTime, int energy, int mode);
    void placeObjectAt(float x, float y, int mode, int energy, int index);
    void clearCurrentObjects();
};