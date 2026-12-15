#pragma once

#include <Geode/Geode.hpp>
#include <Utils.hpp>

using namespace geode::prelude;

enum class SLBLType {
    CreatedCopyToSwapButton,
    CreatedCopyTo,
    CreatedCopyFrom,
    SavedCopyFrom
};

class StartposLevelBrowserLayer : public LevelBrowserLayer {
public:
    static StartposLevelBrowserLayer* create(SLBLType type, 
                                             GJGameLevel* return_to,
                                             bool challenge = false);

    static CCScene* scene(SLBLType type, GJGameLevel* return_to, 
                          bool challenge = false);

private:
    bool init(SLBLType type, GJGameLevel* return_to, bool challenge = false);
    void keyBackClicked() override;
    void update_layer(CCObject* sender);
    void change_button(CCMenuItemSpriteExtra* button);

    // CCMenuItemSpriteExtra overrides 
    void onBack_updated(CCObject* sender);
    void on_copy(CCObject* sender);

    GJGameLevel* m_return_to;
    SLBLType m_type;
    bool m_challenge;
};
