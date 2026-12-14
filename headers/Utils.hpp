#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

using fn_callback = geode::Function<void (CCMenuItemSpriteExtra *)>;

inline auto spriteFrameName_button(const char* sfn, fn_callback callback) {
    auto sprite = CCSprite::createWithSpriteFrameName(sfn);
    auto button = CCMenuItemExt::createSpriteExtra(
        sprite, 
        std::move(callback)
    );

    return button;
};

inline bool init_lbl_mylevels(LevelBrowserLayer* lbl) {
    auto search_object = GJSearchObject::create(
        SearchType::MyLevels
    );
    return lbl->init(search_object);
}

inline bool init_lbl_savedlevels(LevelBrowserLayer* lbl) {
    auto search_object = GJSearchObject::create(
        SearchType::SavedLevels
    );
    return lbl->init(search_object);
}

inline void replace_scene(CCScene* scene) {
    CCDirector::get()->replaceScene(CCTransitionFade::create(0.5, scene));
}