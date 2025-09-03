#include <iostream>

using namespace std;


class Weapon {
    private:
        int range;
        int damage;
        string name;

    public:

        // default constructor
        Weapon() {
            cout << "default constructor for weapon is called" << endl;
        }

        Weapon(int range, int damage, string name) {
            cout << "non-default constructor for weapon is called" << endl;
            this->range = range;
            this->damage = damage;
            this->name = name;
        }

        string toString() {
            string output = this->name + "(damage: " + to_string(this->damage) + ", range: " + to_string(this->range) + ")";
            return output;
        }
};




class Soldier {
    private:
        Weapon weapon;
        int health;
        string name;

    public:
        Soldier() {
            cout <<"default constructor for solider"<<endl;
        }

        Soldier(int health, string name, Weapon weapon) {
            cout <<"non-default constructor for soldier"<<endl;
            this->health = health;
            this->name = name;
            this->weapon = weapon;
        }
        void display(){
            cout << "My name is " << this->name << " with weapon " << this->weapon.toString() << " and health "<< this->health <<"\n";
        }
};





int main() {

    Weapon longBow = Weapon(550, 25, "longbow");
    Soldier missileInfantry = Soldier(100, "Jimmy", longBow);
    missileInfantry.display();

}