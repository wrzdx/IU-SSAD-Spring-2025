#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// Forward declarations
class Game;
class PlayingStyle;
class Figure;
class Team;
class FigureFactory;

using FPtr = unique_ptr<Figure>;
using vFPtr = vector<FPtr>;
using vvFPtr = vector<vFPtr>;

/**
 * STATE PATTERN (Behavioral)
 * PlayingStyle defines different states for figures, allowing them to change their behavior dynamically
 */
class PlayingStyle {
public:
    virtual ~PlayingStyle() = default;
    virtual string getStyle() const = 0;
    virtual unique_ptr<PlayingStyle> changeStyle() const = 0;
    virtual int getStep() const = 0;
};

class NormalStyle;
class AttackingStyle;

class NormalStyle : public PlayingStyle {
public:
    string getStyle() const override { return "NORMAL"; }

    unique_ptr<PlayingStyle> changeStyle() const override;
    int getStep() const override { return 1; }
};

class AttackingStyle : public PlayingStyle {
public:
    string getStyle() const override { return "ATTACKING"; }
    unique_ptr<PlayingStyle> changeStyle() const override {
        return make_unique<NormalStyle>();
    }
    int getStep() const override { return 2; }
};

unique_ptr<PlayingStyle> NormalStyle::changeStyle() const {
    return make_unique<AttackingStyle>();
}

/**
 * FACTORY METHOD PATTERN (Creational)
 * FigureFactory defines an interface for creating figures, allowing subclasses
 * to decide which classes to instantiate. This pattern is especially useful
 * when the game needs to support different types of figures in the future.
 */
class FigureFactory {
public:
    virtual ~FigureFactory() = default;
    virtual unique_ptr<Figure> createFigure(int x, int y, shared_ptr<Team> team) = 0;
    virtual unique_ptr<Figure> createClone(int x, int y, shared_ptr<Team> team) = 0;
};

class RegularFigureFactory : public FigureFactory {
public:
    unique_ptr<Figure> createFigure(int x, int y, shared_ptr<Team> team) override;
    unique_ptr<Figure> createClone(int x, int y, shared_ptr<Team> team) override;
};

class Team {
    string name;
    int score = 0;
    vvFPtr *board;
    vector<vector<int>> *coins;
    shared_ptr<FigureFactory> factory;

    Figure *figure = nullptr;
    Figure *clone = nullptr;

public:
    Team(string name, vvFPtr *board, vector<vector<int>> *coins, shared_ptr<FigureFactory> factory) :
        name(std::move(name)), board(board), coins(coins), factory(factory) {}

    string getName() const { return name; }
    int getScore() const { return score; }
    void incrementScore(const int value) { score += value; }

    Figure *getFigure() const { return figure; }
    Figure *getClone() const { return clone; }
    vvFPtr *getBoard() const { return board; }
    vector<vector<int>> *getCoins() const { return coins; }
    shared_ptr<FigureFactory> getFactory() const { return factory; }

    void setFigure(Figure *newFigure) { figure = newFigure; }
    void setClone(Figure *newClone) { clone = newClone; }

    bool hasClone() const { return clone != nullptr; }
    void createFigure(int x, int y, shared_ptr<Team> self);
};

class Figure {
    unique_ptr<PlayingStyle> style = make_unique<NormalStyle>();
    shared_ptr<Team> team;
    int x;
    int y;
    bool canClone = true;
    bool is_clone = false;

    friend class RegularFigureFactory; // Allow factory to access private members

public:
    Figure(const int x, const int y, const shared_ptr<Team> &team) :
        team(team), x(x), y(y) {}
    
    Figure(Figure &&other) noexcept :
        style(std::move(other.style)), team(std::move(other.team)), x(other.x),
        y(other.y), canClone(other.canClone), is_clone(other.is_clone) {}

    Figure &operator=(Figure &&other) noexcept {
        if (this != &other) {
            x = other.x;
            y = other.y;
            canClone = other.canClone;
            is_clone = other.is_clone;
            style = std::move(other.style);
            team = std::move(other.team);
        }
        return *this;
    }

    void ChangeStyle() {
        style = style->changeStyle();
        cout << getName() << " CHANGED STYLE TO " << style->getStyle() << endl;
    }
    
    string getStyle() const { return style->getStyle(); }
    Team *getTeam() const { return team.get(); }
    bool isClone() const { return is_clone; }
    
    void Move(const int dirX, const int dirY) {
        auto &board = *team->getBoard();
        auto &coins = *team->getCoins();
        const int newX = x + dirX * style->getStep();
        const int newY = y + dirY * style->getStep();

        if (newX < 1 || newX >= board.size() || newY < 1 ||
            newY >= board.size()) {
            cout << "INVALID ACTION\n";
            return;
        }

        if (board[newX][newY] == nullptr) {
            board[newX][newY] = std::move(board[x][y]);
            x = newX;
            y = newY;
            cout << getName() << " MOVED TO " << newX << " " << newY;
            if (coins[newX][newY] > 0) {
                cout << " AND COLLECTED " << coins[newX][newY];
                team->incrementScore(coins[newX][newY]);
                coins[newX][newY] = 0;
            }
            cout << endl;
        } else if (board[newX][newY]->getTeam() != getTeam()) {
            string oldName = board[newX][newY]->getName();
            board[newX][newY] = std::move(board[x][y]);
            x = newX;
            y = newY;
            cout << getName() << " MOVED TO " << newX << " " << newY
                 << " AND KILLED " << oldName;
            if (coins[newX][newY] > 0) {
                cout << " AND COLLECTED " << coins[newX][newY];
                team->incrementScore(coins[newX][newY]);
                coins[newX][newY] = 0;
            }
            cout << endl;
        } else {
            cout << "INVALID ACTION\n";
        }
    }

    void clone() {
        auto &board = *team->getBoard();
        auto &coins = *team->getCoins();
        if (canClone) {
            if (x != y && y < board.size() && x < board.size() && 
                board[y][x] == nullptr && coins[y][x] == 0) {
                
                // Use factory to create clone
                board[y][x] = team->getFactory()->createClone(y, x, team);
                canClone = false;
                team->setClone(board[y][x].get());
                cout << getName() << " CLONED TO " << y << " " << x << endl;
                return;
            }
        }
        cout << "INVALID ACTION\n";
    }
    
    int getX() const { return x; }
    int getY() const { return y; }
    
    void markAsClone() {
        is_clone = true;
        canClone = false;
    }
    
    string getName() const {
        string name = getTeam()->getName();
        if (is_clone) {
            name += "CLONE";
        }
        return name;
    }
};

// Implementation of RegularFigureFactory methods
unique_ptr<Figure> RegularFigureFactory::createFigure(int x, int y, shared_ptr<Team> team) {
    return make_unique<Figure>(x, y, team);
}

unique_ptr<Figure> RegularFigureFactory::createClone(int x, int y, shared_ptr<Team> team) {
    auto clone = make_unique<Figure>(x, y, team);
    clone->markAsClone();
    return clone;
}

void Team::createFigure(int x, int y, shared_ptr<Team> self) {
    (*board)[x][y] = factory->createFigure(x, y, self);
    setFigure((*board)[x][y].get());
}

/**
 * FACADE PATTERN (Structural)
 * Game class serves as a facade, providing a simplified interface to the complex
 * subsystem consisting of board, teams, figures, etc. This pattern is particularly
 * useful as the game system grows more complex with more teams, figures and rules.
 */
class Game {
private:
    vector<vector<int>> coins;
    vector<shared_ptr<Team>> teams;
    vvFPtr board;
    int size;
    static shared_ptr<Game> instance; // Singleton aspect for additional pattern reference

    // Initialize the game board
    Game(const int n) : size(n) {
        coins.resize(n + 1, vector<int>(n + 1, 0));
        board.resize(n + 1);
        for (int i = 0; i <= n; ++i) {
            board[i].resize(n + 1);
        }
    }

    // Read and set coins on the board
    void setCoins() {
        int m;
        cin >> m;
        for (int i = 0; i < m; i++) {
            int x, y, v;
            cin >> x >> y >> v;
            coins[x][y] = v;
        }
    }

    // Execute game actions from input
    void play() const {
        int p;
        cin >> p;

        for (size_t i = 0; i < p; i++) {
            string figure;
            cin >> figure;
            string action;
            cin >> action;
            const size_t teamIndex = i % teams.size();
            Figure *requiredFigure = nullptr;

            // Determine which figure to use based on input
            if (figure == teams[teamIndex]->getName()) {
                requiredFigure = teams[teamIndex]->getFigure();
            } else if (figure == teams[teamIndex]->getName() + "CLONE") {
                requiredFigure = teams[teamIndex]->getClone();
            }

            if (requiredFigure == nullptr) {
                cout << "INVALID ACTION\n";
                continue;
            }
            
            // Execute the action
            if (action == "UP") {
                requiredFigure->Move(-1, 0);
            } else if (action == "DOWN") {
                requiredFigure->Move(1, 0);
            } else if (action == "LEFT") {
                requiredFigure->Move(0, -1);
            } else if (action == "RIGHT") {
                requiredFigure->Move(0, 1);
            } else if (action == "COPY") {
                requiredFigure->clone();
            } else if (action == "STYLE") {
                requiredFigure->ChangeStyle();
            } else {
                cout << "INVALID ACTION\n";
            }
        }
    }

    // Determine winner or if there's a tie
    Team *compareTeams() {
        if (teams.size() < 2) return nullptr;
        
        int maxScore = teams[0]->getScore();
        Team *leader = teams[0].get();
        bool tie = false;
        
        for (size_t i = 1; i < teams.size(); i++) {
            if (teams[i]->getScore() > maxScore) {
                maxScore = teams[i]->getScore();
                leader = teams[i].get();
                tie = false;
            } else if (teams[i]->getScore() == maxScore) {
                tie = true;
            }
        }
        
        return tie ? nullptr : leader;
    }

    // Output final game result
    void end() {
        Team *winner = compareTeams();
        if (winner == nullptr) {
            cout << "TIE. ";
        } else {
            cout << winner->getName() << " TEAM WINS. ";
        }
        cout << "SCORE";
        for (const auto &team: teams) {
            cout << " " << team->getScore();
        }
        cout << endl;
    }

public:
    // Get the game instance (part of singleton pattern)
    static shared_ptr<Game> getInstance(int n) {
        if (!instance) {
            instance = shared_ptr<Game>(new Game(n));
        }
        return instance;
    }
    
    // Add a new team to the game
    void addTeam(const string& name, int x, int y) {
        auto factory = make_shared<RegularFigureFactory>();
        auto team = make_shared<Team>(name, &board, &coins, factory);
        team->createFigure(x, y, team);
        teams.push_back(team);
    }
    
    // Simple facade method to start the game
    static void start() {
        int n;
        cin >> n;
        auto game = getInstance(n);
        
        // Read initial positions of figures
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        
        // Add default green and red teams
        game->addTeam("GREEN", x1, y1);
        game->addTeam("RED", x2, y2);
        
        game->run();
    }

    // Main game loop
    void run() {
        setCoins();
        play();
        end();
    }
};

// Initialize static instance
shared_ptr<Game> Game::instance = nullptr;

// Main function - simplified interface to the game (part of Facade pattern)
int main() {
    Game::start();
    return 0;
}