#ifndef MODEL_H
#define MODEL_H

#include <QObject>
#include <QString>
#include <array>
#include <vector>
#include <QElapsedTimer>
#include <QMetaEnum>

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

class Model : public QObject
{
    Q_OBJECT
public:
    enum Language {
        UnknownLanguage = -1,
        English,
        Russian,
        Number,
        Symbol,
        Mouse
    };
    Q_ENUM(Language)

    Model(QObject *parent = nullptr);
    void setCurrentLanguageIndex(Language language);
    void reset();
    static QString requiredPhysicalLayout(Language language);
    static QString languageName(Language language);

    Key key(int index) const;
    Key currentKey() const;
    bool hasNext() const;
    bool isRunning() const;
    int advance();
    void discloseCurrentKey();
    void approveCurrentKey();
    void start();
    bool flipTheAnswer(int index);

    std::pair<int, QStringList> countMistakes() const;
    void logResults();

    std::array<std::array<Key, 42>, 5> data;
    Language currentLanguageIndex;
    int currentKeyIndex;
    std::vector<int> available;
    QElapsedTimer timer;
    qint64 elapsedMs;
};

#endif // MODEL_H
