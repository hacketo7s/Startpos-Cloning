#include <StartposLevelBrowserLayer.hpp>
#include <StartposCopyFromLayer.hpp>
#include <Utils.hpp>

using namespace geode::prelude;

using SLBL = StartposLevelBrowserLayer;

bool object_has_startpos(std::string level_object) {
    if (level_object.starts_with("1,31,") ||
        level_object.ends_with("1,31")) {
        return true;
    }
    if (auto result = level_object.find(",1,31,")) {
        if (result != std::string::npos) {
            return true;
        }
    }

    return false;
}

std::vector<std::string> get_startposes(std::string level_string) {
    std::vector<std::string> startposes;

    std::stringstream level_string_stream(level_string);
    std::string level_object;

    while (std::getline(level_string_stream, level_object, ';')) {
        level_object.push_back(';');
        if (object_has_startpos(level_object)) {
            startposes.push_back(level_object);
        }
    }

    return startposes;
}

GJGameLevel* find_level_in_array(std::string level_name, CCArray* array) {
    for (auto level : CCArrayExt<GJGameLevel*>(array)) {
        if (level->m_levelName == level_name) {
            return level;
        }
    }

    return nullptr;
}

void SLBL::onCopy(CCObject* sender) {
    auto sender_node = static_cast<CCNode*>(sender);
    auto view_sprite = static_cast<ButtonSprite*>(
        sender_node->getChildByIndex(0)
    );

    auto main_layer = sender_node->getParent()->getParent();
    auto level_name_label = static_cast<CCLabelBMFont*>(
        main_layer->getChildByID("level-name")
    );
    auto level_name = level_name_label->getString();

    GJGameLevel* copying_from = nullptr;
    GJGameLevel* copying_to = nullptr;

    if (view_sprite->m_caption == "Copy from") {
        copying_from = find_level_in_array(level_name, this->m_levels);
        copying_to = find_level_in_array(
            this->m_return_to->m_levelName,
            LocalLevelManager::get()->m_localLevels
        );
    } else {
        copying_from = this->m_return_to;
        copying_to = find_level_in_array(
            level_name,
            LocalLevelManager::get()->m_localLevels 
        );
    }

    this->m_return_to = copying_to;

    auto copying_from_string = copying_from->m_levelString;
    auto copying_to_string = copying_to->m_levelString;

    if (!copying_from_string.starts_with("kS") ){
        copying_from_string = ZipUtils::decompressString(
            copying_from_string,
            false,
            0
        );
    }

    if (!copying_to_string.starts_with("kS") ){
        copying_to_string = ZipUtils::decompressString(
            copying_to_string,
            false,
            0
        );
    }

    copying_to->m_levelString.push_back(';');
    
    auto startposes = get_startposes(copying_from_string);

    if (startposes.empty()) {
        Notification::create(
            std::format("No startposes in {}", copying_from->m_levelName),
            NotificationIcon::Warning,
            2
        )->show();
        this->keyBackClicked();
        return;
    }

    for (auto startpos: startposes) {
        copying_to_string.append(startpos);
    }

    copying_to->m_levelString = ZipUtils::compressString(
        copying_to_string,
        false,
        9,
        0
    );
    LocalLevelManager::get()->save(false);

    Notification::create(
        std::format("Copied {} startpos(es) from {} to {}", 
            startposes.size(), 
            copying_from->m_levelName,
            copying_to->m_levelName
        ),
        NotificationIcon::Success,
        2
    )->show();

    this->keyBackClicked();
}

void SLBL::change_button(CCMenuItemSpriteExtra* button) { 
    auto view_sprite = static_cast<ButtonSprite*>(
        button->getChildByIndex(0)
    );

    switch (this->m_type) {
        case SLBLType::SavedCopyFrom:
        case SLBLType::CreatedCopyFrom:
            view_sprite->setString("Copy from");
            button->setTarget(this, menu_selector(SLBL::onCopy));
            break;
        default:
            view_sprite->setString("Copy to");
            button->setTarget(this, menu_selector(SLBL::onCopy));
            break;
    } 
}

void SLBL::update_layer(CCObject* sender) {
    if (sender) {
        auto sender_node = static_cast<CCNode*>(sender);

        if (sender_node->getID() == "prev-page-button") {
            SLBL::onPrevPage(sender);
        } else {
            SLBL::onNextPage(sender); 
        }
    }

    auto title = static_cast<CCLabelBMFont*>(
       this->m_list->getChildByID("title")
    );
    title->setScale(0.75f);

    switch (this->m_type) {
        case SLBLType::SavedCopyFrom:
        case SLBLType::CreatedCopyFrom:
            title->setString("Copy startpos from", true);
            break;
        default:
            title->setString("Copy startpos to", true);
            break;
    }
    
    auto list_view = this->m_list->getChildByID("list-view");
    auto table = list_view->getChildByIndex(0);
    auto level_cells = table->getChildByIndex(0)->getChildren();

    for (auto* level_cell : CCArrayExt<LevelCell>(level_cells)) {
        auto main_layer = level_cell->getChildByID("main-layer");
        auto main_menu = main_layer->getChildByID("main-menu");

        auto view_button = static_cast<CCMenuItemSpriteExtra*>(
            main_menu->getChildByID("view-button")
        );

        change_button(view_button);
    }
}

bool SLBL::init(SLBLType type, GJGameLevel* return_to, bool challenge) {
    switch (type) {
        case SLBLType::CreatedCopyToSwapButton: {
            if (!init_lbl_mylevels(this)) return false;
        
            auto callback = [this](CCObject *) {
                replace_scene(StartposCopyFromLayer::scene(this->m_return_to));
            };
            auto swap_button = spriteFrameName_button(
                "GJ_updateBtn_001.png",                            
                callback
            );
            swap_button->setID("swap-button"_spr);

            auto menu = this->getChildByID("new-level-menu");
            menu->removeAllChildren();
            menu->addChild(swap_button);
            menu->updateLayout();

            break;
        }
        case SLBLType::SavedCopyFrom: {
            if (!init_lbl_savedlevels(this)) return false;
            this->getChildByID("saved-menu")->removeAllChildren();

            break;
        }
        case SLBLType::CreatedCopyFrom:
        case SLBLType::CreatedCopyTo: {
            if (!init_lbl_mylevels(this)) return false;
            this->getChildByID("new-level-menu")->removeAllChildren();

            break;
        }
    }

    this->m_return_to = return_to;
    this->m_challenge = challenge;
    this->m_type = type;

    SLBL::update_layer(nullptr);

    auto next_page_menu = this->getChildByID("next-page-menu");
    auto next_page = static_cast<CCMenuItemSpriteExtra*>(
        next_page_menu->getChildByID("next-page-button")
    ); 
    next_page->setTarget(this, menu_selector(SLBL::update_layer));    

    auto prev_page_menu = this->getChildByID("prev-page-menu");
    auto prev_page = static_cast<CCMenuItemSpriteExtra*>(
        prev_page_menu->getChildByID("prev-page-button")
    );
    prev_page->setTarget(this, menu_selector(SLBL::update_layer));

    auto back_menu = this->getChildByID("back-menu");
    auto back_button = static_cast<CCMenuItemSpriteExtra*>(
        back_menu->getChildByID("back-button")
    );
    back_button->setTarget(this, menu_selector(SLBL::onBack_updated));

    return true;
}

void SLBL::onBack_updated(CCObject* sender) {
    this->keyBackClicked();
}

void SLBL::keyBackClicked() {
    switch (this->m_type) {
        case SLBLType::SavedCopyFrom:
        case SLBLType::CreatedCopyFrom:
            replace_scene(StartposCopyFromLayer::scene(this->m_return_to));
            break;
        case SLBLType::CreatedCopyToSwapButton:
            replace_scene(EditLevelLayer::scene(this->m_return_to));
            break;
        case SLBLType::CreatedCopyTo:
            replace_scene(LevelInfoLayer::scene(
                this->m_return_to, 
                this->m_challenge
            ));
            break;
    }
}

SLBL* SLBL::create(SLBLType type, GJGameLevel* return_to, bool challenge) {
    auto ret = new SLBL;
    if (ret->init(type, return_to, challenge)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

CCScene* SLBL::scene(SLBLType type, GJGameLevel* return_to, bool challenge) {
    auto layer = SLBL::create(type, return_to, challenge);
    auto scene = CCScene::create();
    scene->addChild(layer);
    return scene;
}

