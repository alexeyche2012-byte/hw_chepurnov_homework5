#include <iostream>
#include <string>

class Value {
public:
    enum class Type { Int, Double, Char };

private:
    Type type;

    union {
        int i;
        double d;
        char c;
    };

    Type history[10];
    size_t historySize = 0;

    // позволяет инициализировать статическое поле прямо в классе
    static inline size_t totalChanges = 0;

    // Вспомогательный метод для фиксации изменения типа
    void recordChange(Type newType) {
        if (historySize < 10) {
            history[historySize] = newType;
            ++historySize;
        }
        ++totalChanges;
    }

    // Вспомогательный метод для перевода enum в строку
    static std::string typeToString(Type t) {
        switch (t) {
            case Type::Int:    return "Int";
            case Type::Double: return "Double";
            case Type::Char:   return "Char";
        }
        return "";
    }

public:
    // Конструкторы
    Value(int v) : type(Type::Int), i(v), historySize(1) {
        history[0] = Type::Int;
    }

    Value(double v) : type(Type::Double), d(v), historySize(1) {
        history[0] = Type::Double;
    }

    Value(char v) : type(Type::Char), c(v), historySize(1) {
        history[0] = Type::Char;
    }

    // Геттер текущего типа
    Type getType() const {
        return type;
    }

    // Вывод текущего значения
    void print() const {
        switch (type) {
            case Type::Int:
                std::cout << "int: " << i << std::endl;
                break;
            case Type::Double:
                std::cout << "double: " << d << std::endl;
                break;
            case Type::Char:
                std::cout << "char: " << c << std::endl;
                break;
        }
    }

    // Преобразования
    void toDouble() {
        if (type == Type::Double) return;

        if (type == Type::Int) {
            d = static_cast<double>(i);
        } else if (type == Type::Char) {
            d = static_cast<double>(c);
        }

        type = Type::Double;
        recordChange(Type::Double);
    }

    void toInt() {
        if (type == Type::Int) return;

        if (type == Type::Double) {
            i = static_cast<int>(d); // Дробная часть отбрасывается
        } else if (type == Type::Char) {
            i = static_cast<int>(c); // ASCII-код символа
        }

        type = Type::Int;
        recordChange(Type::Int);
    }

    void toChar() {
        if (type == Type::Char) return;

        if (type == Type::Double) {
            int temp = static_cast<int>(d);
            c = static_cast<char>(temp);
        } else if (type == Type::Int) {
            c = static_cast<char>(i);
        }

        type = Type::Char;
        recordChange(Type::Char);
    }

    // Методы работы с историей и статистикой
    static size_t getChangeCount() {
        return totalChanges;
    }

    void printHistory() const {
        for (size_t idx = 0; idx < historySize; ++idx) {
            std::cout << typeToString(history[idx]);
            if (idx + 1 < historySize) {
                std::cout << ", ";
            }
        }
        std::cout << std::endl;
    }
};

int main() {
    std::cout << "=== Создание ===" << std::endl;
    Value v1(42);
    Value v2(3.14);
    Value v3('A');

    v1.print(); // int: 42
    v2.print(); // double: 3.14
    v3.print(); // char: A

    std::cout << "\n=== Преобразования ===" << std::endl;
    v1.toDouble();
    v1.print(); // double: 42

    v2.toInt();
    v2.print(); // int: 3

    v3.toInt();
    v3.print(); // int: 65

    std::cout << "\n=== История v1 ===" << std::endl;
    v1.printHistory(); // Int, Double

    std::cout << "\n=== Общий счётчик изменений ===" << std::endl;
    std::cout << "Total changes: " << Value::getChangeCount() << std::endl; // 3

    std::cout << "\n=== Размер Value ===" << std::endl;
    std::cout << "sizeof(Value) = " << sizeof(Value) << " байт" << std::endl;

    return 0;
}
