/**
* Author: Joseph Jiminian
* Assignment: Seven Star Rising (CS3113 final project)
* Date due: 12/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#ifndef CUTSCENE_H
#define CUTSCENE_H

#include "Scene.h"

struct DialogueLine
{
    const char *speaker;
    const char *portrait; // a 38x38 Ninja Adventure faceset
    const char *text;
};

// A character standing on the cutscene stage. Bobs while it's talking.
struct StageActor
{
    const char *name;     // matches DialogueLine::speaker
    const char *texture;  // a 4x7 character sheet
    Vector2     position; // screen position of the sprite's centre
    Direction   facing;
};

struct CutsceneConfig
{
    const char *backdropTileset; // the area's tile strip; one tile fills the stage
    int         backdropColumns;
    int         backdropTile;    // 0-based index into the strip

    std::vector<StageActor>   actors;
    std::vector<DialogueLine> lines;

    SceneID nextScene;
};

// A story scene: characters on a stage and a dialogue box with portraits.
// ENTER finishes the current line or moves to the next; TAB skips the scene.
class Cutscene : public Scene
{
private:
    CutsceneConfig mConfig;

    Texture2D                        mBackdrop  = {};
    Texture2D                        mDialogBox = {};
    Font                             mFont      = {};
    std::vector<Texture2D>           mActorTextures;
    std::map<std::string, Texture2D> mPortraits;

    size_t                   mLineIndex  = 0;
    float                    mCharsShown = 0.0f;
    int                      mLineLength = 0;
    std::vector<std::string> mWrappedLine;
    float                    mTime       = 0.0f;

    void startLine(size_t index);
    bool isLineFinished() const { return (int) mCharsShown >= mLineLength; }
    std::vector<std::string> wrapText(const std::string &text) const;
    float measureRow(const std::string &row) const;
    void  drawRow(const std::string &row, Vector2 position, Color colour) const;
    void renderStage();
    void renderDialogueBox();

public:
    static constexpr float BOX_SCALE        = 4.0f,  // the pack's dialog box is 300x58
                           BOX_X            = 40.0f,
                           BOX_Y            = 468.0f,
                           FONT_SIZE        = 32.0f, // the pack font is crisp at multiples of 8
                           LETTER_SPACING   = 2.0f,
                           WORD_GAP         = 12.0f, // the font's own space is ~1 px wide
                           LINE_HEIGHT      = 38.0f,
                           TEXT_WIDTH       = 944.0f,
                           CHARS_PER_SECOND = 40.0f,
                           ACTOR_SIZE       = 112.0f,
                           TILE_SIZE        = 48.0f,
                           TALK_BOB_HEIGHT  = 6.0f,
                           BLINK_RATE       = 2.0f;

    Cutscene(CutsceneConfig config, const char *bgHexCode);
    ~Cutscene();

    void initialise() override;
    void processInput() override;
    void update(float deltaTime) override;
    void render() override;
    void renderUI() override;
    void shutdown() override;
};

#endif // CUTSCENE_H
