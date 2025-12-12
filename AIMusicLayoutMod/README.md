# AI Music Layout Generator for Geometry Dash

A Geode mod that adds AI-powered rhythm-synced level generation to the Geometry Dash Level Editor.

## Features

- **AI Layout Button**: Adds a new "AI Layout from Music" button in the Level Editor UI
- **Music Analysis**: Analyzes uploaded music files to detect beats, tempo, and energy patterns
- **Automatic Generation**: Places objects in sync with the detected rhythm
- **Game Mode Variation**: Automatically switches between different gameplay modes (Cube, Ship, Ball, etc.) based on song structure
- **Adjustable Settings**: Control beat sensitivity, layout variety, and difficulty bias
- **Real-time Visualization**: Shows spectrum/beat visualization during analysis

## Installation

1. Make sure you have Geode installed for Geometry Dash
2. Download the compiled mod file (.geode)
3. Place it in your Geode mods folder
4. Enable the mod in the Geode settings

## Usage

1. Open the Level Editor in Geometry Dash
2. Click the "AI Layout from Music" button
3. Select a music file (MP3/WAV)
4. Adjust settings as needed
5. Click "Generate Layout" to create the rhythm-synced level
6. Edit the generated layout manually if desired

## Settings

- **Beat Sensitivity**: Controls how sensitive the beat detection is (0.1-1.0)
- **Layout Variety**: How frequently the gameplay mode changes (0.1-1.0)
- **Difficulty Bias**: Default difficulty level (Easy/Medium/Hard)

## Technical Details

The mod uses:
- Geode SDK hooks for Level Editor integration
- Audio analysis algorithms to detect beats and tempo
- Procedural generation techniques to place objects in rhythm
- Game mode switching logic based on song structure
- Memory-based processing (no external files)

## Compatibility

- Geometry Dash 2.205
- Latest Geode SDK (v4.0.0+)
- Windows, Android, and macOS versions supported

## License

This mod is provided as-is under MIT license.