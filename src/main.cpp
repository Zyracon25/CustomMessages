#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(CustomMessagesPlayLayer, PlayLayer) {

    // CUSTOM NEW BEST MESSAGE

    void showNewBest(
        bool newReward,
        int orbs,
        int diamonds,
        bool demonKey,
        bool noRetry,
        bool noTitle
    ) {
        auto message = Mod::get()->getSettingValue<std::string>(
            "new-best-message"
        );

        bool customMessage = !message.empty();

        // Hide the original title if a custom message exists.
        PlayLayer::showNewBest(
            newReward,
            orbs,
            diamonds,
            demonKey,
            noRetry,
            noTitle || customMessage
        );

        if (!customMessage)
            return;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto label = CCLabelBMFont::create(
            message.c_str(),
            "goldFont.fnt"
        );

        if (!label)
            return;

        label->setPosition({
            winSize.width / 2.f,
            winSize.height / 2.f + 20.f
        });

        label->setScale(0.55f);

        this->addChild(label, 101);
    }


    // CUSTOM LEVEL COMPLETED MESSAGE

    void showCompleteText() {

        auto message = Mod::get()->getSettingValue<std::string>(
            "level-completed-message"
        );

        if (message.empty()) {
            PlayLayer::showCompleteText();
            return;
        }

        auto previousChildren = this->getChildren();

        unsigned int previousCount = previousChildren
            ? previousChildren->count()
            : 0;

        // Keep the original completion animation.
        PlayLayer::showCompleteText();

        auto children = this->getChildren();

        // Hide the original completion banner.
        if (children) {
            for (
                unsigned int i = previousCount;
                i < children->count();
                i++
            ) {
                auto child = children->objectAtIndex(i);

                auto sprite = typeinfo_cast<CCSprite*>(child);

                if (sprite && sprite->getZOrder() == 15) {
                    sprite->setVisible(false);
                    break;
                }
            }
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto label = CCLabelBMFont::create(
            message.c_str(),
            "goldFont.fnt"
        );

        if (!label)
            return;

        label->setPosition({
            winSize.width / 2.f,
            winSize.height / 2.f + 35.f
        });

        label->setScale(0.55f);

        this->addChild(label, 16);
    }
};
