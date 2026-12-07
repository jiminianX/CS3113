/**
* Author: Joseph Jiminian
* Assignment: CS3113 final project
* Date due: 12/7/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#ifndef SHADER_PROGRAM_H
#define SHADER_PROGRAM_H

#include "cs3113.h"

class ShaderProgram
{
private:
    Shader mShader;
    bool   mIsLoaded;

public:
    static constexpr int NOT_LOADED = -1;

    ShaderProgram();
    ~ShaderProgram();

    bool load(const std::string &vertexPath, const std::string &fragmentPath);
    void unload();

    void begin();
    void end();

    void setVector2(const std::string &name, const Vector2 &value);
    void setFloat(const std::string &name, float value);
    void setInt(const std::string &name, int value);

    Shader &getShader()     { return mShader;   }
    bool    isLoaded() const { return mIsLoaded; }
};

#endif // SHADER_PROGRAM_H
