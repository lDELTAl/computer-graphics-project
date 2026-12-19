#include "HouseDistrict.h"

HouseDistrict::HouseDistrict()
{
}

void HouseDistrict::Init()
{
    houses.clear();

    // ترتيب البيوت الثلاثة في نهاية الممر الشمالي (-Z) مواجهة للساحة:
    // اليسار: بيت بسيط (صخرة) | الوسط: بيت شفيق (تمثال موي) | اليمين: بيت سبونج بوب (أناناس)
    houses.push_back(House(-16.5f, 0.0f, -50.0f, HOUSE_ROCK));
    houses.back().SetScale(1.35f, 1.35f, 1.35f);

    houses.push_back(House(0.0f, 0.0f, -50.0f, HOUSE_MOAI));
    houses.back().SetScale(1.35f, 1.35f, 1.35f);

    houses.push_back(House(16.5f, 0.0f, -50.0f, HOUSE_PINEAPPLE));
    houses.back().SetScale(1.35f, 1.35f, 1.35f);

    for (size_t i = 0; i < houses.size(); i++) {
        houses[i].Init();
    }
}

void HouseDistrict::Update(float deltaTime)
{
    for (size_t i = 0; i < houses.size(); i++) {
        houses[i].Update(deltaTime);
    }
}

void HouseDistrict::OnInteraction()
{
    for (size_t i = 0; i < houses.size(); i++) {
        houses[i].OnInteraction();
    }
}

void HouseDistrict::Draw()
{
    if (!visible) return;

    glPushMatrix();
    glTranslatef(position[0], position[1], position[2]);
    glRotatef(rotation[0], 1.0f, 0.0f, 0.0f);
    glRotatef(rotation[1], 0.0f, 1.0f, 0.0f);
    glRotatef(rotation[2], 0.0f, 0.0f, 1.0f);
    glScalef(scale[0], scale[1], scale[2]);

    for (size_t i = 0; i < houses.size(); i++) {
        houses[i].Draw();
    }

    glPopMatrix();
}

const std::vector<House>& HouseDistrict::GetHouses() const
{
    return houses;
}