#ifndef MODEL_H
#define MODEL_H

#include <QString>
#include <array>
#include <vector>
#include <QElapsedTimer>

struct Key
{
    enum StyleType {
        Unused,
        Used,
        Tested,
        Correct,
        Incorrect
    };

    Key();
    Key(QString symbol, QString checkSymbol, bool tested);
    static QString styleSheet(StyleType type);
    void reset();
    QString symbol;
    QString checkSymbol;
    bool used;
    bool tested;
    bool disclosed;
    bool correct;
};

struct Model
{
    Model();
    void setCurrentLanguageIndex(int language);
    void reset();

    Key key(int index) const;
    Key currentKey() const;
    bool hasNext() const;
    bool isRunning() const;
    int advance();
    void discloseCurrentKey();
    void start();

    std::array<std::array<Key, 42>, 4> data;
    int currentLanguageIndex;
    int currentKeyIndex;
    std::vector<int> available;
    QElapsedTimer timer;
    qint64 elapsedMs;
};

#endif // MODEL_H
