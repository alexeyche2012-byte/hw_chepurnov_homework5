#include <iostream>
#include <string>

class Player {
private:
    std::string name;
    unsigned level;

    static inline unsigned createdCount{0};
    static inline unsigned aliveCount{0};
    static inline const unsigned maxLevel{100};

public:
    Player(std::string name, unsigned level) : name(std::move(name)) {
        if (level > maxLevel) {
            this->level = 1;
        } else {
            this->level = level;
        }
        ++createdCount;
        ++aliveCount;
    }

    ~Player() {
        --aliveCount;
    }

    Player(const Player& other) : name(other.name), level(other.level) {
        ++aliveCount;
    }

    Player& operator=(const Player& other) {
        if (this == &other) {
            return *this; // Защита от самоприсваивания
        }
        name = other.name;
        level = other.level;
        //количество объектов в памяти осталось прежним.
        return *this;
    }

    static unsigned getCreatedCount() {
        return createdCount;
    }

    static unsigned getAliveCount() {
        return aliveCount;
    }

    static unsigned getMaxLevel() {
        return maxLevel;
    }

    void print() const {
        std::cout << name << ", level " << level << std::endl;
    }
};

int main() {
    std::cout << "До создания игроков:" << std::endl;
    std::cout << "Created: " << Player::getCreatedCount() << std::endl; // 0
    std::cout << "Alive: " << Player::getAliveCount() << std::endl;     // 0
    std::cout << "Max level: " << Player::getMaxLevel() << std::endl;   // 100

    {
        Player p1("Alice", 50);
        Player p2("Bob", 200); // уровень больше максимума станет 1
        Player p3("Charlie", 30);

        std::cout << "\nПосле создания трёх игроков:" << std::endl;
        std::cout << "Created: " << Player::getCreatedCount() << std::endl; // 3
        std::cout << "Alive: " << Player::getAliveCount() << std::endl;     // 3
        p1.print(); // Alice, level 50
        p2.print(); // Bob, level 1
        p3.print(); // Charlie, level 30

        Player p4 = p1; // конструктор копирования
        std::cout << "\nПосле копирования p1 в p4:" << std::endl;
        std::cout << "Created: " << Player::getCreatedCount() << std::endl; // 3
        std::cout << "Alive: " << Player::getAliveCount() << std::endl;     // 4
        p4.print(); // Alice, level 50

        Player p5("Dave", 10);
        p5 = p2; // оператор присваивания
        std::cout << "\nПосле присваивания p2 в p5:" << std::endl;
        std::cout << "Created: " << Player::getCreatedCount() << std::endl; // 5
        std::cout << "Alive: " << Player::getAliveCount() << std::endl;     // 5
        p5.print(); // Bob, level 1
    } // здесь p1..p5 разрушаются

    std::cout << "\nПосле выхода из блока:" << std::endl;
    std::cout << "Created: " << Player::getCreatedCount() << std::endl; // 5
    std::cout << "Alive: " << Player::getAliveCount() << std::endl;     // 0

    return 0;
}
