#include <StartposLevelBrowserLayer.hpp>
#include <StartposCopyFromLayer.hpp>
#include <LevelStringExt.hpp>
#include <Utils.hpp>

using namespace geode::prelude;

using SLBL = StartposLevelBrowserLayer;

void SLBL::on_copy(CCObject* sender) {
    auto sender_button = static_cast<CCNode*>(sender);
    auto view_sprite = static_cast<ButtonSprite*>(
        sender_button->getChildByIndex(0)
    );

    auto main_menu = sender_button->getParent();
    auto main_layer = main_menu->getParent();
    auto level_cell = static_cast<LevelCell*>(main_layer->getParent());

    GJGameLevel* copying_from = nullptr;
    GJGameLevel* copying_to = nullptr;

    if (view_sprite->m_caption == "Copy from") {
        copying_from = level_cell->m_level;
        copying_to = this->m_return_to;
    } else {
        copying_from = this->m_return_to;
        copying_to = level_cell->m_level;
    }

    // You'd want to go to the level you're copying to right?
    this->m_return_to = copying_to;

    auto copying_from_string = LevelStringExt(copying_from->m_levelString);
    auto copying_to_string = LevelStringExt(copying_to->m_levelString);
    
    if (copying_from_string.is_empty()) {
        Notification::create(
            fmt::format("{} is an empty level", copying_from->m_levelName),
            NotificationIcon::Error,
            2
        )->show();
        replace_scene_with_fade(EditLevelLayer::scene(this->m_return_to));

        return;
    } 
    
    if (copying_to_string.is_empty()) {
        Notification::create(
            fmt::format("{} is an empty level", copying_to->m_levelName),
            NotificationIcon::Error,
            2
        )->show();
        replace_scene_with_fade(EditLevelLayer::scene(this->m_return_to));

        return;
    }
    
    auto startposes = copying_from_string.get_objects(31); // startpos id

    if (startposes.empty()) {
        Notification::create(
            fmt::format("{} has no startposes", copying_from->m_levelName),
            NotificationIcon::Warning,
            2
        )->show();
        replace_scene_with_fade(EditLevelLayer::scene(this->m_return_to));

        return;
    }

    copying_to_string.insert_objects(startposes);
    copying_to->m_levelString = copying_to_string.get_compressed();

    LocalLevelManager::get()->save(false);

    Notification::create(
        fmt::format(
            "Copied {} startpos(es) from {} to {}", 
            startposes.size(), 
            copying_from->m_levelName,
            copying_to->m_levelName
        ),
        NotificationIcon::Success,
        2
    )->show();

    replace_scene_with_fade(EditLevelLayer::scene(this->m_return_to));
}

void SLBL::change_button(CCMenuItemSpriteExtra* button) { 
    auto view_sprite = static_cast<ButtonSprite*>(
        button->getChildByIndex(0)
    );

    switch (this->m_type) {
        case SLBLType::SavedCopyFrom:
        case SLBLType::CreatedCopyFrom:
            view_sprite->setString("Copy from");
            button->setTarget(this, menu_selector(SLBL::on_copy));
            break;
        default:
            view_sprite->setString("Copy to");
            button->setTarget(this, menu_selector(SLBL::on_copy));
            break;
    } 
}

void SLBL::update_layer(CCObject* sender) {
    if (sender != nullptr) {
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
    auto table_view = list_view->getChildByIndex(0);
    auto level_cells = table_view->getChildByIndex(0);

    for (auto* level_cell : level_cells->getChildrenExt<LevelCell>()) {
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
        // show swap button only when startpos button is clicked from created levels
        case SLBLType::CreatedCopyToSwapButton: {
            auto search_object = GJSearchObject::create(
                SearchType::MyLevels
            );
            if (!LevelBrowserLayer::init(search_object)) return false;

            auto callback = [return_to](CCObject *) {
                auto scene = StartposCopyFromLayer::scene(return_to);
                replace_scene_with_fade(scene);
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

        /* saved-menu and new-levels-menu contain the list switch button,
          clicking that would obviously break the mod. we clear all children
          because it includes the benefit of also removing the delete button
          and new level button */

        case SLBLType::SavedCopyFrom: {
            auto search_object = GJSearchObject::create(
                SearchType::SavedLevels
            );
            if (!LevelBrowserLayer::init(search_object)) return false;

            this->getChildByID("saved-menu")->removeAllChildren();

            break;
        }
        default: {
            auto search_object = GJSearchObject::create(
                SearchType::MyLevels
            );
            if (!LevelBrowserLayer::init(search_object)) return false;

            this->getChildByID("new-level-menu")->removeAllChildren();

            break;
        }
    }

    this->m_return_to = return_to; /* Which level to go to after aborting, 
                                     by default it is whatever level the
                                     startpos button was clicked on. */

    this->m_challenge = challenge; /* LevelInfoLayer has an extra parameter 
                                    along with gjgamelevel, so in a case where
                                    startpos button is clicked on an event
                                    level/weekly demon/daily, we save that 
                                    value to return to it properly */
    this->m_type = type;

    SLBL::update_layer(nullptr); /* Change title and the view buttons to 
                                          reflect action. Ex: copy from/copy to */

    /* change the next and previous page buttons's callback to also update
       the layer cuz the state is not retained */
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

void SLBL::keyBackClicked() {
    switch (this->m_type) {    
        case SLBLType::CreatedCopyToSwapButton: {
            auto scene = EditLevelLayer::scene(this->m_return_to);
            replace_scene_with_fade(scene);
            break;
        }
            
        /*this slbltype is only when the startpos button is clicked from 
          levelinfolayer*/
        case SLBLType::CreatedCopyTo: {
            auto scene = LevelInfoLayer::scene(
                this->m_return_to, 
                this->m_challenge
            );
            replace_scene_with_fade(scene);
            break;
        }
        /*When you're in one of the "copy from" slbl's, maybe you selected
          the wrong option so it takes you back to the select again*/
        default:
            auto scene = StartposCopyFromLayer::scene(this->m_return_to);
            replace_scene_with_fade(scene);
            break;
    }
}

void SLBL::onBack_updated(CCObject* sender) {
    this->keyBackClicked();
}

// Standard patterns (i think) in geometry dash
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

