#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(RandomChaosLayer, PlayLayer) {
    struct Fields {
        float timer = 10.f;
        bool started = false;
    };

    void update(float dt) {
        PlayLayer::update(dt);

        if (!m_fields->started) {
            m_fields->started = true;
            m_fields->timer = 10.f;
        }

        m_fields->timer -= dt;

        if (m_fields->timer <= 0.f) {
            Notification::create(
                "GD RANDOM CHAOS",
                "¡Nuevo modificador!",
                NotificationIcon::Info
            )->show();

            m_fields->timer = 10.f;
        }
    }
};
