#include <Geode/Geode.hpp>
#include <Utils.hpp>
#include <Geode/modify/EditLevelLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <StartposLevelBrowserLayer.hpp>

using namespace geode::prelude;

class $modify(EditLevelLayer) {
    bool init(GJGameLevel* level) {
        if (!EditLevelLayer::init(level)) return false;
        
        auto st_callback = [level](CCObject*) {
            replace_scene(StartposLevelBrowserLayer::scene(
                SLBLType::CreatedCopyToSwapButton,
                level
            ));
        };

        auto st_button = spriteFrameName_button(
            "edit_eStartPosBtn_001.png",
            st_callback
        );
        
        st_button->setID("main"_spr);
        
        auto menu = this->getChildByID("folder-menu");
        menu->addChild(st_button);
        menu->updateLayout();

        return true;
    }
};

class $modify(LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;

        auto st_callback = [level, challenge](CCObject *) {
          replace_scene(StartposLevelBrowserLayer::scene(
              SLBLType::CreatedCopyTo, 
              level, 
              challenge
            ));
        };

        auto st_button = spriteFrameName_button(
            "edit_eStartPosBtn_001.png",
            st_callback
        );
        
        st_button->setID("main"_spr);
        
        auto menu = this->getChildByID("left-side-menu");
        menu->addChild(st_button);
        menu->updateLayout();
        
        return true;
    }
};