#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

inline auto spriteFrameName_button(
    const char* sfn, 
    std::move_only_function<void(CCObject*)> callback) {
        
    auto sprite = CCSprite::createWithSpriteFrameName(sfn);
    auto button = CCMenuItemExt::createSpriteExtra(
        sprite, 
        std::move(callback)
    );

    return button;
};

inline void replace_scene_with_fade(CCScene* scene) {
    CCDirector::get()->replaceScene(
        CCTransitionFade::create(
            0.5,
            scene
        )
    );
}
