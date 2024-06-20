#include "pokemon.hpp"
#define WARN(x) std::cout << "WARNING : " << x << std::endl;
#include <array>

using std::ostream;


std::array<int, 3> default_strategy{0, 1, 2};


Pokemon::Pokemon(const string& name, int level): name(name), level(level), currentMove(0), asleep(false), hp(Stat(true)), atk(Stat(false)), def(Stat(false)) {
    Pokemon::number++;
}

Pokemon::~Pokemon() {
    Pokemon::number--;
}

bool Pokemon::isKO() const {
    return hp.current <= 0;
}

void Pokemon::rest() {
    hp.reset();
    atk.reset();
    def.reset();
    asleep = false;
    currentMove = 0;
}

void Pokemon::restart() {
    atk.reset();
    def.reset();
    asleep = false;
    stunned = false;
    currentMove = 0;
}

void Pokemon::levelUp() {
    ++level;
    ++hp;
    ++atk;
    ++def;
}

bool::Pokemon::attack(Pokemon& other) {
    if (this->isKO() || other.isKO()) {
        return false;
    }
    if (this->asleep) {
        this->asleep = false;
        return false;
    }

    int currentMoveIndex = this->strategy[currentMove];
    this->moves[currentMoveIndex]->execute(*this, other);

    this->currentMove = (this->currentMove + 1) % this->strategy.size();
    return true;
}


bool Pokemon::fightWith(Pokemon& other) {

    int roundCounter = 0;
    while (!this->isKO() && !other.isKO() && roundCounter < 200) {
        this->attack(other);
        if (other.isKO() || this->isKO()) {
            break;
        }
        other.attack(*this);
        roundCounter++;
    }
    return !this->isKO();
}

void Pokemon::readStrategy(std::vector<std::string> tokens, std::string name) {
    int moveIndex;
    size_t i = 0;

    if (tokens.size() < 3 && tokens.size() > 0){
        // tokens to string:
        std::string str;
        for (const auto& token : tokens) {
            str += token + " ";
        }
        str.pop_back();
        throw std::invalid_argument("incomplete strategy for " + name + " (" + str + ")");
    }

    for (; i < 3; i++) {
        try {
            if (i >= tokens.size()) {
                this->strategy.push_back(default_strategy[i]);
                continue;
            }
            moveIndex = std::stoi(tokens[i]);
            if (moveIndex < 0 || moveIndex > 2) {
                throw std::invalid_argument("lol");
            }
        } 
        catch (const std::exception& e) {
            throw std::invalid_argument("wrong strategy input for " + name + " (" + tokens[i] + ")");
        }
        this->strategy.push_back(moveIndex);
    }
    if (tokens.size() > 3) {
        // WARN("ignoring additional strategy inputs for " + name + " (");
        std::cout << "WARNING : ignoring additional strategy inputs for " << name << " (";
        for (size_t j = 3; j < tokens.size(); j++) {
            std::cout << tokens[j];
            if (j < tokens.size() - 1) {
                std::cout << " ";
            }
        }
        std::cout << ")" << std::endl;
    }
}


// overload output operator:
ostream& operator<<(ostream& os, const Pokemon& p) {
    os << p.name << " (hp: " << p.hp.toString() << ", atk: " << p.atk.toString() << ", def: " << p.def.toString() << ", lvl: " << p.level << ")";
    return os;
}


Ronflex::Ronflex(int level): Pokemon("Ronflex", level) {
    this->setup();
}

void Ronflex::setup() {
    this->hp.setBase(60);
    this->atk.setBase(45);
    this->def.setBase(30);

    this->moves.push_back(new Headbutt());
    this->moves.push_back(new Sleep());
    this->moves.push_back(new Snore());
}

Dracofeu::Dracofeu(int level): Pokemon("Dracofeu", level) {
    this->setup();
}

void Dracofeu::setup() {
    this->hp.setBase(50);
    this->atk.setBase(55);
    this->def.setBase(35);

    this->moves.push_back(new Ember());
    this->moves.push_back(new Reinforce());
    this->moves.push_back(new Roar());
}

Florizarre::Florizarre(int level): Pokemon("Florizarre", level) {
    this->setup();
}

void Florizarre::setup() {
    this->hp.setBase(45);
    this->atk.setBase(45);
    this->def.setBase(35);

    this->moves.push_back(new Drain());
    this->moves.push_back(new SleepPowder());
    this->moves.push_back(new Growl());
}

Tortank::Tortank(int level) : Pokemon("Tortank", level) {}

void Tortank::setup()
{
    hp.setBase(45);
    atk.setBase(40);
    def.setBase(35);

    moves.resize(3);
    moves[0] = new WaterCanon();
    moves[1] = new Carapace();
    moves[2] = new Protect();
}

int Pokemon::number = 0;

void Pokemon::infos()
{
    std::cout << "Number of Pokemons in the area : " + std::to_string(Pokemon::number) + "\n";
}

Pokemon::Pokemon(const Pokemon &other)
{
    (void)other;
    std::cout << "Cloning Pokemon is forbidden in this world !!!" << std::endl;
}

