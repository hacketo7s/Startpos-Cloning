#include <StartposCopyFromLayer.hpp>
#include <StartposLevelBrowserLayer.hpp>
#include <Utils.hpp>

using namespace geode::prelude;

// Recreating the menu from CreatorLayer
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

    auto create_button_callback = [return_to](CCObject*) {
        auto scene = StartposLevelBrowserLayer::scene(
            SLBLType::CreatedCopyFrom, 
            return_to
        );
        replace_scene_with_fade(scene);
    };

    auto saved_menu_callback = [return_to](CCObject*) {
        auto scene = StartposLevelBrowserLayer::scene(
            SLBLType::SavedCopyFrom,
            return_to
        );
        replace_scene_with_fade(scene);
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

    auto back_button = addBackButton(this);
    back_button->setActivateCallback([this](CCObject*) {
        this->keyBackClicked();
    });

    this->addChild(createLayerBG());
    addSideArt(this, SideArt::Bottom);
    addSideArt(this, SideArt::TopRight);

    this->setKeypadEnabled(true);
    this->addChild(main_menu);
    this->addChild(copy_from);
    this->addChild(back_button);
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
    auto scene = EditLevelLayer::scene(this->m_return_to);
    replace_scene_with_fade(scene);
}
