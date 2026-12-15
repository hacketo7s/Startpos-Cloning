#include <StartposCopyFromLayer.hpp>
#include <StartposLevelBrowserLayer.hpp>
#include <Utils.hpp>

using namespace geode::prelude;

// Recreating the menu in CreatorLayer
CCMenu* creator_buttons_menu() {
    auto menu = CCMenu::create();
    auto win_size = CCDirector::get()->getWinSize();
    auto layout = RowLayout::create();

    layout->setCrossAxisReverse(true);
    layout->setGrowCrossAxis(true);
    layout->setCrossAxisOverflow(false);
    layout->setGap(6);

    menu->setPosition(win_size.width / 2, win_size.height / 2);
    menu->setContentSize({450, 310});
    menu->setLayout(layout);
    
    return menu;
}

bool StartposCopyFromLayer::init(GJGameLevel* return_to) {
    if (!CCLayer::init()) return false;

    auto win_size = CCDirector::get()->getWinSize();

    geode::Label* copy_from = geode::Label::create("Copy from", "bigFont.fnt");
    copy_from->setPosition(win_size.width / 2, win_size.height - 40);
    copy_from->setID("copy-from"_spr);

    auto left_corner = CCSprite::createWithSpriteFrameName(
        "GJ_sideArt_001.png"
    );
    left_corner->setPosition({-1, -1});
    left_corner->setAnchorPoint({0, 0});
    left_corner->setID("left-corner"_spr);

    auto right_corner = CCSprite::createWithSpriteFrameName(
        "GJ_sideArt_001.png"
    );
    right_corner->setFlipX(true);
    right_corner->setAnchorPoint({1, 0});
    right_corner->setPosition({win_size.width + 1, -1});
    right_corner->setID("right-corner"_spr);

    auto back_button = spriteFrameName_button(
        "GJ_arrow_01_001.png", 
        [this](CCObject*) {
            this->keyBackClicked();
        }
    );
    back_button->setID("back-button"_spr);

    auto back_menu_layout = RowLayout::create();
    back_menu_layout->setAxisAlignment(AxisAlignment::Start);

    auto back_menu = CCMenu::create();
    back_menu->setPosition({57.75f, 297});
    back_menu->setContentSize({100, 40.5f});
    back_menu->addChild(back_button);
    back_menu->setLayout(back_menu_layout);
    back_menu->setID("back-menu"_spr);

    auto create_button_callback = [return_to](CCObject*) {
        replace_scene(StartposLevelBrowserLayer::scene(
            SLBLType::CreatedCopyFrom, 
            return_to
        ));
    };

    auto saved_menu_callback = [return_to](CCObject*) {
        replace_scene(StartposLevelBrowserLayer::scene(
            SLBLType::SavedCopyFrom,
            return_to
        ));
    };

    auto create_button = spriteFrameName_button(
        "GJ_createBtn_001.png", 
        create_button_callback
    );
    create_button->setID("create-button"_spr);

    auto saved_button = spriteFrameName_button(
        "GJ_savedBtn_001.png",
        saved_menu_callback
    );
    saved_button->setID("saved-button"_spr);

    auto main_menu = creator_buttons_menu();
    main_menu->addChild(create_button);
    main_menu->addChild(saved_button);
    main_menu->updateLayout();
    main_menu->setID("main-menu"_spr);

    this->addChild(createLayerBG());
    this->setKeypadEnabled(true);
    this->addChild(main_menu);
    this->addChild(back_menu);
    this->addChild(right_corner);
    this->addChild(left_corner);
    this->addChild(copy_from);
    this->m_return_to = return_to;

    return true;
}

// Standard gd patterns?

StartposCopyFromLayer* StartposCopyFromLayer::create(GJGameLevel* return_to) {
    auto ret = new StartposCopyFromLayer;
    if (ret->init(return_to)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

CCScene* StartposCopyFromLayer::scene(GJGameLevel* return_to) {
    auto layer = StartposCopyFromLayer::create(return_to);
    auto scene = CCScene::create();
    scene->addChild(layer);
    return scene;
}

void StartposCopyFromLayer::keyBackClicked() {
    replace_scene(EditLevelLayer::scene(this->m_return_to));
}
