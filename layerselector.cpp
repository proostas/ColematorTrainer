#include "layerselector.h"

LayerSelector::LayerSelector(QWidget *parent, bool includingAll)
    : QComboBox{parent},
    m_includingAll{includingAll}
{
    if (includingAll)
        addItem("All layers");

    addItem("English");
    addItem("Russian");
    addItem("Navigation");
    addItem("Number");
    addItem("Symbol");
    addItem("Function");
    addItem("Function2");
    addItem("Mouse");
    addItem("Button");
    addItem("Media");
    addItem("Bluetooth");

    connect(this, &QComboBox::activated, this, [this](int index) {
        if (m_includingAll)
            index--;

        emit layerActivated(index);
    });
}

int LayerSelector::currentLayer() const
{
    int index = currentIndex();
    if (m_includingAll)
        index--;

    return index;
}

void LayerSelector::setCurrentLayer(int index)
{
    if (m_includingAll)
        index++;

    setCurrentIndex(index);
}
