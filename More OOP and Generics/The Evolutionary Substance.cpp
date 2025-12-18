#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// After 11th day, Animals die
constexpr int LIMIT_OF_DAY = 10;

/**
 * Rounds up division of two integers.
 * @param a Numerator
 * @param b Denominator
 * @return Result of division with ceiling
 */
int divideCeil(int a, int b) { return (a + b - 1) / b; }

class Animal {
    const string name{};
    int daysLived{};

public:
    Animal() = default;
    Animal(const string name, int daysLived) :
        name(name), daysLived(daysLived) {}

    Animal(Animal &other) : name(other.name), daysLived(other.daysLived) {}
    /**
     * Virtual destructor to ensure proper cleanup in inheritance hierarchy.
     */
    virtual ~Animal() = default;
    int getDaysLived() { return daysLived; }
    string getName() { return name; }
    void sayName() {
        cout << "My name is " << name << ", days lived: " << daysLived << endl;
    }

    /**
     * Pure virtual method for attacking another animal.
     * @param other Reference to the target animal
     */
    virtual void attack(Animal &other) = 0;
    void setDaysLived(int newValue) { daysLived = newValue; }
};

/**
 * Compares two Animal pointers for sorting.
 * @param a First animal pointer
 * @param b Second animal pointer
 * @return True if a should come before b based on daysLived and name
 */
bool compareAnimals(Animal *a, Animal *b) {
    if (a->getDaysLived() != b->getDaysLived()) {
        return a->getDaysLived() < b->getDaysLived();
    }
    return a->getName() < b->getName();
}

class Fish : virtual public Animal {
public:
    Fish(const string name, int daysLived) : Animal(name, daysLived) {}
    void attack(Animal &other) override { cout << "Fish is attacking" << endl; }
};

class Bird : virtual public Animal {
public:
    Bird(const string name, int daysLived) : Animal(name, daysLived) {}
    void attack(Animal &other) override { cout << "Bird is attacking" << endl; }
};

class Mouse : virtual public Animal {
public:
    Mouse(const string name, int daysLived) : Animal(name, daysLived) {}
    void attack(Animal &other) override {
        cout << "Mouse is attacking" << endl;
    }
};

class BetterFish : public Fish {
public:
    BetterFish(string name, int daysLived) :
        Animal(name, daysLived), Fish(name, daysLived) {}
    BetterFish(Fish &fish) :
        BetterFish(fish.getName(), divideCeil(fish.getDaysLived(), 2)) {}
    void attack(Animal &other) override {
        cout << "BetterFish is attacking" << endl;
    }
};

class BetterBird : public Bird {
public:
    BetterBird(string name, int daysLived) :
        Animal(name, daysLived), Bird(name, daysLived) {}
    BetterBird(Bird &bird) :
        BetterBird(bird.getName(), divideCeil(bird.getDaysLived(), 2)) {}
    void attack(Animal &other) override {
        cout << "BetterBird is attacking" << endl;
    }
};

class BetterMouse : public Mouse {
public:
    BetterMouse(string name, int daysLived) :
        Animal(name, daysLived), Mouse(name, daysLived) {}
    BetterMouse(Mouse &mouse) :
        BetterMouse(mouse.getName(), divideCeil(mouse.getDaysLived(), 2)) {}
    void attack(Animal &other) override {
        cout << "BetterMouse is attacking" << endl;
    }
};

class Monster : public BetterBird, public BetterMouse, public BetterFish {
public:
    Monster(string name) :
        Animal(name, 1), BetterBird(name, 1), BetterMouse(name, 1),
        BetterFish(name, 1) {}
    Monster(Animal &animal) : Monster(animal.getName()) {}
    void attack(Animal &other) override {
        cout << "Monster is attacking" << endl;
    }
};


/**
 * Template class representing a cage container for animals.
 * @tparam T Type of animal stored in the cage
 */
template<typename T>
class Cage {
    vector<T *> container; // Vector to store pointers to animals

public:
    Cage() = default;

    /**
     * Inserts an animal into the cage and sorts the container.
     * @param element Pointer to the animal to insert
     */
    void insert(T *element) {
        container.push_back(element);
        sort(container.begin(), container.end(), compareAnimals);
    }

    /**
     * Removes an animal at the specified index and frees its memory.
     * @param index Position of the animal to remove
     * @throws out_of_range If index is invalid
     */
    void remove(int index) {
        if (index < 0 || static_cast<size_t>(index) >= container.size()) {
            throw out_of_range("Index out of range");
        }
        delete container[index];
        container.erase(container.begin() + index);
    }

    /**
     * Retrieves an animal at the specified index.
     * @param index Position of the animal to get
     * @return Pointer to the animal or nullptr if index is invalid
     */
    T *get(int index) {
        if (index < 0 || static_cast<size_t>(index) >= container.size()) {
            return nullptr;
        }
        return container[index];
    }

    /**
     * Updates days lived for all animals and removes those exceeding LIMIT_OF_DAY.
     */
    void update() {
        for (auto it = container.begin(); it != container.end();) {
            T *element = *it;
            element->setDaysLived(element->getDaysLived() + 1);
            if (element->getDaysLived() > LIMIT_OF_DAY) {
                cout << element->getName() << " has died of old days" << endl;
                delete element;
                it = container.erase(it);
            } else {
                ++it;
            }
        }
        sort(container.begin(), container.end(), compareAnimals);
    }

    /**
     * Removes all animals and frees their memory.
     */
    void removeAll() {
        for (auto *element: container) {
            delete element;
        }
        container.clear();
    }

    /**
     * Destructor to free memory of all stored animals.
     */
    ~Cage() {
        for (auto *element: container) {
            delete element;
        }
    }
};

/**
 * Specialization to prevent Cage from holding Fish.
 */
template<>
class Cage<Fish> {
public:
    Cage() = delete;
};

/**
 * Template class representing an aquarium container for animals.
 * @tparam T Type of animal stored in the aquarium
 */
template<typename T>
class Aquarium {
    vector<T *> container; // Vector to store pointers to animals

public:
    Aquarium() = default;

    /**
     * Inserts an animal into the aquarium and sorts the container.
     * @param element Pointer to the animal to insert
     */
    void insert(T *element) {
        container.push_back(element);
        sort(container.begin(), container.end(), compareAnimals);
    }

    /**
     * Removes an animal at the specified index and frees its memory.
     * @param index Position of the animal to remove
     * @throws out_of_range If index is invalid
     */
    void remove(int index) {
        if (index < 0 || static_cast<size_t>(index) >= container.size()) {
            throw out_of_range("Index out of range");
        }
        delete container[index];
        container.erase(container.begin() + index);
    }

    /**
     * Retrieves an animal at the specified index.
     * @param index Position of the animal to get
     * @return Pointer to the animal or nullptr if index is invalid
     */
    T *get(int index) {
        if (index < 0 || static_cast<size_t>(index) >= container.size()) {
            return nullptr;
        }
        return container[index];
    }

    /**
     * Updates days lived for all animals and removes those exceeding LIMIT_OF_DAY.
     */
    void update() {
        for (auto it = container.begin(); it != container.end();) {
            T *element = *it;
            element->setDaysLived(element->getDaysLived() + 1);
            if (element->getDaysLived() > LIMIT_OF_DAY) {
                cout << element->getName() << " has died of old days" << endl;
                delete element;
                it = container.erase(it);
            } else {
                ++it;
            }
        }
        sort(container.begin(), container.end(), compareAnimals);
    }

    /**
     * Removes all animals and frees their memory.
     */
    void removeAll() {
        for (auto *element: container) {
            delete element;
        }
        container.clear();
    }

    /**
     * Destructor to free memory of all stored animals.
     */
    ~Aquarium() {
        for (auto *element: container) {
            delete element;
        }
    }
};

/**
 * Specialization to prevent Aquarium from holding Bird.
 */
template<>
class Aquarium<Bird> {
public:
    Aquarium() = delete;
};

/**
 * Template class representing a freedom container for animals.
 * @tparam T Type of animal stored in freedom
 */
template<typename T>
class Freedom {
    vector<T *> container; // Vector to store pointers to animals

public:
    Freedom() = default;

    /**
     * Inserts an animal into freedom and sorts the container.
     * @param element Pointer to the animal to insert
     */
    void insert(T *element) {
        container.push_back(element);
        sort(container.begin(), container.end(), compareAnimals);
    }

    /**
     * Removes an animal at the specified index and frees its memory.
     * @param index Position of the animal to remove
     * @throws out_of_range If index is invalid
     */
    void remove(int index) {
        if (index < 0 || static_cast<size_t>(index) >= container.size()) {
            throw out_of_range("Index out of range");
        }
        delete container[index];
        container.erase(container.begin() + index);
    }

    /**
     * Retrieves an animal at the specified index.
     * @param index Position of the animal to get
     * @return Pointer to the animal or nullptr if index is invalid
     */
    T *get(int index) {
        if (index < 0 || static_cast<size_t>(index) >= container.size()) {
            return nullptr;
        }
        return container[index];
    }

    /**
     * Updates days lived for all animals and removes those exceeding LIMIT_OF_DAY or Monsters.
     */
    void update() {
        for (auto it = container.begin(); it != container.end();) {
            T *element = *it;
            element->setDaysLived(element->getDaysLived() + 1);
            if (element->getDaysLived() > LIMIT_OF_DAY ||
                typeid(*element) == typeid(Monster)) {
                cout << element->getName() << " has died of old days" << endl;
                delete element;
                it = container.erase(it);
            } else {
                ++it;
            }
        }
        sort(container.begin(), container.end(), compareAnimals);
    }

    /**
     * Removes all animals and frees their memory.
     */
    void removeAll() {
        for (auto *element: container) {
            delete element;
        }
        container.clear();
    }

    /**
     * Destructor to free memory of all stored animals.
     */
    ~Freedom() {
        for (auto *element: container) {
            delete element;
        }
    }
};


class Life {
    Cage<Bird> cageBirds{};
    Cage<BetterBird> cageBetterBirds{};
    Cage<Mouse> cageMice{};
    Cage<BetterMouse> cageBetterMice{};
    Aquarium<Fish> aquariumFishes{};
    Aquarium<BetterFish> aquariumBetterFishes{};
    Aquarium<Mouse> aquariumMice{};
    Aquarium<BetterMouse> aquariumBetterMice{};
    Freedom<Animal> freeAnimals{};

    /**
     * Creates an animal instance based on the given type.
     * @param name Name of the animal
     * @param type Type code of the animal (F, B, M, BF, BB, BM)
     * @param daysLived Initial days lived
     * @return Pointer to the created animal or nullptr if type is unknown
     */
    static Animal* create_animal(string name, const string& type, const int daysLived) {
        if (type == "F") {
            return new Fish(move(name), daysLived);
        }
        if (type == "B") {
            return new Bird(move(name), daysLived);
        }
        if (type == "M") {
            return new Mouse(move(name), daysLived);
        }
        if (type == "BF") {
            return new BetterFish(move(name), daysLived);
        }
        if (type == "BB") {
            return new BetterBird(move(name), daysLived);
        }
        if (type == "BM") {
            return new BetterMouse(move(name), daysLived);
        }
        return nullptr;
    }

public:
    Life() {}

    /**
     * Executes the CREATE command to add an animal to a container.
     */
    void create_command() {
        string type;
        cin >> type;
        string name;
        cin >> name;
        string in;
        cin >> in;
        string container;
        cin >> container;
        int daysLived;
        cin >> daysLived;

        if (type == "F") {
            auto fish = new Fish(name, daysLived);
            if (container == "Aquarium") {
                aquariumFishes.insert(fish);
            } else if (container == "Freedom") {
                freeAnimals.insert(fish);
            } else {
                delete fish;
                return;
            }
            fish->sayName();
        } else if (type == "B") {
            auto bird = new Bird(name, daysLived);
            if (container == "Cage") {
                cageBirds.insert(bird);
            } else if (container == "Freedom") {
                freeAnimals.insert(bird);
            } else {
                delete bird;
                return;
            }
            bird->sayName();
        } else if (type == "M") {
            auto mouse = new Mouse(name, daysLived);
            if (container == "Aquarium") {
                aquariumMice.insert(mouse);
            } else if (container == "Freedom") {
                freeAnimals.insert(mouse);
            } else if (container == "Cage") {
                cageMice.insert(mouse);
            } else {
                delete mouse;
                return;
            }
            mouse->sayName();
        } else if (type == "BF") {
            auto betterFish = new BetterFish(name, daysLived);
            if (container == "Aquarium") {
                aquariumBetterFishes.insert(betterFish);
            } else if (container == "Freedom") {
                freeAnimals.insert(betterFish);
            } else {
                delete betterFish;
                return;
            }
            betterFish->sayName();
        } else if (type == "BB") {
            auto betterBird = new BetterBird(name, daysLived);
            if (container == "Cage") {
                cageBetterBirds.insert(betterBird);
            } else if (container == "Freedom") {
                freeAnimals.insert(betterBird);
            } else {
                delete betterBird;
                return;
            }
            betterBird->sayName();
        } else if (type == "BM") {
            auto betterMouse = new BetterMouse(name, daysLived);
            if (container == "Cage") {
                cageBetterMice.insert(betterMouse);
            } else if (container == "Freedom") {
                freeAnimals.insert(betterMouse);
            } else if (container == "Aquarium") {
                aquariumBetterMice.insert(betterMouse);
            } else {
                delete betterMouse;
                return;
            }
            betterMouse->sayName();
        } else {
            throw runtime_error("Unknown type");
        }
    }

    /**
     * Executes the APPLY_SUBSTANCE command to transform an animal.
     */
    void apply_substance_command() {
        string container;
        cin >> container;
        string type;
        int pos;
        if (container == "Freedom") {
            cin >> pos;
            cout << "Substance cannot be applied in freedom" << endl;
            return;
        }
        cin >> type;
        cin >> pos;
        if (type == "F") {
            if (container == "Aquarium") {
                auto fish = aquariumFishes.get(pos);
                if (fish == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                aquariumBetterFishes.insert(new BetterFish(*fish));
                aquariumFishes.remove(pos);
            } else {
                cout << "Animal not found" << endl;
            }
        } else if (type == "B") {
            if (container == "Cage") {
                auto bird = cageBirds.get(pos);
                if (bird == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                cageBetterBirds.insert(new BetterBird(*bird));
                cageBirds.remove(pos);
            } else {
                cout << "Animal not found" << endl;
            }
        } else if (type == "M") {
            if (container == "Aquarium") {
                auto mouse = aquariumMice.get(pos);
                if (mouse == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                aquariumBetterMice.insert(new BetterMouse(*mouse));
                aquariumMice.remove(pos);
            } else if (container == "Cage") {
                auto mouse = cageMice.get(pos);
                if (mouse == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                cageBetterMice.insert(new BetterMouse(*mouse));
                cageMice.remove(pos);
            } else {
                cout << "Animal not found" << endl;
            }
        } else if (type == "BF") {
            if (container == "Aquarium") {
                auto betterFish = aquariumBetterFishes.get(pos);
                if (betterFish == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                freeAnimals.insert(new Monster(*betterFish));
                aquariumBetterFishes.removeAll();
            } else {
                cout << "Animal not found" << endl;
            }
        } else if (type == "BB") {
            if (container == "Cage") {
                auto betterBird = cageBetterBirds.get(pos);
                if (betterBird == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                freeAnimals.insert(new Monster(*betterBird));
                cageBetterBirds.removeAll();
            } else {
                cout << "Animal not found" << endl;
            }
        } else if (type == "BM") {
            if (container == "Aquarium") {
                auto betterMouse = aquariumBetterMice.get(pos);
                if (betterMouse == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                freeAnimals.insert(new Monster(*betterMouse));
                aquariumBetterMice.removeAll();
            } else if (container == "Cage") {
                auto betterMouse = cageBetterMice.get(pos);
                if (betterMouse == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                freeAnimals.insert(new Monster(*betterMouse));
                cageBetterMice.removeAll();
            } else {
                cout << "Animal not found" << endl;
            }
        }
    }

    /**
     * Executes the REMOVE_SUBSTANCE command to revert an animal.
     */
    void remove_substance_command() {
        string container;
        cin >> container;
        string type;
        int pos;

        if (container == "Freedom") {
            cin >> pos;
            cout << "Substance cannot be removed in freedom" << endl;
            return;
        }
        cin >> type;
        cin >> pos;
        if (type == "BF") {
            if (container == "Aquarium") {
                auto betterFish = aquariumBetterFishes.get(pos);
                if (betterFish == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                aquariumFishes.insert(new Fish(betterFish->getName(),
                                               betterFish->getDaysLived() * 2));
                aquariumBetterFishes.remove(pos);
            } else {
                cout << "Animal not found" << endl;
            }
        } else if (type == "BB") {
            if (container == "Cage") {
                auto betterBird = cageBetterBirds.get(pos);
                if (betterBird == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                cageBirds.insert(new Bird(betterBird->getName(),
                                          betterBird->getDaysLived() * 2));
                cageBetterBirds.remove(pos);
            } else {
                cout << "Animal not found" << endl;
            }
        } else if (type == "BM") {
            if (container == "Aquarium") {
                auto betterMouse = aquariumBetterMice.get(pos);
                if (betterMouse == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                aquariumMice.insert(new Mouse(betterMouse->getName(),
                                              betterMouse->getDaysLived() * 2));
                aquariumBetterMice.remove(pos);
            } else if (container == "Cage") {
                auto betterMouse = cageBetterMice.get(pos);
                if (betterMouse == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                cageMice.insert(new Mouse(betterMouse->getName(),
                                          betterMouse->getDaysLived() * 2));
                cageBetterMice.remove(pos);
            } else {
                cout << "Animal not found" << endl;
            }
        } else {
            cout << "Invalid substance removal" << endl;
        }
    }

    /**
     * Executes the ATTACK command for animals to attack each other.
     */
    void attack_command() {
        string container;
        cin >> container;

        string type;
        int pos1;
        int pos2;

        if (container == "Freedom") {
            cin >> pos1;
            cin >> pos2;
            cout << "Animals cannot attack in Freedom" << endl;
            return;
        }
        cin >> type;
        cin >> pos1;
        cin >> pos2;
        if (type == "F") {
            if (container == "Aquarium") {
                auto fish1 = aquariumFishes.get(pos1);
                if (fish1 == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                auto fish2 = aquariumFishes.get(pos2);
                if (fish2 == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                fish1->attack(*fish2);
                aquariumFishes.remove(pos2);
            } else {
                cout << "Animal not found" << endl;
            }
        } else if (type == "B") {
            if (container == "Cage") {
                auto bird1 = cageBirds.get(pos1);
                if (bird1 == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                auto bird2 = cageBirds.get(pos2);
                if (bird2 == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                bird1->attack(*bird2);
                cageBirds.remove(pos2);
            } else {
                cout << "Animal not found" << endl;
            }
        } else if (type == "M") {
            if (container == "Aquarium") {
                auto mouse1 = aquariumMice.get(pos1);
                if (mouse1 == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                auto mouse2 = aquariumMice.get(pos2);
                if (mouse2 == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                mouse1->attack(*mouse2);
                aquariumMice.remove(pos2);
            } else if (container == "Cage") {
                auto mouse1 = cageMice.get(pos1);
                if (mouse1 == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                auto mouse2 = cageMice.get(pos2);
                if (mouse2 == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                mouse1->attack(*mouse2);
                cageMice.remove(pos2);
            } else {
                cout << "Animal not found" << endl;
            }
        } else if (type == "BF") {
            if (container == "Aquarium") {
                auto betterFish1 = aquariumBetterFishes.get(pos1);
                if (betterFish1 == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                auto betterFish2 = aquariumBetterFishes.get(pos2);
                if (betterFish2 == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                betterFish1->attack(*betterFish2);
                aquariumBetterFishes.remove(pos2);
            } else {
                cout << "Animal not found" << endl;
            }
        } else if (type == "BB") {
            if (container == "Cage") {
                auto betterBird1 = cageBetterBirds.get(pos1);
                if (betterBird1 == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                auto betterBird2 = cageBetterBirds.get(pos2);
                if (betterBird2 == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                betterBird1->attack(*betterBird2);
                cageBetterBirds.remove(pos2);
            } else {
                cout << "Animal not found" << endl;
            }
        } else if (type == "BM") {
            if (container == "Aquarium") {
                auto betterMouse1 = aquariumBetterMice.get(pos1);
                if (betterMouse1 == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                auto betterMouse2 = aquariumBetterMice.get(pos2);
                if (betterMouse2 == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                betterMouse1->attack(*betterMouse2);
                aquariumBetterMice.remove(pos2);
            } else if (container == "Cage") {
                auto betterMouse1 = cageBetterMice.get(pos1);
                if (betterMouse1 == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                auto betterMouse2 = cageBetterMice.get(pos2);
                if (betterMouse2 == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                betterMouse1->attack(*betterMouse2);
                cageBetterMice.remove(pos2);
            } else {
                cout << "Animal not found" << endl;
            }
        }
    }

    /**
     * Executes the TALK command to make an animal speak.
     */
    void talk_command() {
        string container;
        cin >> container;
        if (container == "Freedom") {
            int pos;
            cin >> pos;
            auto animal = freeAnimals.get(pos);
            if (animal == nullptr) {
                cout << "Animal not found" << endl;
                return;
            }
            animal->sayName();
        } else if (container == "Aquarium") {
            string type;
            cin >> type;
            int pos;
            cin >> pos;
            if (type == "F") {
                auto fish = aquariumFishes.get(pos);
                if (fish == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                fish->sayName();
            } else if (type == "BF") {
                auto betterFish = aquariumBetterFishes.get(pos);
                if (betterFish == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                betterFish->sayName();
            } else if (type == "BM") {
                auto betterMouse = aquariumBetterMice.get(pos);
                if (betterMouse == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                betterMouse->sayName();
            } else if (type == "M") {
                auto mouse = aquariumMice.get(pos);
                if (mouse == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                mouse->sayName();
            } else {
                cout << "Animal not found" << endl;
            }
        } else if (container == "Cage") {
            string type;
            cin >> type;
            int pos;
            cin >> pos;
            if (type == "B") {
                auto bird = cageBirds.get(pos);
                if (bird == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                bird->sayName();
            } else if (type == "BB") {
                auto betterBird = cageBetterBirds.get(pos);
                if (betterBird == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                betterBird->sayName();
            } else if (type == "BM") {
                auto betterMouse = cageBetterMice.get(pos);
                if (betterMouse == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                betterMouse->sayName();
            } else if (type == "M") {
                auto mouse = cageMice.get(pos);
                if (mouse == nullptr) {
                    cout << "Animal not found" << endl;
                    return;
                }
                mouse->sayName();
            } else {
                cout << "Animal not found" << endl;
            }
        } else {
            cout << "Animal not found" << endl;
        }
    }

    /**
     * Executes the PERIOD command to update days lived for all animals.
     */
    void period_command() {
        cageBirds.update();
        cageBetterBirds.update();
        cageMice.update();
        cageBetterMice.update();
        aquariumFishes.update();
        aquariumBetterFishes.update();
        aquariumMice.update();
        aquariumBetterMice.update();
        freeAnimals.update();
    }

    /**
     * Destructor to clean up all containers.
     */
    ~Life() {
        cageBirds.removeAll();
        cageBetterBirds.removeAll();
        cageMice.removeAll();
        cageBetterMice.removeAll();
        aquariumFishes.removeAll();
        aquariumBetterFishes.removeAll();
        aquariumMice.removeAll();
        aquariumBetterMice.removeAll();
        freeAnimals.removeAll();
    }
};



int main() {
    const auto life = new Life(); // Creates a new Life instance
    int c; // amount of commands
    cin >> c;
    while (c--) {
        string command;
        cin >> command;
        if (command == "CREATE") {
            life->create_command();
        } else if (command == "APPLY_SUBSTANCE") {
            life->apply_substance_command();
        } else if (command == "REMOVE_SUBSTANCE") {
            life->remove_substance_command();
        } else if (command == "ATTACK") {
            life->attack_command();
        } else if (command == "TALK") {
            life->talk_command();
        } else if (command == "PERIOD") {
            life->period_command();
        } else {
            throw runtime_error("Incorrect command");
        }
    }
    delete life; // Frees the Life instance
}
