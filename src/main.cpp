
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/EndLevelLayer.hpp>

using namespace geode::prelude;

// NEW BEST MESSAGE
class $modify(CustomMessagesPlayLayer, PlayLayer) {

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

        label->setScale(0.85f);
        label->setOpacity(255);

        this->addChild(label, 101);

        label->runAction(CCSequence::create(
            CCDelayTime::create(1.5f),
            CCFadeOut::create(0.5f),
            CCRemoveSelf::create(),
            nullptr
        ));
    }
};

// LEVEL COMPLETED MESSAGE
class $modify(CustomMessagesEndLayer, EndLevelLayer) {

    char const* getEndText() {

        static std::string customMessage;

        customMessage =
            Mod::get()->getSettingValue<std::string>(
                "level-completed-message"
            );

        if (customMessage.empty())
            return EndLevelLayer::getEndText();

        return customMessage.c_str();
    }
};
