#ifndef SESSIONSDIALOG_H
#define SESSIONSDIALOG_H

#include <QDialog>
#include "sessionsmodel.h"

class SessionsDialog : public QDialog
{
    Q_OBJECT
public:
    SessionsDialog(std::vector<Session> sessions, QWidget *parent = nullptr);
};

#endif // SESSIONSDIALOG_H
