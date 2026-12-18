#include "model.h"
#include <algorithm>
#include <random>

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

Model::Model()
    : data{{
        {
         Key{}, Key{"Q", "q"}, Key{"W", "w"}, Key{"F", "f"}, Key{"P", "p"}, Key{"B", "b"},
            Key{"J", "j"}, Key{"L", "l"}, Key{"U", "u"}, Key{"Y", "y"}, Key{"'", "'"}, Key{},
         Key{}, Key{"A", "a"}, Key{"R", "r"}, Key{"S", "s"}, Key{"T", "t"}, Key{"G", "g"},
            Key{"M", "m"}, Key{"N", "n"}, Key{"E", "e"}, Key{"I", "i"}, Key{"O", "o"}, Key{},
         Key{}, Key{"Z", "z"}, Key{"X", "x"}, Key{"C", "c"}, Key{"D", "d"}, Key{"V", "v"},
            Key{"K", "k"}, Key{"H", "h"}, Key{",", ","}, Key{".", "."}, Key{"/", "/"}, Key{},
         Key{"DEL", "", false}, Key{"BSPC", "", false}, Key{"RET", "", false},
            Key{"TAB", "", false}, Key{" ", "", false}, Key{"ESC", "", false}
        },
        {
         Key{"Ë", "ё"}, Key{"Ц", "ц"}, Key{"ь/ъ", "ь"}, Key{"Я", "я"}, Key{",/?", ","}, Key{"./!", "."},
            Key{"З", "з"}, Key{"В", "в"}, Key{"К", "к"}, Key{"Д", "д"}, Key{"Ч", "ч"}, Key{"Ш", "ш"},
         Key{"Ь/Ъ", "Ь"}, Key{"У", "у"}, Key{"И", "и"}, Key{"Е", "е"}, Key{"О", "о"}, Key{"А", "а"},
            Key{"Л", "л"}, Key{"Н", "н"}, Key{"Т", "т"}, Key{"С", "с"}, Key{"Р", "р"}, Key{"Й", "й"},
         Key{}, Key{"Ф", "ф"}, Key{"Э", "э"}, Key{"Х", "х"}, Key{"Ы", "ы"}, Key{"Ю", "ю"},
            Key{"Б", "б"}, Key{"М", "м"}, Key{"П", "п"}, Key{"Г", "г"}, Key{"Ж", "ж"}, Key{"Щ", "щ"},
         Key{"DEL", "", false}, Key{"BSPC", "", false}, Key{"RET", "", false},
            Key{"TAB", "", false}, Key{" ", "", false}, Key{"ESC", "", false}
        },
        {
         Key{}, Key{"[/{", "q"}, Key{"7/(", "w"}, Key{"8/*", "f"}, Key{"9/)", "p"}, Key{"]/}", "b"},
            Key{"C^B", "j"}, Key{",", "l"}, Key{"SPC", "u"}, Key{".", "y"}, Key{"ESC", "'"}, Key{},
         Key{}, Key{";/:", "a"}, Key{"4/^", "r"}, Key{"5/%", "s"}, Key{"6/$", "t"}, Key{"=/+", "g"},
            Key{"BSPC", "m"}, Key{"CTRL", "n"}, Key{"SHFT", "e"}, Key{"ALT", "i"}, Key{"META", "o"}, Key{},
         Key{}, Key{"`/~", "z"}, Key{"1/!", "x"}, Key{"2/@", "c"}, Key{"3/#", "d"}, Key{"\\/|", "v"},
            Key{}, Key{}, Key{"RET", ","}, Key{}, Key{"/", "/"}, Key{},
         Key{"./,", ""}, Key{"0/&", "\u007F"}, Key{"-/_", "\r"},
            Key{}, Key{}, Key{}
        },
        {
         Key{}, Key{"{/[", "q"}, Key{"(/7", "w"}, Key{"*/8", "f"}, Key{")/9", "p"}, Key{"}/]", "b"},
            Key{"C^B", "j"}, Key{",", "l"}, Key{"SPC", "u"}, Key{".", "y"}, Key{"ESC", "'"}, Key{},
         Key{}, Key{":/;", "a"}, Key{"^/4", "r"}, Key{"%/5", "s"}, Key{"$/6", "t"}, Key{"+/=", "g"},
            Key{"BSPC", "m"}, Key{"CTRL", "n"}, Key{"SHFT", "e"}, Key{"ALT", "i"}, Key{"META", "o"}, Key{},
         Key{}, Key{"~/`", "z"}, Key{"!/1", "x"}, Key{"@/2", "c"}, Key{"#/3", "d"}, Key{"|/\\", "v"},
            Key{}, Key{}, Key{"RET", ","}, Key{}, Key{"/", "/"}, Key{},
         Key{",/.", ""}, Key{"&/0", "\u007F"}, Key{"_/-", "\r"},
            Key{}, Key{}, Key{}
        }
    }},
    currentLanguageIndex{-1},
    currentKeyIndex{-1},
    available{},
    timer{},
    elapsedMs{}
{
    available.reserve(42);
}

void Model::setCurrentLanguageIndex(int language)
{
    if (currentLanguageIndex == language)
        return;

    if (currentLanguageIndex != -1) {
        for (Key &k : data[currentLanguageIndex]) {
            k.reset();
        }
    }

    currentLanguageIndex = language;
    reset();
}

void Model::reset()
{
    currentKeyIndex = -1;
    available.clear();

    int i{};
    for (Key &k : data[currentLanguageIndex]) {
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

Key Model::key(int index) const
{
    return data[currentLanguageIndex][index];
}

Key Model::currentKey() const
{
    return data[currentLanguageIndex][currentKeyIndex];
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
        currentKeyIndex = -1;
    }
    return currentKeyIndex;
}

void Model::discloseCurrentKey()
{
    data[currentLanguageIndex][currentKeyIndex].disclosed = true;
}

void Model::start()
{
    timer.start();
}

