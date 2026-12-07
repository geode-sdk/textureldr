#include "PackSelectPopup.hpp"

#include <Geode/binding/FMODAudioEngine.hpp>
#include <Geode/modify/LoadingLayer.hpp>
#include <Geode/modify/OptionsLayer.hpp>
#include <Geode/modify/VideoOptionsLayer.hpp>

using namespace geode::prelude;

// Mobile support
class $modify(MyOptionsLayer, OptionsLayer) {
    static void onModify(auto& self) {
        std::ignore = self.setHookPriority("OptionsLayer::customSetup", Priority::LatePost);
    }

    void updateOrder(CCNode* node, ZStringView id, int order) {
        auto child = node->getChildByID(id);
        if (!child) return;

        child->setOrderOfArrival(order);
    }

    void customSetup() {
        OptionsLayer::customSetup();

        auto optionsMenu = m_mainLayer->getChildByID("options-menu");
        if (optionsMenu) {
            if (optionsMenu->getChildByID("graphics-button")) return;

            auto songsBtn = optionsMenu->getChildByID("songs-button");
            if (songsBtn) {
                songsBtn->setVisible(false);
            }

            auto parentalBtn = static_cast<CCMenuItemSpriteExtra*>(optionsMenu->getChildByID("parental-button"));
            if (parentalBtn) {
                auto btnSprite = static_cast<ButtonSprite*>(parentalBtn->getNormalImage());
                btnSprite->m_width = 78.f;
                btnSprite->setString("Parent");
            }

            auto buttonSprite = ButtonSprite::create(
                "Textures", 130.f, true, "goldFont.fnt", "GJ_button_01.png", 32, 1
            );

            auto textureLoaderBtn = CCMenuItemExt::createSpriteExtra(buttonSprite, [] (auto sender) {
                PackSelectPopup::create()->show();
            });

            textureLoaderBtn->setID("texture-loader-button"_spr);

            optionsMenu->addChild(textureLoaderBtn);

            updateOrder(optionsMenu, "account-button", 0);
            updateOrder(optionsMenu, "how-to-play-button", 1);
            updateOrder(optionsMenu, "options-button", 2);
            updateOrder(optionsMenu, "texture-loader-button"_spr, 3);
            updateOrder(optionsMenu, "rate-button", 4);
            updateOrder(optionsMenu, "parental-button", 5);
            updateOrder(optionsMenu, "help-button", 6);

            optionsMenu->m_bReorderChildDirty = true;
            optionsMenu->sortAllChildren();

            optionsMenu->updateLayout();
        }
    }
};

class $modify(MyVideoOptionsLayer, VideoOptionsLayer) {
    bool init() {
        if (!VideoOptionsLayer::init()) return false;

        for (auto child : m_buttonMenu->getChildrenExt()) {
            auto btn = typeinfo_cast<CCMenuItemSpriteExtra*>(child);
            if (!btn) continue;

            auto btnSpr = typeinfo_cast<ButtonSprite*>(btn->getNormalImage());
            if (!btnSpr) continue;

            if (std::string_view(btnSpr->m_label->getString()) != "Advanced") continue;

            auto textureBtnSpr = ButtonSprite::create(
                "Textures", 60, 0, 0.6f, false, "goldFont.fnt", "GJ_button_04.png", 25.f
            );

            auto textureLoaderBtn = CCMenuItemExt::createSpriteExtra(textureBtnSpr, [] (auto sender) {
                PackSelectPopup::create()->show();
            });

            textureLoaderBtn->setID("texture-loader-button"_spr);

            textureLoaderBtn->setPositionX(btn->getPositionX());
            textureLoaderBtn->setPositionY(btn->getPositionY() - 30);

            m_buttonMenu->addChild(textureLoaderBtn);

            break;
        }

        return true;
    }

    void onTextureLdr(CCObject*) {
        PackSelectPopup::create()->show();
    }
};

class $modify(MyLoadingLayer, LoadingLayer) {
    bool init(bool refresh) {
        if (refresh) {
            // Fix a bug where FMOD audio effects are not refreshed (like explode_11.ogg)
            // To fix this, simply go through all the loaded FMOD sounds and release them so
            // the game is forced to reload them after textures apply
            auto fmod = FMODAudioEngine::get();
            for (auto it = fmod->m_fmodSounds.begin(); it != fmod->m_fmodSounds.end();
                 it = fmod->m_fmodSounds.erase(it)) {
                it->second.m_sound->release();
            }
        }

        return LoadingLayer::init(refresh);
    }
};