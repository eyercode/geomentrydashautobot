#include <Geode/Geode.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/utils/cocos.hpp>
#include <Geode/binding/ButtonSprite.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/FLAlertLayer.hpp>
#include <Geode/binding/GJGameState.hpp>
#include <Geode/binding/SetupTriggerPopup.hpp>
#include <Geode/binding/SongInfoObject.hpp>
#include <Geode/binding/CCTextInputNode.hpp>
#include <Geode/binding/LoadingCircle.hpp>
#include <Geode/loader/SettingEvent.hpp>
#include <cocos2d.h>
#include <algorithm>
#include <random>
#include <cmath>
#include "MusicAnalyzer.hpp"
#include "LayoutGenerator.hpp"

using namespace geode::prelude;
using namespace cocos2d;

// Settings
static float g_beatSensitivity = 0.5f;
static float g_layoutVariety = 0.6f;
static std::string g_difficultyBias = "medium";

// Main mod class
class $modify(AIMusicLayoutEditorUI, EditorUI) {
private:
    CCMenuItem* m_aiLayoutButton = nullptr;
    CCLayer* m_aiLayoutInterface = nullptr;

public:
    bool init(LevelEditorLayer* editor) {
        if (!EditorUI::init(editor)) {
            return false;
        }

        // Add AI Layout button
        this->addAILayoutButton();

        // Listen for settings changes
        listenForSettingChanges("beat_sensitivity", [](const int& value) {
            g_beatSensitivity = static_cast<float>(value) / 100.0f;
        });
        listenForSettingChanges("layout_variety", [](const int& value) {
            g_layoutVariety = static_cast<float>(value) / 100.0f;
        });
        listenForSettingChanges("difficulty_bias", [](const std::string& value) {
            g_difficultyBias = value;
        });

        return true;
    }

    void addAILayoutButton() {
        auto winSize = CCDirector::get()->getWinSize();
        
        // Create button sprite
        auto label = CCLabelBMFont::create("AI Layout\nfrom Music", "bigFont.fnt");
        if (!label) {
            label = CCLabelBMFont::create("AI Layout", "goldFont.fnt");
        }
        if (!label) {
            label = CCLabelBMFont::create("AI Layout", "chatFont.fnt");
        }
        
        if (!label) {
            // Fallback to regular label if fonts don't exist
            label = CCLabelBMFont::create("AI Layout", "bigFont.fnt");
            if (!label) {
                label = CCLabelBMFont::create("AI", "bigFont.fnt");
            }
        }
        
        if (label) {
            label->setScale(0.5f);
        }
        
        auto buttonSprite = ButtonSprite::create(label);
        if (!buttonSprite) {
            buttonSprite = ButtonSprite::create("AI");
        }

        // Create menu item
        auto menuItem = CCMenuItemSpriteExtra::create(
            buttonSprite,
            this,
            menu_selector(AIMusicLayoutEditorUI::onAILayout)
        );
        
        // Position the button near the Song button
        auto songButton = getChildByIDRecursive("song-btn");
        if (songButton) {
            auto songPos = songButton->getPosition();
            menuItem->setPosition(songPos.x + 50, songPos.y);
        } else {
            // Fallback position
            menuItem->setPosition(winSize.width - 50, winSize.height - 50);
        }

        // Add to the menu
        auto menu = getChildByID("editor-ui-menu");
        if (!menu) {
            menu = CCMenu::create();
            menu->setID("ai-layout-menu");
            addChild(menu);
        }
        menu->addChild(menuItem);
        m_aiLayoutButton = menuItem;
    }

    void onAILayout(CCObject* sender) {
        // Create a custom popup layer for AI layout generation
        auto scene = CCDirector::sharedDirector()->getRunningScene();
        auto layer = scene->getChildByType<FLAlertLayer>(0);
        if (layer) {
            layer->keyBackClicked();
        }
        
        // Show loading circle while we prepare the interface
        auto loadingCircle = LoadingCircle::create();
        loadingCircle->setParentLayer(this);
        loadingCircle->setVisible(true);
        loadingCircle->show();
        
        // Schedule creation of the actual UI after a short delay
        this->scheduleOnce(schedule_selector(AIMusicLayoutEditorUI::createAILayoutInterface), 0.1f);
    }
    
    void createAILayoutInterface(float dt) {
        // Remove loading circle
        auto loadingCircle = this->getChildByType<LoadingCircle>(0);
        if (loadingCircle) {
            loadingCircle->fadeAndRemove();
        }
        
        // Create the AI Layout interface
        auto winSize = CCDirector::sharedDirector()->getWinSize();
        
        // Create a popup-like layer
        auto bg = CCScale9Sprite::create("GJ_square01.png");
        bg->setContentSize({400, 300});
        bg->setColor({50, 50, 50});
        bg->setOpacity(255);
        bg->setPosition(winSize.width / 2, winSize.height / 2);
        
        auto layer = CCLayer::create();
        layer->addChild(bg);
        
        // Title
        auto title = CCLabelBMFont::create("AI Layout Generator", "bigFont.fnt");
        title->setPosition(winSize.width / 2, winSize.height / 2 + 120);
        layer->addChild(title);
        
        // Description
        auto desc = CCLabelBMFont::create("Select music file to generate rhythm-synced layout", "chatFont.fnt");
        desc->setScale(0.7f);
        desc->setPosition(winSize.width / 2, winSize.height / 2 + 90);
        layer->addChild(desc);
        
        // File selection button
        auto fileBtnSpr = ButtonSprite::create("Select Music File");
        auto fileBtn = CCMenuItemSpriteExtra::create(
            fileBtnSpr,
            this,
            menu_selector(AIMusicLayoutEditorUI::onSelectMusicFile)
        );
        fileBtn->setPosition(0, 20);
        
        // Generate button
        auto genBtnSpr = ButtonSprite::create("Generate Layout");
        auto genBtn = CCMenuItemSpriteExtra::create(
            genBtnSpr,
            this,
            menu_selector(AIMusicLayoutEditorUI::onGenerateLayout)
        );
        genBtn->setPosition(0, -30);
        
        // Cancel button
        auto cancelBtnSpr = ButtonSprite::create("Cancel");
        auto cancelBtn = CCMenuItemSpriteExtra::create(
            cancelBtnSpr,
            this,
            menu_selector(AIMusicLayoutEditorUI::onCloseAILayoutInterface)
        );
        cancelBtn->setPosition(0, -80);
        
        auto menu = CCMenu::create();
        menu->addChild(fileBtn);
        menu->addChild(genBtn);
        menu->addChild(cancelBtn);
        menu->setPosition(winSize.width / 2, winSize.height / 2);
        layer->addChild(menu);
        
        // Add to scene
        auto director = CCDirector::sharedDirector();
        auto scene = director->getRunningScene();
        scene->addChild(layer, 100);
        m_aiLayoutInterface = layer;
    }
    
    void onSelectMusicFile(CCObject* sender) {
        // In a real implementation, this would open a file picker
        // For now, simulate with a dialog
        FLAlertLayer::create(
            "File Selection",
            "In a real implementation, this would open a native file picker\nfor MP3/WAV files compatible with Geometry Dash.",
            "OK"
        )->show();
    }
    
    void onGenerateLayout(CCObject* sender) {
        // Show processing indicator
        auto loadingCircle = LoadingCircle::create();
        loadingCircle->setParentLayer(m_aiLayoutInterface);
        loadingCircle->setPosition(ccp(0, -50));
        loadingCircle->setVisible(true);
        loadingCircle->show();
        
        // Process the layout generation after a short delay to show the loading indicator
        this->scheduleOnce(schedule_selector(AIMusicLayoutEditorUI::performLayoutGeneration), 0.5f);
    }
    
    void performLayoutGeneration(float dt) {
        // Remove loading circle
        auto loadingCircle = m_aiLayoutInterface->getChildByType<LoadingCircle>(0);
        if (loadingCircle) {
            loadingCircle->fadeAndRemove();
        }
        
        // Generate the layout using our system
        LayoutGenerator generator(this->m_editor);
        // Using a placeholder path since we can't actually load files in this demo
        generator.generateFromMusic("placeholder_path.mp3");
        
        // Close the interface
        onCloseAILayoutInterface(nullptr);
        
        // Show success message
        FLAlertLayer::create(
            "Success",
            "Rhythm-synced layout generated successfully!\n\nObjects have been placed according to the music analysis.",
            "OK"
        )->show();
    }
    
    void onCloseAILayoutInterface(CCObject* sender) {
        if (m_aiLayoutInterface) {
            m_aiLayoutInterface->runAction(CCFadeOut::create(0.5f));
            m_aiLayoutInterface->runAction(CCSequence::create(
                CCDelayTime::create(0.5f),
                CCCallFunc::create(m_aiLayoutInterface, callfunc_selector(CCLayer::removeFromParent)),
                NULL
            ));
            m_aiLayoutInterface = nullptr;
        }
    }
};

// Class to handle music analysis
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
    };

    AnalysisResult analyzeMusic(const std::string& musicPath) {
        AnalysisResult result;
        
        // Simulate music analysis
        // In a real implementation, this would:
        // 1. Load the audio file
        // 2. Perform FFT or other frequency analysis
        // 3. Detect beats, tempo, and energy levels
        
        // For now, simulate with random data
        result.bpm = 120.0f; // Default BPM
        
        // Generate simulated beat positions (every 0.5 seconds at 120 BPM)
        for (float t = 0; t < 60.0f; t += 0.5f) {
            if (rand() % 100 < (int)(g_beatSensitivity * 80)) { // Beat sensitivity
                result.beatPositions.push_back(t);
            }
        }
        
        // Create segments (representing different parts of the song)
        for (int i = 0; i < 10; i++) {
            float startTime = i * 6.0f;
            float endTime = (i + 1) * 6.0f;
            result.segments.push_back({startTime, endTime});
            
            // Random energy level per segment (0-10)
            result.energyPattern.push_back(rand() % 11);
        }
        
        return result;
    }
    
    // Extract features from audio data
    std::vector<float> extractFeatures(const std::vector<float>& audioData) {
        std::vector<float> features;
        
        // Simulate feature extraction
        // In reality, this would compute spectral features, MFCCs, etc.
        for (size_t i = 0; i < audioData.size(); i += 1000) {
            float sum = 0;
            int count = std::min(1000, (int)(audioData.size() - i));
            for (int j = 0; j < count; j++) {
                sum += std::abs(audioData[i + j]);
            }
            features.push_back(sum / count);
        }
        
        return features;
    }
    
    // Detect beats using simple onset detection
    std::vector<float> detectBeats(const std::vector<float>& features, float sampleRate = 44100.0f) {
        std::vector<float> beats;
        float threshold = g_beatSensitivity * 0.5f;
        
        for (size_t i = 1; i < features.size() - 1; i++) {
            // Local maxima detection
            if (features[i] > features[i-1] && 
                features[i] > features[i+1] && 
                features[i] > threshold) {
                
                float time = (float)i * 1000.0f / sampleRate; // Convert to milliseconds
                beats.push_back(time / 1000.0f); // Convert to seconds
            }
        }
        
        return beats;
    }
};

// Class to generate level layouts based on music analysis
class LayoutGenerator {
private:
    LevelEditorLayer* m_editor;
    MusicAnalyzer m_analyzer;
    
public:
    LayoutGenerator(LevelEditorLayer* editor) : m_editor(editor) {}
    
    void generateFromMusic(const std::string& musicPath) {
        // Analyze the music
        auto analysis = m_analyzer.analyzeMusic(musicPath);
        
        // Clear current level objects (optional)
        // clearCurrentObjects();
        
        // Generate layout based on analysis
        generateLayout(analysis);
    }
    
private:
    void generateLayout(const MusicAnalyzer::AnalysisResult& analysis) {
        float currentX = 0.0f;
        int currentMode = 0; // 0=Cube, 1=Ship, 2=Ball, 3=UFO, 4=Wave, 5=Robot, 6=Spider
        
        // Iterate through segments and generate appropriate content
        for (size_t i = 0; i < analysis.segments.size(); i++) {
            auto [startTime, endTime] = analysis.segments[i];
            int energy = analysis.energyPattern[i];
            
            // Change game mode based on layout variety setting
            if (rand() % 100 < (int)(g_layoutVariety * 100)) {
                currentMode = rand() % 7;
            }
            
            // Generate content for this segment
            generateSegmentContent(currentX, startTime, endTime, energy, currentMode);
            
            // Move to next X position
            currentX += 180.0f; // Standard spacing
        }
    }
    
    void generateSegmentContent(float startX, float startTime, float endTime, int energy, int mode) {
        float duration = endTime - startTime;
        int objectCount = std::max(1, (int)(duration * energy / 10.0f));
        
        // Adjust density based on difficulty bias
        if (g_difficultyBias == "hard") {
            objectCount = (int)(objectCount * 1.5f);
        } else if (g_difficultyBias == "easy") {
            objectCount = (int)(objectCount * 0.7f);
        }
        
        float spacing = 60.0f; // Base spacing
        float heightVariance = 30.0f;
        
        for (int i = 0; i < objectCount; i++) {
            float x = startX + i * spacing;
            float y = 100.0f + (rand() % (int)heightVariance) - heightVariance/2;
            
            // Place different objects based on mode and energy
            placeObjectAt(x, y, mode, energy, i);
        }
    }
    
    void placeObjectAt(float x, float y, int mode, int energy, int index) {
        // Determine object ID based on mode and energy
        int objectID = 1; // Default cube
        
        switch (mode) {
            case 0: // Cube
                objectID = (energy > 7) ? 12 : 1;
                break;
            case 1: // Ship
                objectID = (energy > 5) ? 15 : 13;
                break;
            case 2: // Ball
                objectID = 45;
                break;
            case 3: // UFO
                objectID = 31;
                break;
            case 4: // Wave
                objectID = 101;
                break;
            case 5: // Robot
                objectID = 132;
                break;
            case 6: // Spider
                objectID = 134;
                break;
        }
        
        // Add special objects based on index pattern
        if (index % 5 == 0) {
            // Every 5th object could be a special trigger
            if (rand() % 2 == 0) {
                objectID = 10; // Portal
            } else {
                objectID = 11; // Yellow pad
            }
        }
        
        // Create and place the object
        auto obj = GameObject::createWithKey(objectID);
        if (obj) {
            obj->setPosition({x, y});
            m_editor->m_objects->addObject(obj);
            m_editor->m_effectManager->updateObjectSection(obj);
        }
    }
    
    void clearCurrentObjects() {
        // Clear all objects except essential ones
        if (m_editor && m_editor->m_objects) {
            m_editor->m_objects->removeAllObjects();
        }
    }
};

// Hook to handle the AI layout generation
$execute {
    srand(static_cast<unsigned>(time(nullptr)));
}