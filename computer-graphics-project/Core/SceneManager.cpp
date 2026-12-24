#include "SceneManager.h"

SceneManager::SceneManager()
    : bubbles(0.0f, 0.5f, 0.0f, 55, 36.0f, 24.0f, 0.08f, 0.28f),
    waterEffect(160.0f, 28.0f)
{
}

void SceneManager::Init()
{
    rocks.clear();
    corals.clear();

    waterEffect.Init();
    seaFloor.Init();
    centralSquare.Init();
    houseDistrict.Init();
    spongeBob.Init();
    jellyfishPark.Init();
    seaPort.Init();
    restaurant.Init();
    rocketPlatform.Init();
    ferrisWheel.Init();
    bubbles.Init();

    rocks.push_back(Rock(-18.0f, SeaFloor::GetHeight(-18.0f, -16.0f), -16.0f, 2.2f, 2.1f, ROCK_BOULDER, 0.46f, 0.48f, 0.54f, 1));
    rocks.push_back(Rock(19.0f, SeaFloor::GetHeight(19.0f, -17.0f), -17.0f, 2.4f, 0.72f, ROCK_FLAT, 0.48f, 0.50f, 0.55f, 2));
    rocks.push_back(Rock(-22.0f, SeaFloor::GetHeight(-22.0f, -26.0f), -26.0f, 1.8f, 5.2f, ROCK_PILLAR, 0.42f, 0.46f, 0.52f, 3));
    rocks.push_back(Rock(-28.0f, SeaFloor::GetHeight(-28.0f, 16.0f), 16.0f, 4.2f, 4.6f, ROCK_ARCH, 0.45f, 0.46f, 0.58f, 4));
    rocks.back().SetRotation(0.0f, 35.0f, 0.0f);

    rocks.push_back(Rock(24.0f, SeaFloor::GetHeight(24.0f, 18.0f), 18.0f, 2.1f, 2.0f, ROCK_BOULDER, 0.50f, 0.52f, 0.56f, 5));
    rocks.push_back(Rock(-16.0f, SeaFloor::GetHeight(-16.0f, 20.0f), 20.0f, 2.2f, 0.65f, ROCK_FLAT, 0.46f, 0.49f, 0.54f, 6));
    rocks.push_back(Rock(26.0f, SeaFloor::GetHeight(26.0f, -24.0f), -24.0f, 1.9f, 4.8f, ROCK_PILLAR, 0.44f, 0.47f, 0.53f, 7));
    rocks.push_back(Rock(17.0f, SeaFloor::GetHeight(17.0f, 25.0f), 25.0f, 3.8f, 4.0f, ROCK_ARCH, 0.48f, 0.50f, 0.56f, 8));
    rocks.back().SetRotation(0.0f, -25.0f, 0.0f);

    rocks.push_back(Rock(-34.0f, SeaFloor::GetHeight(-34.0f, -15.0f), -15.0f, 3.2f, 3.1f, ROCK_BOULDER, 0.42f, 0.45f, 0.50f, 9));
    rocks.push_back(Rock(35.0f, SeaFloor::GetHeight(35.0f, 14.0f), 14.0f, 3.0f, 2.9f, ROCK_BOULDER, 0.44f, 0.46f, 0.52f, 10));
    rocks.push_back(Rock(-16.0f, SeaFloor::GetHeight(-16.0f, -38.0f), -38.0f, 2.3f, 0.70f, ROCK_FLAT, 0.48f, 0.50f, 0.54f, 11));
    rocks.push_back(Rock(18.0f, SeaFloor::GetHeight(18.0f, 36.0f), 36.0f, 2.0f, 1.9f, ROCK_BOULDER, 0.46f, 0.48f, 0.52f, 12));

    for (size_t i = 0; i < rocks.size(); i++) {
        rocks[i].Init();
    }

    corals.push_back(Coral(-15.0f, SeaFloor::GetHeight(-15.0f, -14.0f), -14.0f, 1.25f, CORAL_BRANCH, 1.00f, 0.36f, 0.55f, 1));
    corals.push_back(Coral(19.0f, SeaFloor::GetHeight(19.0f, -17.0f) + 0.72f, -17.0f, 1.10f, CORAL_TUBE, 1.00f, 0.58f, 0.14f, 2));
    corals.push_back(Coral(16.0f, SeaFloor::GetHeight(16.0f, -15.0f), -15.0f, 0.95f, CORAL_BRAIN, 0.95f, 0.82f, 0.22f, 3));
    corals.push_back(Coral(-18.0f, SeaFloor::GetHeight(-18.0f, 17.0f), 17.0f, 1.20f, CORAL_FAN, 0.72f, 0.28f, 0.92f, 4));
    corals.push_back(Coral(-16.0f, SeaFloor::GetHeight(-16.0f, 20.0f) + 0.65f, 20.0f, 1.15f, CORAL_BRANCH, 0.18f, 0.82f, 0.80f, 5));
    corals.push_back(Coral(21.0f, SeaFloor::GetHeight(21.0f, 16.0f), 16.0f, 1.05f, CORAL_TUBE, 0.98f, 0.30f, 0.45f, 6));
    corals.push_back(Coral(-25.0f, SeaFloor::GetHeight(-25.0f, 14.0f), 14.0f, 1.35f, CORAL_FAN, 0.96f, 0.32f, 0.70f, 7));
    corals.push_back(Coral(23.0f, SeaFloor::GetHeight(23.0f, -21.0f), -21.0f, 1.00f, CORAL_BRAIN, 0.18f, 0.86f, 0.76f, 8));
    corals.push_back(Coral(-20.0f, SeaFloor::GetHeight(-20.0f, -23.0f), -23.0f, 1.20f, CORAL_TUBE, 0.95f, 0.78f, 0.18f, 9));
    corals.push_back(Coral(20.0f, SeaFloor::GetHeight(20.0f, 22.0f), 22.0f, 1.25f, CORAL_BRANCH, 1.00f, 0.48f, 0.18f, 10));
    corals.push_back(Coral(-30.0f, SeaFloor::GetHeight(-30.0f, -18.0f), -18.0f, 1.40f, CORAL_FAN, 0.62f, 0.34f, 0.96f, 11));
    corals.push_back(Coral(31.0f, SeaFloor::GetHeight(31.0f, 17.0f), 17.0f, 1.30f, CORAL_BRANCH, 0.22f, 0.84f, 0.68f, 12));

    for (size_t i = 0; i < corals.size(); i++) {
        corals[i].Init();
    }
}

void SceneManager::SetupLighting()
{
    glEnable(GL_LIGHTING);
    glDisable(GL_COLOR_MATERIAL);

    GLfloat globalAmb[] = { 0.22f, 0.30f, 0.38f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb);

    glEnable(GL_LIGHT0);
    GLfloat sunPos[] = { 0.4f, 1.0f, 0.3f, 0.0f };
    GLfloat sunAmb[] = { 0.24f, 0.36f, 0.46f, 1.0f };
    GLfloat sunDiff[] = { 0.80f, 0.92f, 0.98f, 1.0f };
    GLfloat sunSpec[] = { 0.55f, 0.70f, 0.75f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, sunPos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, sunAmb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, sunDiff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, sunSpec);

    glEnable(GL_LIGHT1);
    GLfloat fountainPos[] = { 0.0f, 6.5f, 0.0f, 1.0f };
    GLfloat fountainAmb[] = { 0.05f, 0.08f, 0.10f, 1.0f };
    GLfloat fountainDiff[] = { 0.45f, 0.78f, 0.90f, 1.0f };
    GLfloat fountainSpec[] = { 0.35f, 0.50f, 0.55f, 1.0f };
    glLightfv(GL_LIGHT1, GL_POSITION, fountainPos);
    glLightfv(GL_LIGHT1, GL_AMBIENT, fountainAmb);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, fountainDiff);
    glLightfv(GL_LIGHT1, GL_SPECULAR, fountainSpec);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.04f);
    glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.002f);
}

void SceneManager::Update(float deltaTime)
{
    seaFloor.Update(deltaTime);
    centralSquare.Update(deltaTime);
    houseDistrict.Update(deltaTime);
    spongeBob.Update(deltaTime);
    jellyfishPark.Update(deltaTime);
    seaPort.Update(deltaTime);
    restaurant.Update(deltaTime);
    rocketPlatform.Update(deltaTime);
    ferrisWheel.Update(deltaTime);
    bubbles.Update(deltaTime);
    waterEffect.Update(deltaTime);
}

void SceneManager::Draw()
{
    waterEffect.ApplyFog();
    SetupLighting();

    seaFloor.Draw();
    centralSquare.Draw();
    houseDistrict.Draw();
    spongeBob.Draw();
    restaurant.Draw();
    seaPort.Draw();
    rocketPlatform.Draw();
    ferrisWheel.Draw();

    for (size_t i = 0; i < rocks.size(); i++) {
        rocks[i].Draw();
    }
    for (size_t i = 0; i < corals.size(); i++) {
        corals[i].Draw();
    }

    jellyfishPark.Draw();
    waterEffect.Draw();
    bubbles.Draw();
}

void SceneManager::LaunchRocket()
{
    rocketPlatform.Launch();
}

void SceneManager::ResetRocket()
{
    rocketPlatform.ResetRocket();
}

void SceneManager::ToggleFerrisWheel()
{
    ferrisWheel.ToggleSpin();
}

const CentralSquare& SceneManager::GetCentralSquare() const { return centralSquare; }
const std::vector<Rock>& SceneManager::GetRocks() const { return rocks; }
const std::vector<Coral>& SceneManager::GetCorals() const { return corals; }