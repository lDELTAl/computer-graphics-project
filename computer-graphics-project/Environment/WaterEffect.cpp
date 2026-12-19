#include "WaterEffect.h"
#include <cmath>
#include <cstdio>

static const float WE_PI = 3.14159265f;

WaterEffect::WaterEffect()
    : domeRadius(95.0f), surfaceHeight(28.0f), fogDensity(0.011f),
    fogEnabled(true), particlesEnabled(true), moodMode(1),
    initialized(false), surfaceTextureLoaded(false), animTime(0.0f)
{
    SetMood(1);
    InitParticles();
}

WaterEffect::WaterEffect(float radius, float surfHeight)
    : domeRadius(radius), surfaceHeight(surfHeight), fogDensity(0.011f),
    fogEnabled(true), particlesEnabled(true), moodMode(1),
    initialized(false), surfaceTextureLoaded(false), animTime(0.0f)
{
    SetMood(1);
    InitParticles();
}

void WaterEffect::Init()
{
    SetMood(moodMode);
    InitParticles();
    if (!surfaceTextureLoaded) {
        FILE* f = fopen("textures/water_1000.bmp", "rb");
        if (f != NULL) {
            fclose(f);
            surfaceTexture.Load((char*)"textures/water_1000.bmp");
        }
        else {
            surfaceTexture.BuildColorTexture(40, 150, 190);
        }
        surfaceTextureLoaded = true;
    }
    ApplyFog();
    initialized = true;
}

void WaterEffect::SetMood(int mode)
{
    if (mode < 0) mode = 0;
    if (mode > 2) mode = 2;
    moodMode = mode;

    if (mode == 0) {
        // مياه ضحلة مشرقة
        fogColor[0] = 0.06f; fogColor[1] = 0.34f; fogColor[2] = 0.50f; fogColor[3] = 1.0f;
        fogDensity = 0.008f;
        domeTopColor[0] = 0.24f; domeTopColor[1] = 0.82f; domeTopColor[2] = 0.92f;
        domeMidColor[0] = 0.08f; domeMidColor[1] = 0.46f; domeMidColor[2] = 0.68f;
        domeBottomColor[0] = 0.04f; domeBottomColor[1] = 0.22f; domeBottomColor[2] = 0.38f;
    }
    else if (mode == 2) {
        // أعماق ضبابية داكنة
        fogColor[0] = 0.02f; fogColor[1] = 0.12f; fogColor[2] = 0.24f; fogColor[3] = 1.0f;
        fogDensity = 0.020f;
        domeTopColor[0] = 0.08f; domeTopColor[1] = 0.38f; domeTopColor[2] = 0.52f;
        domeMidColor[0] = 0.03f; domeMidColor[1] = 0.19f; domeMidColor[2] = 0.34f;
        domeBottomColor[0] = 0.01f; domeBottomColor[1] = 0.08f; domeBottomColor[2] = 0.18f;
    }
    else {
        // الوضع الافتراضي المتوازن
        fogColor[0] = 0.04f; fogColor[1] = 0.24f; fogColor[2] = 0.40f; fogColor[3] = 1.0f;
        fogDensity = 0.011f;
        domeTopColor[0] = 0.18f; domeTopColor[1] = 0.72f; domeTopColor[2] = 0.85f;
        domeMidColor[0] = 0.06f; domeMidColor[1] = 0.38f; domeMidColor[2] = 0.60f;
        domeBottomColor[0] = 0.03f; domeBottomColor[1] = 0.16f; domeBottomColor[2] = 0.30f;
    }
}

void WaterEffect::InitParticles()
{
    particles.clear();
    const int count = 90;
    particles.reserve(count);

    for (int i = 0; i < count; i++) {
        WaterParticle p;
        float fi = (float)i;
        p.x = -76.0f + 152.0f * fmodf(fi * 0.754877f, 1.0f);
        p.y = 0.8f + (surfaceHeight - 2.6f) * fmodf(fi * 0.569840f, 1.0f);
        p.z = -76.0f + 152.0f * fmodf(fi * 0.430159f, 1.0f);
        p.speedX = 0.25f + 0.35f * sinf(fi * 2.1f);
        p.speedY = 0.08f + 0.12f * cosf(fi * 1.7f);
        p.speedZ = 0.15f + 0.25f * sinf(fi * 1.3f + 0.8f);
        p.phase = fi * 0.83f;
        particles.push_back(p);
    }
}

void WaterEffect::ApplyFog()
{
    if (fogEnabled) {
        glEnable(GL_FOG);
        glFogi(GL_FOG_MODE, GL_EXP2);
        glFogfv(GL_FOG_COLOR, fogColor);
        glFogf(GL_FOG_DENSITY, fogDensity);
        glHint(GL_FOG_HINT, GL_NICEST);
        glClearColor(fogColor[0], fogColor[1], fogColor[2], 1.0f);
    }
    else {
        glDisable(GL_FOG);
    }
}

void WaterEffect::SetFogEnabled(bool enabled)
{
    fogEnabled = enabled;
    ApplyFog();
}

bool WaterEffect::IsFogEnabled() const
{
    return fogEnabled;
}

void WaterEffect::SetFogDensity(float density)
{
    if (density < 0.001f) density = 0.001f;
    if (density > 0.08f) density = 0.08f;
    fogDensity = density;
    ApplyFog();
}

void WaterEffect::OnInteraction()
{
    SetMood((moodMode + 1) % 3);
    ApplyFog();
}

void WaterEffect::Update(float deltaTime)
{
    if (deltaTime <= 0.0f) return;
    if (deltaTime > 0.1f) deltaTime = 0.1f;

    animTime += deltaTime;
    float maxY = surfaceHeight - 1.6f;

    for (size_t i = 0; i < particles.size(); i++) {
        WaterParticle& p = particles[i];
        p.x += p.speedX * deltaTime;
        p.y += (p.speedY + 0.08f * sinf(animTime * 0.9f + p.phase)) * deltaTime;
        p.z += p.speedZ * deltaTime;

        if (p.x > 76.0f) p.x = -76.0f;
        if (p.x < -76.0f) p.x = 76.0f;
        if (p.z > 76.0f) p.z = -76.0f;
        if (p.z < -76.0f) p.z = 76.0f;
        if (p.y > maxY) p.y = 0.8f;
        if (p.y < 0.8f) p.y = maxY;
    }
}

void WaterEffect::DrawDome()
{
    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_DEPTH_BUFFER_BIT |
        GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);

    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);

    const int stacks = 12;
    const int slices = 24;
    const float phiMin = -0.22f; // يمتد أسفل الأفق قليلاً لتجنب أي فراغ عند الحواف
    const float phiMax = WE_PI * 0.5f;

    glBegin(GL_QUADS);
    for (int i = 0; i < stacks; i++) {
        float t0 = (float)i / stacks;
        float t1 = (float)(i + 1) / stacks;
        float phi0 = phiMin + (phiMax - phiMin) * t0;
        float phi1 = phiMin + (phiMax - phiMin) * t1;

        float c0[3], c1[3];
        for (int ch = 0; ch < 3; ch++) {
            if (t0 < 0.45f) {
                float u = t0 / 0.45f;
                c0[ch] = domeBottomColor[ch] + (domeMidColor[ch] - domeBottomColor[ch]) * u;
            }
            else {
                float u = (t0 - 0.45f) / 0.55f;
                c0[ch] = domeMidColor[ch] + (domeTopColor[ch] - domeMidColor[ch]) * u;
            }

            if (t1 < 0.45f) {
                float u = t1 / 0.45f;
                c1[ch] = domeBottomColor[ch] + (domeMidColor[ch] - domeBottomColor[ch]) * u;
            }
            else {
                float u = (t1 - 0.45f) / 0.55f;
                c1[ch] = domeMidColor[ch] + (domeTopColor[ch] - domeMidColor[ch]) * u;
            }
        }

        for (int j = 0; j < slices; j++) {
            float th0 = (2.0f * WE_PI) * ((float)j / slices);
            float th1 = (2.0f * WE_PI) * ((float)(j + 1) / slices);

            // التفاف الأوجه للداخل لأن الكاميرا داخل القبة المائية
            glColor3f(c0[0], c0[1], c0[2]);
            glVertex3f(domeRadius * cosf(phi0) * cosf(th0), domeRadius * sinf(phi0), domeRadius * cosf(phi0) * sinf(th0));
            glVertex3f(domeRadius * cosf(phi0) * cosf(th1), domeRadius * sinf(phi0), domeRadius * cosf(phi0) * sinf(th1));

            glColor3f(c1[0], c1[1], c1[2]);
            glVertex3f(domeRadius * cosf(phi1) * cosf(th1), domeRadius * sinf(phi1), domeRadius * cosf(phi1) * sinf(th1));
            glVertex3f(domeRadius * cosf(phi1) * cosf(th0), domeRadius * sinf(phi1), domeRadius * cosf(phi1) * sinf(th0));
        }
    }
    glEnd();

    glPopAttrib();
}

void WaterEffect::DrawWaterSurface()
{
    glDisable(GL_LIGHTING);
    surfaceTexture.Use();
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    const float extent = 96.0f;
    const float step = 16.0f;

    glBegin(GL_QUADS);
    for (float x = -extent; x < extent; x += step) {
        for (float z = -extent; z < extent; z += step) {
            float xs[4] = { x, x + step, x + step, x };
            float zs[4] = { z, z, z + step, z + step };

            // التفاف عكس عقارب الساعة من الأسفل حتى يواجه السطح الكاميرا تحت الماء
            for (int k = 0; k < 4; k++) {
                float px = xs[k];
                float pz = zs[k];
                float wave = 0.55f * sinf(px * 0.11f + animTime * 1.15f) * cosf(pz * 0.09f + animTime * 0.90f)
                    + 0.30f * sinf((px + pz) * 0.07f - animTime * 0.80f);
                float crest = 0.5f + 0.5f * (wave / 0.85f);
                if (crest < 0.0f) crest = 0.0f;
                if (crest > 1.0f) crest = 1.0f;

                float r = domeTopColor[0] + 0.25f * crest;
                float g = domeTopColor[1] + 0.18f * crest;
                float b = domeTopColor[2] + 0.12f * crest;
                if (r > 1.0f) r = 1.0f;
                if (g > 1.0f) g = 1.0f;
                if (b > 1.0f) b = 1.0f;

                glColor4f(r, g, b, 0.42f + 0.18f * crest);
                glTexCoord2f(px / 32.0f, pz / 32.0f);
                glVertex3f(px, surfaceHeight + wave, pz);
            }
        }
    }
    glEnd();
    glDisable(GL_TEXTURE_2D);
}

void WaterEffect::DrawParticles()
{
    if (!particlesEnabled) return;

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_POINT_SMOOTH);
    glPointSize(2.5f);
    glDepthMask(GL_FALSE);

    glBegin(GL_POINTS);
    for (size_t i = 0; i < particles.size(); i++) {
        const WaterParticle& p = particles[i];
        float alpha = 0.25f + 0.20f * sinf(animTime * 1.4f + p.phase);
        glColor4f(0.75f, 0.95f, 1.00f, alpha);
        glVertex3f(p.x, p.y, p.z);
    }
    glEnd();
}

void WaterEffect::Draw()
{
    if (!visible) return;
    if (!initialized) Init();

    // نطبّق الضباب خارج glPushAttrib حتى يبقى مفعّلاً لباقي المشهد
    ApplyFog();

    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_DEPTH_BUFFER_BIT |
        GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT | GL_POINT_BIT);
    glPushMatrix();

    glTranslatef(position[0], position[1], position[2]);
    glRotatef(rotation[0], 1.0f, 0.0f, 0.0f);
    glRotatef(rotation[1], 0.0f, 1.0f, 0.0f);
    glRotatef(rotation[2], 0.0f, 0.0f, 1.0f);
    glScalef(scale[0], scale[1], scale[2]);

    DrawDome();
    DrawWaterSurface();
    DrawParticles();

    glPopMatrix();
    glPopAttrib();
}
