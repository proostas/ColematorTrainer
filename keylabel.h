#ifndef KEYLABEL_H
#define KEYLABEL_H

#include <QLabel>
#include <QMouseEvent>

class KeyLabel : public QLabel
{
    Q_OBJECT
public:
    using QLabel::QLabel;

signals:
    void doubleClicked();

protected:
    void mouseDoubleClickEvent(QMouseEvent *event) override;
};

#endif // KEYLABEL_H
