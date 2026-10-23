#include "Views/BaseView.h"

namespace client::views {

    BaseView::BaseView(QWidget* parent): QWidget(parent) {}

    void BaseView::activate() {
        show();
        setFocus();
    }

    void BaseView::deactivate() { }

    void BaseView::showOverlay(views::OverlayId overlayId) {
        Q_UNUSED(overlayId);
    }

    void BaseView::hideOverlay() {}

    void BaseView::setInputEnabled(bool enabled) {
        _inputEnabled = enabled;
    }

}