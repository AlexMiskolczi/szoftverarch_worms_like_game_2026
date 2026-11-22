#pragma once

#include <QFrame>
#include <QPixmap>
#include <QWidget>
#include <QVBoxLayout>
#include <nlohmann/json.hpp>
#include "BaseView.h"

namespace client::views {
    class CharacterSelectionView : public BaseView {
        Q_OBJECT

    public:
        explicit CharacterSelectionView(QWidget* parent = nullptr);

        ViewId viewId() const override {
            return ViewId::CharacterSelection;
        }

        signals:
            void characterSelected(
                int characterId,
                float speed,
                float jumpSpeed,
                float health
            );

    protected:
        void paintEvent(QPaintEvent* event) override;

    private:
        QFrame* createCharacterCard(const nlohmann::json& character);
        QPixmap _background;
    };
}

