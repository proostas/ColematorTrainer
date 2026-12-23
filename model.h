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
    enum Layer {
        UnknownLayer = -1,
        English,
        Russian,
        Navigation,
        Number,
        Symbol,
        Function,
        Function2,
        Mouse,
        Button,
        Media,
        Bluetooth
    };
    Q_ENUM(Layer)

    Model(QObject *parent = nullptr);
    void setCurrentLayerIndex(Layer layer);
    void reset();
    static QString requiredPhysicalLayout(Layer layer);
    static QString layerName(Layer layer);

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

    std::array<std::array<Key, 42>, 11> data;
    Layer currentLayerIndex;
    int currentKeyIndex;
    std::vector<int> available;
    QElapsedTimer timer;
    qint64 elapsedMs;
};

#endif // MODEL_H
