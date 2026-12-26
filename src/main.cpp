#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GameObject.hpp>
#include <Geode/modify/GJGameLevel.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/ShaderLayer.hpp>
#include <Geode/modify/CCParticleSystem.hpp>
#include <Geode/modify/MenuGameLayer.hpp>
#include <Geode/modify/CCTransitionFade.hpp>

using namespace geode::prelude;

bool isOptEnabled(const std::string& key) {
    auto mod = Mod::get();
    if (!mod) return false;
    auto preset = mod->getSettingValue<std::string>("ultra-preset");
    if (preset == "omega") return true;
    if (preset == "extreme") {
        if (key == "opt-omega-layout") return false;
        return true;
    }
    return mod->getSettingValue<bool>(key);
}

// 1. Bloqueo real de particulas (0 particulas creadas y nodo oculto)
class $modify(OmegaParticlesBase, cocos2d::CCParticleSystem) {
    bool initWithTotalParticles(unsigned int numberOfParticles, bool oldMode) {
        if (isOptEnabled("opt-zero-particles")) {
            return CCParticleSystem::initWithTotalParticles(0, oldMode);
        }
        return CCParticleSystem::initWithTotalParticles(numberOfParticles, oldMode);
    }

    void update(float dt) {
        if (isOptEnabled("opt-zero-particles")) {
            this->setVisible(false);
            return;
        }
        CCParticleSystem::update(dt);
    }
};

// 2. Bloqueo de Glow (usando std::string de Geode 6) y Modo Omega Layout
class $modify(OmegaGameObject, GameObject) {
    void addGlow(std::string frame) {
        if (isOptEnabled("opt-disable-glow")) return;
        GameObject::addGlow(frame);
    }

    void setVisible(bool visible) {
        if (visible && isOptEnabled("opt-omega-layout")) {
            if (this->m_objectType == GameObjectType::Decoration) {
                GameObject::setVisible(false);
                return;
            }
        }
        GameObject::setVisible(visible);
    }
};

// 3. Forzar LDM automatico al cargar cualquier nivel
class $modify(OmegaLevel, GJGameLevel) {
    bool init() {
        if (!GJGameLevel::init()) return false;
        this->m_lowDetailModeToggled = true;
        return true;
    }
};

// 4. Bloqueo real de Shaders 2.2
class $modify(OmegaShaders, ShaderLayer) {
    void visit() {
        if (isOptEnabled("opt-disable-shaders")) return;
        ShaderLayer::visit();
    }
};

// 5. Limpieza de estelas y efectos del jugador
class $modify(OmegaPlayer, PlayerObject) {
    void playDeathEffect() {
        if (isOptEnabled("opt-zero-death")) return;
        PlayerObject::playDeathEffect();
    }

    void update(float dt) {
        PlayerObject::update(dt);
        if (isOptEnabled("opt-zero-trails")) {
            if (this->m_regularTrail) this->m_regularTrail->setVisible(false);
            if (this->m_waveTrail) this->m_waveTrail->setVisible(false);
            if (this->m_ghostTrail) this->m_ghostTrail->setVisible(false);
            if (this->m_robotFire) this->m_robotFire->setVisible(false);
            if (this->m_dashParticles) this->m_dashParticles->setVisible(false);
        }
    }
};

// 6. Control de fondo, suelo, barra de progreso y shake en PlayLayer
class $modify(OmegaPlayLayer, PlayLayer) {
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        if (isOptEnabled("opt-hide-layers")) {
            if (this->m_background) this->m_background->setVisible(false);
            if (this->m_groundLayer) this->m_groundLayer->setVisible(false);
            if (this->m_middleground) this->m_middleground->setVisible(false);
        }

        if (isOptEnabled("opt-hide-text")) {
            if (this->m_progressBar) this->m_progressBar->setVisible(false);
            if (this->m_percentageLabel) this->m_percentageLabel->setVisible(false);
        }
    }

    void shakeCamera(float duration, float strength, float interval) {
        if (isOptEnabled("opt-zero-shake")) return;
        PlayLayer::shakeCamera(duration, strength, interval);
    }

    void onQuit() {
        PlayLayer::onQuit();
        if (isOptEnabled("opt-ram-purge")) {
            CCTextureCache::sharedTextureCache()->removeUnusedTextures();
            CCSpriteFrameCache::sharedSpriteFrameCache()->removeUnusedSpriteFrames();
        }
    }
};

// 7. Menu estatico y transiciones 0s
class $modify(OmegaTransitions, cocos2d::CCTransitionFade) {
    static CCTransitionFade* create(float duration, CCScene* scene) {
        if (isOptEnabled("opt-instant-menu")) {
            return CCTransitionFade::create(0.0f, scene);
        }
        return CCTransitionFade::create(duration, scene);
    }
};

class $modify(OmegaMenuBG, MenuGameLayer) {
    void update(float dt) {
        if (isOptEnabled("opt-instant-menu")) return;
        MenuGameLayer::update(dt);
    }
};
