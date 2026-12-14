#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

class StartposCopyFromLayer : public CCLayer {
public:
    static StartposCopyFromLayer* create(GJGameLevel* return_to);
    static CCScene* scene(GJGameLevel* return_to);

private:
    bool init(GJGameLevel* return_to);
    void keyBackClicked() override;

    GJGameLevel* m_return_to;
};