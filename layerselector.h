#ifndef LAYERSELECTOR_H
#define LAYERSELECTOR_H

#include <QComboBox>

class LayerSelector : public QComboBox
{
    Q_OBJECT
public:
    LayerSelector(QWidget *parent = nullptr, bool includingAll = false);
    int currentLayer() const;

signals:
    void layerActivated(int layer);

private:
    bool m_includingAll;
};

#endif // LAYERSELECTOR_H
