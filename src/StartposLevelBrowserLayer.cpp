/* 
Hi geode devs, my mod was rejected for being vibecoded but that is not true, I used some AI
assistance for some things I didn't know yes, but everything is typed out and put together by me.

A reason I suspect is the lack of comments, when I was younger I watched a code aesthetic video on why
comments were bad so I tried to make my code self documenting (on hindsight, i failed)

getChildByIndex() usage is because there was no node ids, tags, field member variables available.
*/

#include <StartposLevelBrowserLayer.hpp>
#include <StartposCopyFromLayer.hpp>
#include <LevelStringUtils.hpp>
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

    // You would want to return to level you copied the startposes to right?
    this->m_return_to = copying_to;

    auto copying_from_string = LevelStringUtils::decompress_level_string(
        copying_from->m_levelString
    );
    auto copying_to_string = LevelStringUtils::decompress_level_string(
         copying_to->m_levelString
    );
    
    if (copying_from_string.empty()) {
        Notification::create(
            std::format("{} is an empty level", copying_from->m_levelName),
            NotificationIcon::Error,
            2
        )->show();
        replace_scene(EditLevelLayer::scene(this->m_return_to));

        return;
    } 
    
    if (copying_to_string.empty()) {
        Notification::create(
            std::format("{} is an empty level", copying_to->m_levelName),
            NotificationIcon::Error,
            2
        )->show();
        replace_scene(EditLevelLayer::scene(this->m_return_to));

        return;
    }
    
    auto startposes = LevelStringUtils::get_objects_of_id(
        copying_from_string,
        "31" // Startpos object id
    );

    if (startposes.empty()) {
        Notification::create(
            std::format("{} has no startposes", copying_from->m_levelName),
            NotificationIcon::Warning,
            2
        )->show();
        replace_scene(EditLevelLayer::scene(this->m_return_to));

        return;
    }

    for (auto startpos: startposes) {
        copying_to_string.append(startpos);
    }

    copying_to->m_levelString = LevelStringUtils::compress_level_string(
        copying_to_string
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

    replace_scene(EditLevelLayer::scene(this->m_return_to));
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

        /*saved-menu and new-levels-menu contain the list switch button,
          clicking that would obviously break the mod. we clear all children
          because it includes the benefit of also removing the delete button
          and new level button*/

        case SLBLType::SavedCopyFrom: {
            if (!init_lbl_savedlevels(this)) return false;
            this->getChildByID("saved-menu")->removeAllChildren();

            break;
        }
        default: {
            if (!init_lbl_mylevels(this)) return false;
            this->getChildByID("new-level-menu")->removeAllChildren();

            break;
        }
    }

    this->m_return_to = return_to; /*Which level to go to after aborting, 
                                     by default it is whatever level the
                                     startpos button was clicked on.*/

    this->m_challenge = challenge; /*LevelInfoLayer has an extra parameter 
                                    along with gjgamelevel, so in a case where
                                    startpos button is clicked on an event
                                    level/weekly demon/daily, we save that 
                                    value to return to it properly*/
    this->m_type = type;

    SLBL::update_layer(nullptr); /*Change title and the view buttons to 
                                          reflect action. Ex: copy from/copy to*/

    /*change the next and previous page buttons's callback to also update
       the layer cuz the state is not retained*/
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

    /*using seperate function because keyBackClicked needs to be overrided,
      meaning that cannot add a sender argument that is required for an 
      button*/
    back_button->setTarget(this, menu_selector(SLBL::onBack_updated));

    return true;
}

void SLBL::keyBackClicked() {
    switch (this->m_type) {    
        case SLBLType::CreatedCopyToSwapButton:
            replace_scene(EditLevelLayer::scene(this->m_return_to));
            break;

        /*this slbltype is only when the startpos button is clicked from 
          levelinfolayer*/
        case SLBLType::CreatedCopyTo:
            replace_scene(LevelInfoLayer::scene(
                this->m_return_to, 
                this->m_challenge
            ));
            break;

        /*When you're in one of the "copy from" slbl's, maybe you selected
          the wrong option so it takes you back to the select again*/
        default:
            replace_scene(StartposCopyFromLayer::scene(this->m_return_to));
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

