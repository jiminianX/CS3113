/**
* Author: Joseph Jiminian
* Assignment: CS3113 final project
* Date due: 12/7/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Cutscene.h"
#include "Audio.h"

// Where things sit inside the pack's 300x58 dialog box, in its own pixels.
static constexpr Vector2 NAME_OFFSET     = {   6.0f,  1.0f };
static constexpr Vector2 PORTRAIT_OFFSET = {   6.0f, 14.0f };
static constexpr Vector2 TEXT_OFFSET     = {  54.0f, 16.0f };
static constexpr Vector2 ARROW_OFFSET    = { 286.0f, 46.0f };
static constexpr float   PORTRAIT_SIZE   = 38.0f;

static const Color TEXT_COLOUR = { 43, 43, 58, 255 };

Cutscene::Cutscene(CutsceneConfig config, const char *bgHexCode)
    : Scene{ { SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f }, bgHexCode },
      mConfig{ config }
{}

Cutscene::~Cutscene() { shutdown(); }

void Cutscene::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
    mGameState.hero        = nullptr;
    mGameState.map         = nullptr;
    mTime                  = 0.0f;

    mBackdrop  = LoadTexture(mConfig.backdropTileset);
    mDialogBox = LoadTexture("assets/sprites/dialog_box.png");

    for (const StageActor &actor : mConfig.actors)
        mActorTextures.push_back(LoadTexture(actor.texture));

    // Each face is loaded once, however many lines use it (id 0 = not loaded yet).
    for (const DialogueLine &line : mConfig.lines)
        if (mPortraits[line.portrait].id == 0)
            mPortraits[line.portrait] = LoadTexture(line.portrait);

    startLine(0);
}

void Cutscene::startLine(size_t index)
{
    mLineIndex   = index;
    mCharsShown  = 0.0f;
    mWrappedLine = wrapText(mConfig.lines[index].text);

    mLineLength = 0;
    for (const std::string &row : mWrappedLine) mLineLength += (int) row.size();
}

// Splits a line of dialogue into rows that fit inside the box.
std::vector<std::string> Cutscene::wrapText(const std::string &text) const
{
    std::vector<std::string> rows;
    std::string row, word;

    for (size_t i = 0; i <= text.size(); i++)
    {
        bool isEnd = i == text.size();
        if (!isEnd && text[i] != ' ')
        {
            word += text[i];
            continue;
        }

        std::string candidate = row == "" ? word : row + " " + word;
        if (MeasureText(candidate.c_str(), FONT_SIZE) <= TEXT_WIDTH) row = candidate;
        else
        {
            rows.push_back(row);
            row = word;
        }
        word.clear();
    }

    if (row != "") rows.push_back(row);
    return rows;
}

// A point inside the dialog box, given in the box image's own pixels.
static Vector2 boxPoint(Vector2 offset)
{
    return { Cutscene::BOX_X + offset.x * Cutscene::BOX_SCALE,
             Cutscene::BOX_Y + offset.y * Cutscene::BOX_SCALE };
}

void Cutscene::processInput()
{
    if (IsKeyPressed(KEY_TAB))
    {
        mGameState.nextSceneID = mConfig.nextScene;
        return;
    }

    if (!IsKeyPressed(KEY_ENTER) && !IsKeyPressed(KEY_SPACE)) return;

    // First press finishes the line; the next one moves on.
    if (!isLineFinished()) mCharsShown = (float) mLineLength;
    else if (mLineIndex + 1 < mConfig.lines.size())
    {
        startLine(mLineIndex + 1);
        playSound(SFX_TEXT);
    }
    else mGameState.nextSceneID = mConfig.nextScene;
}

void Cutscene::update(float deltaTime)
{
    mTime += deltaTime;

    if (!isLineFinished()) mCharsShown += CHARS_PER_SECOND * deltaTime;
}

void Cutscene::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));
}

// The area's ground tile across the screen, darkened, with the characters on it.
void Cutscene::renderStage()
{
    Rectangle tileArea = { mConfig.backdropTile * (float) mBackdrop.width / mConfig.backdropColumns,
                           0.0f,
                           (float) mBackdrop.width / mConfig.backdropColumns,
                           (float) mBackdrop.height };

    for (float y = 0.0f; y < SCREEN_HEIGHT; y += TILE_SIZE)
        for (float x = 0.0f; x < SCREEN_WIDTH; x += TILE_SIZE)
            DrawTexturePro(mBackdrop, tileArea, { x, y, TILE_SIZE, TILE_SIZE },
                           { 0.0f, 0.0f }, 0.0f, WHITE);

    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.45f));

    const char *speaker = mConfig.lines[mLineIndex].speaker;

    for (size_t i = 0; i < mConfig.actors.size(); i++)
    {
        const StageActor &actor   = mConfig.actors[i];
        Texture2D        &texture = mActorTextures[i];

        bool  isTalking = std::string(actor.name) == speaker;
        float bob       = isTalking ? TALK_BOB_HEIGHT * fabs(sin(mTime * 8.0f)) : 0.0f;
        float size      = actor.size > 0.0f ? actor.size : ACTOR_SIZE;

        Rectangle frame = getUVRectangle(&texture, actor.facing, actor.rows, actor.columns);
        float     width = size * fabs(frame.width) / fabs(frame.height);

        DrawTexturePro(texture, frame,
                       { actor.position.x, actor.position.y - bob, width, size },
                       { width / 2.0f, size / 2.0f }, 0.0f,
                       isTalking ? WHITE : LIGHTGRAY);
    }
}

void Cutscene::renderDialogueBox()
{
    const DialogueLine &line = mConfig.lines[mLineIndex];

    DrawTexturePro(mDialogBox,
                   { 0.0f, 0.0f, (float) mDialogBox.width, (float) mDialogBox.height },
                   { BOX_X, BOX_Y, mDialogBox.width * BOX_SCALE, mDialogBox.height * BOX_SCALE },
                   { 0.0f, 0.0f }, 0.0f, WHITE);

    // Speaker's name on the tab, portrait in the slot.
    Vector2 nameAt = boxPoint(NAME_OFFSET);
    DrawText(line.speaker, (int) nameAt.x, (int) nameAt.y, FONT_SIZE, RAYWHITE);

    Texture2D &portrait   = mPortraits[line.portrait];
    Vector2    portraitAt = boxPoint(PORTRAIT_OFFSET);
    DrawTexturePro(portrait, { 0.0f, 0.0f, (float) portrait.width, (float) portrait.height },
                   { portraitAt.x, portraitAt.y, PORTRAIT_SIZE * BOX_SCALE, PORTRAIT_SIZE * BOX_SCALE },
                   { 0.0f, 0.0f }, 0.0f, WHITE);

    // Typewriter text: only the first mCharsShown characters are drawn.
    Vector2 textAt    = boxPoint(TEXT_OFFSET);
    int     charsLeft = (int) mCharsShown;

    for (size_t i = 0; i < mWrappedLine.size() && charsLeft > 0; i++)
    {
        std::string visible = mWrappedLine[i].substr(0, charsLeft);
        DrawText(visible.c_str(), (int) textAt.x, (int) (textAt.y + i * LINE_HEIGHT),
                 FONT_SIZE, TEXT_COLOUR);
        charsLeft -= (int) mWrappedLine[i].size();
    }

    // Blinking arrow once the line is done.
    if (isLineFinished() && (int) (mTime * BLINK_RATE * 2.0f) % 2 == 0)
    {
        Vector2 arrow = boxPoint(ARROW_OFFSET);
        DrawText(">", (int) arrow.x - 16, (int) arrow.y - 14, FONT_SIZE, TEXT_COLOUR);
    }
}

void Cutscene::renderUI()
{
    renderStage();
    renderDialogueBox();

    DrawText("ENTER: next    TAB: skip", SCREEN_WIDTH - 250, 20, 18, Fade(RAYWHITE, 0.7f));
}

void Cutscene::shutdown()
{
    UnloadTexture(mBackdrop);
    mBackdrop = {};
    UnloadTexture(mDialogBox);
    mDialogBox = {};

    for (Texture2D &texture : mActorTextures) UnloadTexture(texture);
    mActorTextures.clear();

    for (std::pair<const std::string, Texture2D> &entry : mPortraits) UnloadTexture(entry.second);
    mPortraits.clear();
}
