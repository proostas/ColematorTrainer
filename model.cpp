#include "model.h"
#include <algorithm>
#include <random>
#include <QDebug>
#include <QStandardPaths>
#include <QFile>
#include <QTextStream>
#include <QDateTime>

Key::Key()
    : symbol{},
      checkSymbol{},
      used{false},
      tested{false},
      disclosed{false},
      correct{false}
{

}

Key::Key(QString symbol, QString checkSymbol, bool tested = true)
    : symbol{symbol},
      checkSymbol{checkSymbol},
      used{true},
      tested{tested},
      disclosed{false},
      correct{false}
{

}

QString Key::styleSheet(StyleType type)
{
    QString styleString{"color: rgb(255, 255, 255);"};

    switch (type) {
    case Unused:
        styleString += "background-color: rgb(100, 100, 100);";
        break;
    case Used:
        styleString += "background-color: rgb(142, 142, 147);";
        break;
    case Tested:
        styleString += "background-color: rgb(78, 132, 196);";
        break;
    case Correct:
        styleString += "background-color: rgb(72, 148, 106);";
        break;
    case Incorrect:
        styleString += "background-color: rgb(204, 82, 82);";
        break;
    }

    return styleString;
}

void Key::reset()
{
    disclosed = false;
    correct = false;
}

Model::Model(QObject *parent)
    : QObject{parent},
      data{{
        { // English
         Key{}, Key{"Q", "q"}, Key{"W", "w"}, Key{"F", "f"}, Key{"P", "p"}, Key{"B", "b"},
            Key{"J", "j"}, Key{"L", "l"}, Key{"U", "u"}, Key{"Y", "y"}, Key{"'", "'"}, Key{},
         Key{}, Key{"A", "a"}, Key{"R", "r"}, Key{"S", "s"}, Key{"T", "t"}, Key{"G", "g"},
            Key{"M", "m"}, Key{"N", "n"}, Key{"E", "e"}, Key{"I", "i"}, Key{"O", "o"}, Key{},
         Key{}, Key{"Z", "z"}, Key{"X", "x"}, Key{"C", "c"}, Key{"D", "d"}, Key{"V", "v"},
            Key{"K", "k"}, Key{"H", "h"}, Key{",", ","}, Key{".", "."}, Key{"/", "/"}, Key{},
         Key{"DEL", ""}, Key{"BSPC", "\u007F"}, Key{"RET", "\r"},
            Key{"TAB", "\t"}, Key{"SPC", " "}, Key{"ESC", "\u001B"}
        },
        { // Russian
         Key{"Ë", "ё"}, Key{"Ц", "ц"}, Key{"ь/ъ", "ь"}, Key{"Я", "я"}, Key{",/?", ","}, Key{"./!", "."},
            Key{"З", "з"}, Key{"В", "в"}, Key{"К", "к"}, Key{"Д", "д"}, Key{"Ч", "ч"}, Key{"Ш", "ш"},
         Key{"Ь/Ъ", "Ь"}, Key{"У", "у"}, Key{"И", "и"}, Key{"Е", "е"}, Key{"О", "о"}, Key{"А", "а"},
            Key{"Л", "л"}, Key{"Н", "н"}, Key{"Т", "т"}, Key{"С", "с"}, Key{"Р", "р"}, Key{"Й", "й"},
         Key{}, Key{"Ф", "ф"}, Key{"Э", "э"}, Key{"Х", "х"}, Key{"Ы", "ы"}, Key{"Ю", "ю"},
            Key{"Б", "б"}, Key{"М", "м"}, Key{"П", "п"}, Key{"Г", "г"}, Key{"Ж", "ж"}, Key{"Щ", "щ"},
         Key{"DEL", ""}, Key{"BSPC", "\u007F"}, Key{"RET", "\r"},
            Key{"TAB", "\t"}, Key{"SPC", " "}, Key{"ESC", "\u001B"}
        },
        { // Navigation
         Key{}, Key{"ESC", "q"}, Key{"CAPS", "w"}, Key{"LANG", "f"}, Key{}, Key{"C^B", "b"},
            Key{"PG_UP", "j"}, Key{"HOME", "l"}, Key{"UP", "u"}, Key{"END", "y"}, Key{"INS", "'"}, Key{},
         Key{}, Key{"GUI", "a"}, Key{"ALT", "r"}, Key{"SHFT", "s"}, Key{"CTRL", "t"}, Key{"BTN", "g"},
            Key{"PG_DN", "m"}, Key{"LEFT", "n"}, Key{"DOWN", "e"}, Key{"RIGHT", "i"}, Key{"DEL", "o"}, Key{},
         Key{}, Key{}, Key{}, Key{}, Key{}, Key{},
            Key{}, Key{"CWRD", "h"}, Key{"RET", ","}, Key{"MENU", "."}, Key{}, Key{},
         Key{}, Key{"(O)", "", false}, Key{},
            Key{"TAB", "\t"}, Key{"SPC", " "}, Key{}
        },
        { // Number
         Key{}, Key{"[/{", "q"}, Key{"7/(", "w"}, Key{"8/*", "f"}, Key{"9/)", "p"}, Key{"]/}", "b"},
            Key{"C^B", "j"}, Key{",", "l"}, Key{"SPC", "u"}, Key{".", "y"}, Key{"ESC", "'"}, Key{},
         Key{}, Key{";/:", "a"}, Key{"4/^", "r"}, Key{"5/%", "s"}, Key{"6/$", "t"}, Key{"=/+", "g"},
            Key{"BSPC", "m"}, Key{"CTRL", "n"}, Key{"SHFT", "e"}, Key{"ALT", "i"}, Key{"GUI", "o"}, Key{},
         Key{}, Key{"`/~", "z"}, Key{"1/!", "x"}, Key{"2/@", "c"}, Key{"3/#", "d"}, Key{"\\/|", "v"},
            Key{}, Key{}, Key{"RET", ","}, Key{}, Key{"/", "/"}, Key{},
         Key{"./,", ""}, Key{"0/&", "\u007F"}, Key{"-/_", "\r"},
            Key{}, Key{"(O)", "", false}, Key{}
        },
        { // Symbol
         Key{}, Key{"{/[", "q"}, Key{"(/7", "w"}, Key{"*/8", "f"}, Key{")/9", "p"}, Key{"}/]", "b"},
            Key{"C^B", "j"}, Key{",", "l"}, Key{"SPC", "u"}, Key{".", "y"}, Key{"ESC", "'"}, Key{},
         Key{}, Key{":/;", "a"}, Key{"^/4", "r"}, Key{"%/5", "s"}, Key{"$/6", "t"}, Key{"+/=", "g"},
            Key{"BSPC", "m"}, Key{"CTRL", "n"}, Key{"SHFT", "e"}, Key{"ALT", "i"}, Key{"GUI", "o"}, Key{},
         Key{}, Key{"~/`", "z"}, Key{"!/1", "x"}, Key{"@/2", "c"}, Key{"#/3", "d"}, Key{"|/\\", "v"},
            Key{}, Key{}, Key{"RET", ","}, Key{}, Key{"/", "/"}, Key{},
         Key{",/.", ""}, Key{"&/0", "\u007F"}, Key{"_/-", "\r"},
            Key{"(O)", "", false}, Key{}, Key{}
        },
        { // Function
         Key{}, Key{"F12", "q"}, Key{"F7", "w"}, Key{"F8", "f"}, Key{"F9", "p"}, Key{"PSCR", "b"},
            Key{}, Key{}, Key{"FN2", "u"}, Key{}, Key{"ESC", "'"}, Key{},
         Key{}, Key{"F11", "a"}, Key{"F4", "r"}, Key{"F5", "s"}, Key{"F6", "t"}, Key{"SLCK", "g"},
            Key{}, Key{"CTRL", "n"}, Key{"SHFT", "e"}, Key{"ALT", "i"}, Key{"GUI", "o"}, Key{},
         Key{}, Key{"F10", "z"}, Key{"F1", "x"}, Key{"F2", "c"}, Key{"F3", "d"}, Key{"PAUS", "v"},
            Key{}, Key{}, Key{}, Key{}, Key{}, Key{},
         Key{}, Key{"BSPC", "\u007F"}, Key{"RET", "\r"},
            Key{}, Key{}, Key{"(O)", "", false}
        },
        { // Function2
         Key{}, Key{"F24", "q"}, Key{"F17", "w"}, Key{"F18", "f"}, Key{"F19", "p"}, Key{},
            Key{}, Key{}, Key{"(O)", "u", false}, Key{}, Key{}, Key{},
         Key{}, Key{"F23", "a"}, Key{"F14", "r"}, Key{"F15", "s"}, Key{"F16", "t"}, Key{},
            Key{}, Key{"CTRL", "n"}, Key{"SHFT", "e"}, Key{"ALT", "i"}, Key{"GUI", "o"}, Key{},
         Key{}, Key{"F20", "z"}, Key{"F21", "x"}, Key{"F22", "c"}, Key{"F13", "d"}, Key{},
            Key{}, Key{}, Key{}, Key{}, Key{}, Key{},
         Key{}, Key{}, Key{},
            Key{}, Key{}, Key{"(O)", "", false}
        },
        { // Mouse layer (the keyboard must be switched to Russian layer to practice)
         Key{"REDO1", "ё"}, Key{"ESC", "ц"}, Key{"CUT", "ь"}, Key{"COPY", "я"}, Key{"PASTE", ","}, Key{"UNDO", "."},
            Key{"SC_UP", "з"}, Key{"SC_LT", "в"}, Key{"MV_UP", "к"}, Key{"SC_RT", "д"}, Key{"ALL", "ч"}, Key{},
         Key{"REDO2", "Ь"}, Key{"GUI", "у"}, Key{"ALT", "и"}, Key{"SHFT", "е"}, Key{"CTRL", "о"}, Key{"FAST", "а"},
            Key{"SC_DN", "л"}, Key{"MV_LT", "н"}, Key{"MV_DN", "т"}, Key{"MV_RT", "с"}, Key{"DEL", "р"}, Key{},
         Key{}, Key{}, Key{}, Key{}, Key{}, Key{"SLOW", "ю"},
            Key{"BSPC", "б"}, Key{"SPC", "м"}, Key{"RET", "п"}, Key{"MB4", "г"}, Key{"MB5", "ж"}, Key{},
         Key{}, Key{}, Key{"(O)", "", false},
            Key{"RCLK", "\t"}, Key{"LCLK", " "}, Key{"MCLK", "\u001B"}
        },
        { // Button
         Key{"REDO1", "ё"}, Key{"ESC", "ц"}, Key{"CUT", "ь"}, Key{"COPY", "я"}, Key{"PASTE", ","}, Key{"UNDO", "."},
            Key{}, Key{}, Key{}, Key{}, Key{}, Key{},
         Key{"REDO2", "Ь"}, Key{"GUI", "у"}, Key{"ALT", "и"}, Key{"SHFT", "е"}, Key{"CTRL", "о"}, Key{"UTOG", "а"},
            Key{}, Key{}, Key{}, Key{}, Key{}, Key{},
         Key{}, Key{}, Key{}, Key{}, Key{"DEL", "ы"}, Key{"ALL", "ю"},
            Key{}, Key{}, Key{}, Key{}, Key{}, Key{},
         Key{"MCLK", ""}, Key{"LCLK", "\u007F"}, Key{"RCLK", "\r"},
            Key{}, Key{}, Key{}
        },
        { // Media
         Key{}, Key{}, Key{}, Key{}, Key{}, Key{},
            Key{"STOP", "j"}, Key{"P/P", "l"}, Key{"VOL+", "u"}, Key{}, Key{}, Key{},
         Key{}, Key{}, Key{}, Key{}, Key{}, Key{},
            Key{}, Key{"<<", "n"}, Key{"VOL-", "e"}, Key{">>", "i"}, Key{"LOCK", "o"}, Key{},
         Key{}, Key{}, Key{}, Key{}, Key{}, Key{},
            Key{}, Key{}, Key{"MUTE", ","}, Key{}, Key{}, Key{},
         Key{"(O)", "", false}, Key{}, Key{},
            Key{}, Key{"KRPT", " "}, Key{}
        },
        { // Bluetooth
         Key{}, Key{}, Key{}, Key{"BLE", "f"}, Key{"USB", "p"}, Key{},
            Key{}, Key{}, Key{}, Key{}, Key{}, Key{},
         Key{}, Key{"BT0", "a"}, Key{"BT1", "r"}, Key{"BT2", "s"}, Key{"BT3", "t"}, Key{"BT4", "g"},
            Key{}, Key{}, Key{}, Key{}, Key{}, Key{},
         Key{}, Key{"DC0", "z"}, Key{"DC1", "x"}, Key{"DC2", "c"}, Key{"DC3", "d"}, Key{"DC4", "v"},
            Key{}, Key{}, Key{}, Key{}, Key{}, Key{},
         Key{}, Key{}, Key{},
            Key{"(O)", "", false}, Key{"(O)", "", false}, Key{}
        },
    }},
    currentLayerIndex{UnknownLayer},
    currentKeyIndex{-1},
    available{},
    timer{},
    elapsedMs{}
{
    available.reserve(42);
}

void Model::setCurrentLayerIndex(Layer layer)
{
    if (currentLayerIndex == layer)
        return;

    if (currentLayerIndex != UnknownLayer) {
        for (Key &k : data[currentLayerIndex]) {
            k.reset();
        }
    }
    
    currentLayerIndex = layer;
    reset();
}

void Model::reset()
{
    currentKeyIndex = -1;
    available.clear();

    int i{};
    for (Key &k : data[currentLayerIndex]) {
        k.reset();
        if (k.tested) {
            available.push_back(i);
        }
        i++;
    }

    std::random_device rd;
    std::mt19937 g(rd());

    std::shuffle(available.begin(), available.end(), g);
}

QString Model::requiredPhysicalLayout(Layer layer)
{
    switch (layer) {
    case English:
    case Navigation:
    case Number:
    case Symbol:
    case Function:
    case Function2:
    case Media:
    case Bluetooth:
        return "English";
    default:
        return "Russian";
    }
}

QString Model::layerName(Layer layer)
{
    return QVariant::fromValue(layer).toString();
}

Key Model::key(int index) const
{
    return data[currentLayerIndex][index];
}

Key Model::currentKey() const
{
    return data[currentLayerIndex][currentKeyIndex];
}

bool Model::hasNext() const
{
    return !available.empty();
}

bool Model::isRunning() const
{
    return currentKeyIndex != -1;
}

int Model::advance()
{
    if (hasNext()) {
        currentKeyIndex = std::move(available.back());
        available.pop_back();
    } else {
        elapsedMs = timer.elapsed();
        logResults();
        currentKeyIndex = -1;
    }
    return currentKeyIndex;
}

void Model::discloseCurrentKey()
{
    data[currentLayerIndex][currentKeyIndex].disclosed = true;
}

void Model::approveCurrentKey()
{
    data[currentLayerIndex][currentKeyIndex].correct = true;
}

void Model::start()
{
    timer.start();
}

bool Model::flipTheAnswer(int index)
{
    if (!data[currentLayerIndex][index].disclosed)
        return false;

    data[currentLayerIndex][index].correct = !data[currentLayerIndex][index].correct;
    return true;
}

std::pair<int, QStringList> Model::countMistakes() const
{
    int counter{};
    QStringList wrongSymbols{};
    for (Key const &k : data[currentLayerIndex]) {
        if (k.tested && !k.correct) {
            wrongSymbols.append(k.symbol);
            counter++;
        }
    }

    return {counter, wrongSymbols};
}

void Model::logResults()
{
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (path.isEmpty())
        return;

    QFile file{QString{"%1/sessions.log"}.arg(path)};
    if (!file.open(QIODeviceBase::WriteOnly|QIODeviceBase::Append|QIODevice::Text))
    {
        return;
    }

    QTextStream output{&file};
    output << QString{"%1\t%2\t%3\t%4\t%5\n"}
        .arg(QDateTime::currentDateTime().toString(Qt::ISODateWithMs))
        .arg(static_cast<int>(currentLayerIndex))
        .arg(QVariant::fromValue(currentLayerIndex).toString())
        .arg(elapsedMs)
        .arg(countMistakes().first);
}

