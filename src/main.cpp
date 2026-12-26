#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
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

class $modify(OmegaParticlesBase, cocos2d::CCParticleSystem) {
    void update(float dt) {
        if (isOptEnabled("opt-zero-particles")) {
            this->setVisible(false);
            return;
        }
        CCParticleSystem::update(dt);
    }
};

class $modify(OmegaShaders, ShaderLayer) {
    void visit() {
        if (isOptEnabled("opt-disable-shaders")) return;
        ShaderLayer::visit();
    }
};

class $modify(OmegaBaseGameLayer, GJBaseGameLayer) {
    void update(float dt) {
        GJBaseGameLayer::update(dt);

        if (isOptEnabled("opt-disable-glow")) {
            if (this->m_glowLayer) this->m_glowLayer->setVisible(false);
        }

        if (isOptEnabled("opt-zero-particles")) {
            if (this->m_particleLayer) this->m_particleLayer->setVisible(false);
            if (this->m_player1 && this->m_player1->m_playerGroundParticles) {
                this->m_player1->m_playerGroundParticles->setVisible(false);
            }
        }

        if (isOptEnabled("opt-omega-layout")) {
            if (this->m_detailBatchNode) this->m_detailBatchNode->setVisible(false);
            if (this->m_detailBlendedBatchNode) this->m_detailBlendedBatchNode->setVisible(false);
            if (this->m_main2BatchNode) this->m_main2BatchNode->setVisible(false);
            if (this->m_main2BlendedBatchNode) this->m_main2BlendedBatchNode->setVisible(false);
        }
    }
};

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
