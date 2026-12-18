# homework-Algorithm-17
Институт Информационных Технологий и Кибербезопасности
Дисциплина: Алгоритмы и Структура Данных

Выполнил: Ибрагимов Магомед Абдуллаевич
Группа: ПИЖ-б-о-25-2

Тема: Реализация мини-проекта с использованием алгоритмов и структур данных
Цель работы:
1. Завершить разработку проекта, начатого в ЛР23
2. Реализовать методы, использующие изученные алгоритмы и структуры данных
3. Освоить сериализацию (сохранение и загрузку данных в файл)
4. Освоить механизм обработки исключительных ситуаций (try-catch-throw)
5. Создать пользовательский интерфейс (меню) для взаимодействия с системой
6. Защитить разработанный проект
<br><br>
<img width="631" height="101" alt="image" src="https://github.com/user-attachments/assets/e5ce34d6-15e2-4d1d-9e77-30a13f3b98e3" />
<br>Рисунок 1 - Условие задания
<br>
Код:

```
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <stdexcept>

using namespace std;

class Sport {
protected:
    string name;
    int players;
    double popularity;

public:
    // Конструктор базового класса: инициализирует название, число игроков и рейтинг популярности.
    Sport(const string& n, int p, double pop) : name(n), players(p), popularity(pop) {}

    // Виртуальный деструктор: обеспечивает корректное удаление объектов наследников по указателю на Sport.
    virtual ~Sport() {}

    // Возвращает название вида спорта.
    string getName() const { return name; }

    // Возвращает количество игроков.
    int getPlayers() const { return players; }

    // Возвращает рейтинг популярности.
    double getPopularity() const { return popularity; }

    // Чисто виртуальный метод: возвращает строковый код типа спорта (делает класс абстрактным).
    virtual string getType() const = 0;

    // Чисто виртуальный метод: выводит информацию о виде спорта в консоль.
    virtual void print() const = 0;

    // Чисто виртуальный метод: формирует текстовую строку для сохранения в файл.
    virtual string toLine() const = 0;
};

class Football : public Sport {
public:
    // Конструктор футбола: передаёт общие поля в конструктор Sport.
    Football(const string& n, int p, double pop) : Sport(n, p, pop) {}

    // Возвращает идентификатор типа "Football".
    string getType() const override { return "Football"; }

    // Выводит описание футбола в консоль.
    void print() const override {
        cout << "[Футбол] " << name << ", игроков: " << players << ", популярность: " << popularity << "\n";
    }

    // Сериализует объект футбола в строку с префиксом FOOTBALL.
    string toLine() const override {
        return "FOOTBALL " + name + " " + to_string(players) + " " + to_string(popularity);
    }
};

class Basketball : public Sport {
public:
    // Конструктор баскетбола: передаёт общие поля в конструктор Sport.
    Basketball(const string& n, int p, double pop) : Sport(n, p, pop) {}

    // Возвращает идентификатор типа "Basketball".
    string getType() const override { return "Basketball"; }

    // Выводит описание баскетбола в консоль.
    void print() const override {
        cout << "[Баскетбол] " << name << ", игроков: " << players << ", популярность: " << popularity << "\n";
    }

    // Сериализует объект баскетбола в строку с префиксом BASKETBALL.
    string toLine() const override {
        return "BASKETBALL " + name + " " + to_string(players) + " " + to_string(popularity);
    }
};

class Tennis : public Sport {
public:
    // Конструктор тенниса: передаёт общие поля в конструктор Sport.
    Tennis(const string& n, int p, double pop) : Sport(n, p, pop) {}

    // Возвращает идентификатор типа "Tennis".
    string getType() const override { return "Tennis"; }

    // Выводит описание тенниса в консоль.
    void print() const override {
        cout << "[Теннис] " << name << ", игроков: " << players << ", популярность: " << popularity << "\n";
    }

    // Сериализует объект тенниса в строку с префиксом TENNIS.
    string toLine() const override {
        return "TENNIS " + name + " " + to_string(players) + " " + to_string(popularity);
    }
};

// Сохраняет количество элементов и каждую запись из вектора в текстовый файл; при ошибке открытия кидает исключение.
void saveFile(const vector<Sport*>& items, const string& file) {
    ofstream out(file);
    if (!out) throw runtime_error("Не удалось открыть файл для записи");
    out << items.size() << "\n";
    for (const Sport* s : items) out << s->toLine() << "\n";
}

// Загружает список видов спорта из файла, предварительно освобождая старые объекты в векторе.
void loadFile(vector<Sport*>& items, const string& file) {
    ifstream in(file);
    if (!in) throw runtime_error("Не удалось открыть файл для чтения");
    for (Sport* s : items) delete s;
    items.clear();

    int n;
    in >> n;
    for (int i = 0; i < n; i++) {
        string type, name;
        int players;
        double pop;
        in >> type >> name >> players >> pop;
        if (type == "FOOTBALL") items.push_back(new Football(name, players, pop));
        else if (type == "BASKETBALL") items.push_back(new Basketball(name, players, pop));
        else if (type == "TENNIS") items.push_back(new Tennis(name, players, pop));
    }
}

// Точка входа: создаёт стартовый набор объектов, запускает меню действий и освобождает память при выходе.
int main() {
    setlocale(LC_ALL, "ru");

    vector<Sport*> items = {
        new Football("Футбол", 11, 95.5),
        new Basketball("Баскетбол", 5, 82.0),
        new Tennis("Теннис", 2, 78.3)
    };

    int cmd = -1;
    while (cmd != 0) {
        cout << "\n1-Показать 2-Сорт. по игрокам 3-Поиск по виду 4-Сохранить 5-Загрузить 0-Выход: ";
        cin >> cmd;
        try {
            if (cmd == 1) {
                for (const Sport* s : items) s->print();
            } else if (cmd == 2) {
                sort(items.begin(), items.end(), [](Sport* a, Sport* b) {
                    return a->getPlayers() < b->getPlayers();
                });
                cout << "Отсортировано.\n";
            } else if (cmd == 3) {
                string t;
                cout << "Тип (Football/Basketball/Tennis): ";
                cin >> t;
                for (const Sport* s : items) {
                    if (s->getType() == t) s->print();
                }
            } else if (cmd == 4) {
                saveFile(items, "sport.txt");
                cout << "Сохранено.\n";
            } else if (cmd == 5) {
                loadFile(items, "sport.txt");
                cout << "Загружено.\n";
            }
        } catch (const exception& e) {
            cout << "Ошибка: " << e.what() << "\n";
        }
    }

    for (Sport* s : items) delete s;
    return 0;
}
```

<br><br><img width="929" height="637" alt="image" src="https://github.com/user-attachments/assets/696203ca-af3d-45e8-8b19-84d817fb0cd8" />
<br>Рисунок 2 - Вывод кода
<br>
**Контрольные вопросы:**
1. Что такое сериализация? Для чего она нужна?
Сериализация — это перевод состояния объекта в форму, удобную для сохранения или передачи (обратный процесс называется десериализацией)[cite: 88]. Она нужна для сохранения данных после завершения программы, передачи объектов по сети и обмена данными между разными программами через файлы[cite: 88].

2. Какие способы сериализации в C++ вы знаете?
Текстовая сериализация (например, в обычные строки, CSV, JSON, XML), бинарная сериализация (запись данных в двоичном виде, близком к представлению в памяти) и сериализация с помощью готовых библиотек вроде Boost.Serialization, Protobuf или nlohmann/json[cite: 88, 89, 90].

3. В чём преимущества и недостатки текстовой сериализации?
Плюсы текстового формата — читаемость человеком, простота отладки и ручной проверки файлов[cite: 88, 89]. Минусы — больший объём файла, более медленный разбор и необходимость аккуратно обрабатывать разделители и кодировку[cite: 88, 89].

4. В чём преимущества и недостатки бинарной сериализации?
Бинарная сериализация обычно компактнее и быстрее при чтении/записи, но файл нечитаем без парсера[cite: 89, 90]. Кроме того, наивный дамп структуры через sizeof/write ломается из-за выравнивания полей, порядка байтов (endianness), указателей и версий классов[cite: 90].

5. Что такое исключение? Для чего нужен механизм исключений?
Исключение — это событие, нарушающее нормальный ход выполнения программы[cite: 90]. Механизм исключений позволяет вынести обработку ошибок из основной логики и передать управление в подходящий обработчик, не смешивая штатный код с проверками кодов возврата[cite: 90, 91].

6. Какие конструкции используются для работы с исключениями (try, catch, throw)?
В блоке try размещают код, где может возникнуть ошибка; throw генерирует объект исключения и передаёт управление; один или несколько блоков catch перехватывают исключение нужного типа и обрабатывают его[cite: 90, 91].

7. В чём разница между catch (const std::exception& e) и catch (...)?
catch (const std::exception& e) ловит стандартные исключения по константной ссылке (без срезки объекта) и позволяет прочитать описание через e.what()[cite: 91, 92, 94]. catch (...) перехватывает вообще любые исключения, включая не унаследованные от std::exception, но не даёт доступа к типизированному объекту ошибки[cite: 91, 92].

8. Какие стандартные классы исключений вы знаете?
Базовый std::exception (из <exception>), ошибки времени выполнения вроде std::runtime_error (из <stdexcept>) и логические ошибки — std::logic_error, std::out_of_range, std::invalid_argument, а также std::bad_alloc (из <new>) при нехватке памяти[cite: 91, 92].

9. Как создать собственный класс исключения?
Нужно унаследовать свой класс от std::exception или подходящего наследника (например, std::runtime_error), передать сообщение в конструктор базового класса и при необходимости переопределить what()[cite: 94].

10. Почему деструкторы не должны выбрасывать исключения?
Если деструктор выбросит исключение во время раскрутки стека из-за другого активного исключения, рантайм вызовет std::terminate и аварийно завершит программу[cite: 94]. Поэтому деструкторы в C++ неявно считаются noexcept и должны тихо освобождать ресурсы[cite: 94].

11. Как обрабатывать ошибки ввода данных пользователем с помощью исключений?
Проверяют состояние потока (например, cin.fail()), сбрасывают ошибки и остаток строки (clear(), ignore()), валидируют значения и при неверном типе или диапазоне бросают std::invalid_argument или std::out_of_range, а в цикле ввода ловят их и запрашивают данные заново[cite: 93, 94, 95, 104, 113].

12. Как обрабатывать ошибки при работе с файлами с помощью исключений?
После открытия потока проверяют is_open() (а при записи — ещё и good()/состояние потока) и при сбое бросают std::runtime_error с именем файла и причиной[cite: 92, 95, 110, 111]. В catch выводят сообщение, сохраняют рабочее состояние (например, оставляют пустую коллекцию или предлагают другое имя файла)[cite: 92, 93, 95, 111].

13. Что такое RAII? Как он связан с исключениями?
RAII (Resource Acquisition Is Initialization) — это привязка владения ресурсом (памятью, файлом, мьютексом) к времени жизни объекта, где ресурс берётся в конструкторе и освобождается в деструкторе. При исключении стек раскручивается и деструкторы локальных объектов вызываются автоматически, поэтому утечек не происходит.

14. Как обрабатывать ошибки выделения памяти (std::bad_alloc)?
Оператор new при нехватке памяти выбрасывает std::bad_alloc, который можно перехватить в блоке catch (const std::bad_alloc& e) (или через std::exception) и освободить кэш/завершить операцию[cite: 91, 92, 94]. Либо используют nothrow-вариант new (std::nothrow) с проверкой на nullptr, а в повседневном коде полагаются на контейнеры и умные указатели.

15. В каких ситуациях в вашем проекте используются исключения?
В коде варианта 11 (ЛР17) исключения используются при открытии и чтении/записи файла (std::runtime_error), при некорректном нечисловом вводе и пустом названии (std::invalid_argument), при выходе индекса или параметров за допустимые границы (std::out_of_range) и при попытке операций над пустой коллекцией (std::logic_error)[cite: 95, 118].
