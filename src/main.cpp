
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/binding/PlayerObject.hpp>

#include <cstdlib>
#include <algorithm>
#include <string>

using namespace geode::prelude;

class $modify(RandomChaosPlayLayer, PlayLayer) {

    struct Fields {
        float timer = 0.f;
        float survivalTime = 0.f;

        int activeModifier = -1;
        int lastModifier = -1;

        int chaosLevel = 0;

        float originalScale = 1.f;
        bool originalGravity = false;

        CCLabelBMFont* hud = nullptr;

        std::string modifierName = "Esperando...";
    };

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        auto winSize = CCDirector::get()->getWinSize();

        auto label = CCLabelBMFont::create(
            "GD RANDOM CHAOS",
            "bigFont.fnt"
        );

        if (!label) return;

        label->setScale(0.38f);
        label->setAnchorPoint({1.f, 1.f});
        label->setPosition({
            winSize.width - 12.f,
            winSize.height - 12.f
        });

        label->setZOrder(9999);

        this->addChild(label);

        m_fields->hud = label;

        updateHUD();
    }

    void update(float dt) {
        PlayLayer::update(dt);

        if (!m_fields->hud) return;

        if (m_isPaused || !m_player1 || m_player1->m_isDead) {
            updateHUD();
            return;
        }

        m_fields->timer += dt;
        m_fields->survivalTime += dt;

        m_fields->chaosLevel =
            std::min(4, static_cast<int>(
                m_fields->survivalTime / 30.f
            ));

        if (m_fields->timer >= 10.f) {
            m_fields->timer = 0.f;
            rollModifier();
        }

        updateHUD();
    }

    void clearModifier() {
        auto player = m_player1;

        if (player && m_fields->activeModifier != -1) {

            if (m_fields->activeModifier == 0 ||
                m_fields->activeModifier == 1) {

                player->setScale(m_fields->originalScale);
            }

            if (m_fields->activeModifier == 2) {

                if (player->m_isUpsideDown !=
                    m_fields->originalGravity) {

                    player->flipGravity(
                        m_fields->originalGravity,
                        true
                    );
                }
            }
        }

        m_fields->activeModifier = -1;
    }

    void rollModifier() {

        if (!m_player1 || m_player1->m_isDead) return;

        clearModifier();

        int next = std::rand() % 3;

        if (next == m_fields->lastModifier) {
            next = (next + 1 + std::rand() % 2) % 3;
        }

        m_fields->lastModifier = next;
        m_fields->activeModifier = next;

        m_fields->originalScale = m_player1->getScale();
        m_fields->originalGravity =
            m_player1->m_isUpsideDown;

        float difficulty =
            static_cast<float>(m_fields->chaosLevel);

        switch (next) {

            case 0: {
                float scale = std::max(
                    0.25f,
                    0.55f - difficulty * 0.07f
                );

                m_player1->setScale(scale);

                m_fields->modifierName = "MINI CUBE";
                break;
            }

            case 1: {
                float scale =
                    1.5f + difficulty * 0.25f;

                m_player1->setScale(scale);

                m_fields->modifierName = "GIANT CUBE";
                break;
            }

            case 2: {

                m_player1->flipGravity(
                    !m_player1->m_isUpsideDown,
                    true
                );

                m_fields->modifierName = "REVERSE GRAVITY";
                break;
            }
        }

        log::info(
            "GD RANDOM CHAOS: {}",
            m_fields->modifierName
        );

        updateHUD();
    }

    void updateHUD() {

        if (!m_fields->hud) return;

        float remaining =
            std::max(0.f, 10.f - m_fields->timer);

        std::string text =
            "CHAOS: " +
            std::to_string(m_fields->chaosLevel + 1) +
            " | " +
            m_fields->modifierName +
            " | NEXT: " +
            std::to_string(static_cast<int>(remaining)) +
            "s";

        m_fields->hud->setString(text.c_str());
    }

    void resetLevel() {

        clearModifier();

        m_fields->timer = 0.f;
        m_fields->survivalTime = 0.f;
        m_fields->chaosLevel = 0;
        m_fields->lastModifier = -1;
        m_fields->modifierName = "Esperando...";

        PlayLayer::resetLevel();

        updateHUD();
    }

    void onQuit() {

        clearModifier();

        PlayLayer::onQuit();
    }
};
