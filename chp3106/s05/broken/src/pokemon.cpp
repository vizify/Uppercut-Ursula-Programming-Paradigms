#include "pokemon.hpp"

using std::ostream;


Pokemon::Pokemon(const string& name, int level): name(name), level(level), currentMove(0), asleep(false), defaultFlag(false), incompStrat(false), wrongStrat(false), hp(Stat(true)), atk(Stat(false)), def(Stat(false)){
    Pokemon::count++;
}

Pokemon::~Pokemon() {
    Pokemon::count--;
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
        // std::cout << "    Round " << roundCounter + 1 << "\n     -- ";
        // std::cout << this->name << ".";
        this->attack(other);
        // std::cout << " => " << other << ", " << *this << "\n";
        if (other.isKO() || this->isKO()) {
            // std::cout << "    End of the fight\n";
            break;
        }
        // std::cout << "     -- " << other.name << ".";
        other.attack(*this);
        // std::cout << " => " << *this << ", " << other << "\n";
        roundCounter++;
    }
    return !this->isKO();
}

void Pokemon::readStrategy(istream& input) {
    int moveIndex;
    for (int i = 0; i < 3; i++) {    
        if(!(input >> moveIndex)){
            if(i == 0){
                input.clear();
                for(int j = 0; j < 3; j++){
                    this->strategy.push_back(j);
                    //cout << strategy[j] << endl;
                }
                if(this->defaultFlag){
                    throw string("WARNING : no level nor strategy given for ") + this->name + " in input file, using level=1 and 0 1 2 as default strategy";
                }
                throw string("WARNING : no strategy given for ") + this->name + " in input file, using 0 1 2 as default strategy";
            }else if(this->strategy.size() < 3){
                input.clear();
                string error;
                if(input >> error){
                    if (error != "\n"){
                        this->wrongStrat = true;
                        throw error;
                    }
                }
                this->incompStrat = true;
                string strat;
                for(int j = 0; j < int (this->strategy.size()); j++){
                    strat += to_string(this->strategy[j]);
                    if (j != (int (this->strategy.size()) - 1)){
                        strat += " ";
                    }
                }
                throw strat;
            }
        }
        else{
            this->strategy.push_back(moveIndex);
            if(i == 2 && input.peek() != '\n' && input>>moveIndex){
                vector<int> temp;
                temp.push_back(moveIndex);
                //cout << "extra strat : " << temp[0] << endl;
                int j = 0;
                while(input>>moveIndex){
                    temp.push_back(moveIndex);
                    //cout << "next input: " << input.peek() << endl;
                    j++;
                    //cout << "extra strat : " << temp[j] << endl;
                }
                if(input.fail()){
                    input.clear();
                }
                //cout << "next input: " << input.peek() << endl;
                string tempStr = "WARNING : ignoring additional strategy inputs for " + this->name + " (";
                for(int k = 0; k <= j; k++){
                    tempStr += to_string(temp[k]);
                    if(k != j){
                        tempStr += " ";
                    }
                }
                tempStr += ")";
                throw tempStr;
            } 
        }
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

int Pokemon::count = 0;

void Pokemon::infos()
{
    std::cout << "Number of Pokemons in the area : " + std::to_string(Pokemon::count) + "\n";
}

Pokemon::Pokemon(const Pokemon &other)
{
    (void)other;
    std::cout << "Cloning Pokemon is forbidden in this world !!!" << std::endl;
}
