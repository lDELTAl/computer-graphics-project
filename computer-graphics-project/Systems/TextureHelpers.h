#pragma once

#include "../gltexture.h"
#include <cstdio>
#include <string>

namespace TextureHelpers
{
    inline void LoadOrBuildColor(GLTexture& texture, const char* path,
        unsigned char fallbackR, unsigned char fallbackG, unsigned char fallbackB)
    {
        GLint previousBinding = 0;
        const GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);
        glGetIntegerv(GL_TEXTURE_BINDING_2D, &previousBinding);

        std::FILE* file = std::fopen(path, "rb");
        if (file != nullptr) {
            std::fclose(file);
            std::string mutablePath(path);
            texture.Load(&mutablePath[0]);
        }
        else {
            texture.BuildColorTexture(fallbackR, fallbackG, fallbackB);
        }

        glBindTexture(GL_TEXTURE_2D, texture.texture[0]);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glBindTexture(GL_TEXTURE_2D, (GLuint)previousBinding);
        if (textureWasEnabled) glEnable(GL_TEXTURE_2D);
        else glDisable(GL_TEXTURE_2D);
    }

    inline void UseRepeat(GLTexture& texture)
    {
        texture.Use();
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    }

    inline void Vertex(float u, float v, float x, float y, float z)
    {
        glTexCoord2f(u, v);
        glVertex3f(x, y, z);
    }

    inline void DrawTexturedBox(float cx, float cy, float cz,
        float sx, float sy, float sz, float repeatScale = 1.0f)
    {
        const float hx = sx * 0.5f;
        const float hy = sy * 0.5f;
        const float hz = sz * 0.5f;
        const float uX = sx * repeatScale;
        const float uZ = sz * repeatScale;
        const float vY = sy * repeatScale;

        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        Vertex(0.0f, 0.0f, cx - hx, cy - hy, cz + hz);
        Vertex(uX, 0.0f, cx + hx, cy - hy, cz + hz);
        Vertex(uX, vY, cx + hx, cy + hy, cz + hz);
        Vertex(0.0f, vY, cx - hx, cy + hy, cz + hz);

        glNormal3f(0.0f, 0.0f, -1.0f);
        Vertex(0.0f, 0.0f, cx + hx, cy - hy, cz - hz);
        Vertex(uX, 0.0f, cx - hx, cy - hy, cz - hz);
        Vertex(uX, vY, cx - hx, cy + hy, cz - hz);
        Vertex(0.0f, vY, cx + hx, cy + hy, cz - hz);

        glNormal3f(1.0f, 0.0f, 0.0f);
        Vertex(0.0f, 0.0f, cx + hx, cy - hy, cz + hz);
        Vertex(uZ, 0.0f, cx + hx, cy - hy, cz - hz);
        Vertex(uZ, vY, cx + hx, cy + hy, cz - hz);
        Vertex(0.0f, vY, cx + hx, cy + hy, cz + hz);

        glNormal3f(-1.0f, 0.0f, 0.0f);
        Vertex(0.0f, 0.0f, cx - hx, cy - hy, cz - hz);
        Vertex(uZ, 0.0f, cx - hx, cy - hy, cz + hz);
        Vertex(uZ, vY, cx - hx, cy + hy, cz + hz);
        Vertex(0.0f, vY, cx - hx, cy + hy, cz - hz);

        glNormal3f(0.0f, 1.0f, 0.0f);
        Vertex(0.0f, 0.0f, cx - hx, cy + hy, cz + hz);
        Vertex(uX, 0.0f, cx + hx, cy + hy, cz + hz);
        Vertex(uX, uZ, cx + hx, cy + hy, cz - hz);
        Vertex(0.0f, uZ, cx - hx, cy + hy, cz - hz);

        glNormal3f(0.0f, -1.0f, 0.0f);
        Vertex(0.0f, 0.0f, cx - hx, cy - hy, cz - hz);
        Vertex(uX, 0.0f, cx + hx, cy - hy, cz - hz);
        Vertex(uX, uZ, cx + hx, cy - hy, cz + hz);
        Vertex(0.0f, uZ, cx - hx, cy - hy, cz + hz);
        glEnd();
    }
}
