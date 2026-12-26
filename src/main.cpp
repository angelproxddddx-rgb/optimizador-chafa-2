#include <Geode/Geode.hpp>
#include <Geode/modify/GameObject.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/ShaderLayer.hpp>

using namespace geode::prelude;

namespace {
bool settingEnabled(char const* key) {
    return Mod::get()->getSettingValue<bool>(key);
}

void hideNode(cocos2d::CCNode* node, char const* setting) {
    if (node && settingEnabled(setting)) {
        node->setVisible(false);
    }
}

void hideParticle(cocos2d::CCParticleSystemQuad* particle) {
    hideNode(particle, "disable-particles");
}

void hideBackgroundAndGround(GJBaseGameLayer* layer) {
    if (!layer || !settingEnabled("hide-bg-ground")) {
        return;
    }

    if (layer->m_background) {
        layer->m_background->setVisible(false);
    }
    if (layer->m_groundLayer) {
        layer->m_groundLayer->setVisible(false);
    }
    if (layer->m_groundLayer2) {
        layer->m_groundLayer2->setVisible(false);
    }
}
}

class $modify(UltraOptimizadorGameLayer, GJBaseGameLayer) {
    void createBackground(int background) {
        GJBaseGameLayer::createBackground(background);
        hideBackgroundAndGround(this);
    }

    void createGroundLayer(int ground, int line) {
        GJBaseGameLayer::createGroundLayer(ground, line);
        hideBackgroundAndGround(this);
    }

    cocos2d::CCParticleSystemQuad* createParticle(
        int objectType,
        char const* plistName,
        int tag,
        cocos2d::tCCPositionType positionType
    ) {
        auto particle = GJBaseGameLayer::createParticle(objectType, plistName, tag, positionType);
        hideParticle(particle);
        return particle;
    }

    cocos2d::CCParticleSystemQuad* spawnParticle(
        char const* plist,
        int zOrder,
        cocos2d::tCCPositionType positionType,
        cocos2d::CCPoint position
    ) {
        auto particle = GJBaseGameLayer::spawnParticle(plist, zOrder, positionType, position);
        hideParticle(particle);
        return particle;
    }
};

class $modify(UltraOptimizadorGameObject, GameObject) {
    void customSetup() {
        GameObject::customSetup();
        if (settingEnabled("layout-mode") && m_isDecoration) {
            setVisible(false);
        }
    }

    cocos2d::CCParticleSystemQuad* createAndAddParticle(
        int objectType,
        char const* plistName,
        int tag,
        cocos2d::tCCPositionType positionType
    ) {
        auto particle = GameObject::createAndAddParticle(objectType, plistName, tag, positionType);
        hideParticle(particle);
        return particle;
    }

    void createGlow(std::string frame) {
        if (!settingEnabled("disable-glow")) {
            GameObject::createGlow(frame);
        }
    }

    void setGlowOpacity(unsigned char opacity) {
        GameObject::setGlowOpacity(settingEnabled("disable-glow") ? 0 : opacity);
    }
};

class $modify(UltraOptimizadorPlayer, PlayerObject) {
    void update(float dt) {
        PlayerObject::update(dt);

        if (settingEnabled("disable-trails")) {
            hideNode(m_ghostTrail, "disable-trails");
            hideNode(m_regularTrail, "disable-trails");
            hideNode(m_shipStreak, "disable-trails");
            hideNode(m_waveTrail, "disable-trails");
        }

        if (settingEnabled("disable-particles")) {
            hideParticle(m_playerGroundParticles);
            hideParticle(m_trailingParticles);
            hideParticle(m_shipClickParticles);
            hideParticle(m_vehicleGroundParticles);
            hideParticle(m_ufoClickParticles);
            hideParticle(m_robotBurstParticles);
            hideParticle(m_dashParticles);
            hideParticle(m_swingBurstParticles1);
            hideParticle(m_swingBurstParticles2);
            hideParticle(m_landParticles0);
            hideParticle(m_landParticles1);
        }
    }

    void activateStreak() {
        if (!settingEnabled("disable-trails")) {
            PlayerObject::activateStreak();
        }
    }
};

class $modify(UltraOptimizadorShaders, ShaderLayer) {
    void visit() {
        if (!settingEnabled("disable-shaders")) {
            ShaderLayer::visit();
        }
    }
};

class $modify(UltraOptimizadorPlayLayer, PlayLayer) {
    void addCircle(CCCircleWave* circleWave) {
        hideNode(circleWave, "disable-particles");
        PlayLayer::addCircle(circleWave);
    }

    void onQuit() {
        PlayLayer::onQuit();
        if (settingEnabled("purge-cache")) {
            cocos2d::CCTextureCache::sharedTextureCache()->removeUnusedTextures();
        }
    }
};
