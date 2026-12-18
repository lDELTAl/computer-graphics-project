#include "Bubble.h"
#include <cmath>

Bubble::Bubble()
    : bubbleCount(36), spreadRadius(32.0f), riseHeight(22.0f),
    minRadius(0.08f), maxRadius(0.28f), baseAlpha(0.48f),
    quadric(nullptr), initialized(false), animTime(0.0f), burstTimer(0.0f)
{
    InitParticles();
}

Bubble::Bubble(float px, float py, float pz, int count, float spread, float height,
    float minR, float maxR)
    : bubbleCount(count), spreadRadius(spread), riseHeight(height),
    minRadius(minR), maxRadius(maxR), baseAlpha(0.48f),
    quadric(nullptr), initialized(false), animTime(0.0f), burstTimer(0.0f)
{
    SetPosition(px, py, pz);
    InitParticles();
}

Bubble::Bubble(const Bubble& other)
    : Object3D(other),
    bubbleCount(other.bubbleCount), spreadRadius(other.spreadRadius),
    riseHeight(other.riseHeight), minRadius(other.minRadius),
    maxRadius(other.maxRadius), baseAlpha(other.baseAlpha),
    bubbles(other.bubbles), quadric(nullptr), initialized(other.initialized),
    animTime(other.animTime), burstTimer(other.burstTimer)
{
}

Bubble& Bubble::operator=(const Bubble& other)
{
    if (this != &other) {
        Object3D::operator=(other);
        bubbleCount = other.bubbleCount;
        spreadRadius = other.spreadRadius;
        riseHeight = other.riseHeight;
        minRadius = other.minRadius;
        maxRadius = other.maxRadius;
        baseAlpha = other.baseAlpha;
        bubbles = other.bubbles;
        initialized = other.initialized;
        animTime = other.animTime;
        burstTimer = other.burstTimer;
    }
    return *this;
}

Bubble::~Bubble()
{
    if (quadric != nullptr) {
        gluDeleteQuadric(quadric);
        quadric = nullptr;
    }
}

void Bubble::EnsureQuadric()
{
    if (quadric == nullptr) {
        quadric = gluNewQuadric();
        if (quadric != nullptr) {
            gluQuadricNormals(quadric, GLU_SMOOTH);
        }
    }
}

void Bubble::Init()
{
    if (bubbleCount < 1) bubbleCount = 1;
    if (riseHeight < 1.0f) riseHeight = 1.0f;
    EnsureQuadric();
    InitParticles();
    initialized = true;
}

void Bubble::InitParticles()
{
    bubbles.clear();
    if (bubbleCount < 1) return;
    bubbles.reserve((size_t)bubbleCount);

    for (int i = 0; i < bubbleCount; i++) {
        BubbleParticle b;
        float fi = (float)i;
        float angle = fi * 2.399963f;
        float distFactor = sqrtf((fi + 0.5f) / (float)bubbleCount);
        float dist = (bubbleCount == 1) ? 0.0f : (spreadRadius * distFactor);

        b.xOffset = dist * cosf(angle);
        b.zOffset = dist * sinf(angle);
        b.y = riseHeight * fmodf(fi * 0.6180339f, 1.0f);
        b.radius = minRadius + (maxRadius - minRadius) * (0.5f + 0.5f * sinf(fi * 3.1f));
        b.speed = 0.70f + 0.90f * (0.5f + 0.5f * cosf(fi * 2.3f));
        b.swayAmp = (bubbleCount == 1) ? 0.14f : (0.12f + 0.25f * (0.5f + 0.5f * sinf(fi * 1.9f)));
        b.swayFreq = 1.40f + 1.10f * (0.5f + 0.5f * cosf(fi * 1.3f));
        b.swayPhase = fi * 0.95f;
        b.wobblePhase = fi * 2.10f;
        bubbles.push_back(b);
    }
}

void Bubble::SetAlpha(float alpha)
{
    if (alpha < 0.05f) alpha = 0.05f;
    if (alpha > 0.95f) alpha = 0.95f;
    baseAlpha = alpha;
}

void Bubble::OnInteraction()
{
    burstTimer = 2.5f;
}

void Bubble::Update(float deltaTime)
{
    if (deltaTime <= 0.0f) return;
    if (deltaTime > 0.1f) deltaTime = 0.1f;

    float speedMult = 1.0f;
    if (burstTimer > 0.0f) {
        burstTimer -= deltaTime;
        if (burstTimer < 0.0f) burstTimer = 0.0f;
        speedMult = 2.2f;
    }

    animTime += deltaTime * ((burstTimer > 0.0f) ? 1.5f : 1.0f);
    for (size_t i = 0; i < bubbles.size(); i++) {
        bubbles[i].y += bubbles[i].speed * speedMult * deltaTime;
        if (bubbles[i].y > riseHeight) bubbles[i].y = 0.0f;
    }
}

float Bubble::ComputeFade(float yVal) const
{
    if (riseHeight <= 0.001f) return 1.0f;
    float t = yVal / riseHeight;
    float fade = 1.0f;
    if (t < 0.08f) fade = t / 0.08f;
    else if (t > 0.82f) fade = (1.0f - t) / 0.18f;
    if (fade < 0.0f) fade = 0.0f;
    if (fade > 1.0f) fade = 1.0f;
    return fade;
}

void Bubble::Draw()
{
    if (!visible) return;
    if (!initialized) Init();
    EnsureQuadric();
    if (quadric == nullptr) return;

    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_DEPTH_BUFFER_BIT |
        GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glPushMatrix();

    glTranslatef(position[0], position[1], position[2]);
    glRotatef(rotation[0], 1.0f, 0.0f, 0.0f);
    glRotatef(rotation[1], 0.0f, 1.0f, 0.0f);
    glRotatef(rotation[2], 0.0f, 0.0f, 1.0f);
    glScalef(scale[0], scale[1], scale[2]);

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    GLfloat spec[] = { 0.95f, 0.98f, 1.0f, 0.85f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 96);

    for (size_t i = 0; i < bubbles.size(); i++) {
        const BubbleParticle& b = bubbles[i];
        float alpha = baseAlpha * ComputeFade(b.y);
        if (alpha <= 0.01f) continue;

        float swayX = b.swayAmp * sinf(animTime * b.swayFreq + b.swayPhase);
        float swayZ = b.swayAmp * cosf(animTime * (b.swayFreq * 0.82f) + b.swayPhase);
        float wobble = 0.08f * sinf(animTime * 3.8f + b.wobblePhase);

        GLfloat amb[] = { 0.25f, 0.55f, 0.72f, alpha };
        GLfloat diff[] = { 0.65f, 0.92f, 1.00f, alpha };
        GLfloat emit[] = { 0.16f, 0.34f, 0.42f, alpha };
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emit);
        glColor4f(0.68f, 0.94f, 1.00f, alpha);

        glPushMatrix();
        glTranslatef(b.xOffset + swayX, b.y, b.zOffset + swayZ);
        glScalef(1.0f + wobble, 1.0f - wobble, 1.0f + wobble);
        gluSphere(quadric, b.radius, 10, 8);
        glPopMatrix();
    }

    glDisable(GL_LIGHTING);
    for (size_t i = 0; i < bubbles.size(); i++) {
        const BubbleParticle& b = bubbles[i];
        if (b.radius < 0.11f) continue;

        float glintAlpha = 0.65f * ComputeFade(b.y);
        if (glintAlpha <= 0.02f) continue;

        float swayX = b.swayAmp * sinf(animTime * b.swayFreq + b.swayPhase);
        float swayZ = b.swayAmp * cosf(animTime * (b.swayFreq * 0.82f) + b.swayPhase);

        glColor4f(1.0f, 1.0f, 1.0f, glintAlpha);
        glPushMatrix();
        glTranslatef(b.xOffset + swayX + b.radius * 0.34f,
            b.y + b.radius * 0.40f,
            b.zOffset + swayZ + b.radius * 0.34f);
        gluSphere(quadric, b.radius * 0.22f, 6, 5);
        glPopMatrix();
    }

    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glPopMatrix();
    glPopAttrib();
}