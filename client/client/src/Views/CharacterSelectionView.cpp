#include "Views/CharacterSelectionView.h"

#include <QPainter>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QFile>

#include <stdexcept>


nlohmann::json loadCharactersConfig() {
    QFile file(":/config/characterConfig.json");

    if (!file.open(QIODevice::ReadOnly)) {
        throw std::runtime_error("Cannot open characters.json");
    }

    QByteArray data = file.readAll();

    return nlohmann::json::parse(
        data.constData(),
        data.constData() + data.size()
    );
}

namespace client::views {
    CharacterSelectionView::CharacterSelectionView(QWidget* parent) : BaseView(parent), _background(":/images/login_background.png") {
        auto charactersConfig = loadCharactersConfig();

        if (!charactersConfig.is_array()) {
            throw std::runtime_error("Characters configuration must be an array");
        }

        QFile styleFile(":/styles/character_selection.qss");

        if (styleFile.open(QIODevice::ReadOnly)) {
            setStyleSheet(QString::fromUtf8(styleFile.readAll()));
        }

        auto* root = new QVBoxLayout(this);
        root->setAlignment(Qt::AlignCenter);

        auto* panel = new QFrame(this);
        panel->setObjectName("selectionPanel");
        panel->setFixedWidth(850);

        auto* panelLayout = new QVBoxLayout(panel);
        panelLayout->setContentsMargins(30, 25, 30, 25);
        panelLayout->setSpacing(24);

        auto* title = new QLabel("Choose Character", panel);
        title->setObjectName("selectionTitle");
        title->setAlignment(Qt::AlignCenter);

        panelLayout->addWidget(title);

        auto* charactersLayout = new QHBoxLayout();
        charactersLayout->setSpacing(20);

        for (const auto& character : charactersConfig) {
            charactersLayout->addWidget(
                createCharacterCard(character)
            );
        }

        panelLayout->addLayout(charactersLayout);

        root->addWidget(panel, 0, Qt::AlignCenter);
    }

    QFrame* CharacterSelectionView::createCharacterCard(
        const nlohmann::json& character
    ) {
        const int id = character.at("id").get<int>();

        const double speed = character.value("speed", 0.0);
        const double jumpSpeed = character.value("jumpSpeed", 0.0);
        const int health = character.value("health", 0);

        const QString previewPath = QString::fromStdString(
            character.value("preview", std::string{})
        );

        auto* card = new QFrame();
        card->setObjectName("characterCard");
        card->setMinimumWidth(250);

        auto* layout = new QVBoxLayout(card);
        layout->setContentsMargins(20, 20, 20, 20);
        layout->setSpacing(12);

        auto* name = new QLabel(
            QString("Character %1").arg(id)
        );
        name->setObjectName("characterName");
        name->setAlignment(Qt::AlignCenter);

        layout->addWidget(name);

        auto* preview = new QLabel();
        preview->setObjectName("characterPreview");
        preview->setFixedSize(180, 150);
        preview->setAlignment(Qt::AlignCenter);

        QPixmap pixmap(previewPath);

        if (!pixmap.isNull()) {
            preview->setPixmap(
                pixmap.scaled(
                    preview->size(),
                    Qt::KeepAspectRatio,
                    Qt::SmoothTransformation
                )
            );
        } else {
            preview->setText("No Preview");
        }

        layout->addWidget(
            preview, 0, Qt::AlignCenter
        );

        auto addStat = [&](const QString& text) {
            auto* label = new QLabel(text);
            label->setObjectName("characterStat");
            label->setAlignment(Qt::AlignCenter);
            layout->addWidget(label);
        };

        addStat(
            QString("Speed: %1").arg(speed)
        );

        addStat(
            QString("Jump Speed: %1").arg(jumpSpeed)
        );

        addStat(
            QString("Health: %1").arg(health)
        );

        layout->addStretch();

        auto* selectButton = new QPushButton("Select");
        selectButton->setObjectName("selectButton");
        selectButton->setMinimumHeight(42);

        connect(
            selectButton,
            &QPushButton::clicked,
            this,
            [this, id, speed, jumpSpeed, health]() {
                emit characterSelected(id, speed, jumpSpeed, health);
            }
        );

        layout->addWidget(selectButton);

        return card;
    }

    void CharacterSelectionView::paintEvent(QPaintEvent* event) {
        Q_UNUSED(event);

        QPainter painter(this);

        if (!_background.isNull()) {
            painter.drawPixmap(rect(), _background);
        }
    }
}

