#ifndef MONSTRES_HPP
#define MONSTRES_HPP

#include "./Personnage.hpp"

class Monstre : public Entity {
    public:
        Monstre(const std::string& _nom, int _maxHealth, int _atk);
};

class Gobelin : public Monstre {
    public:
        Gobelin();
        void take_damage(int amount) override;
        int attack() const override;
    private:
};

class Skeleton : public Monstre {
    public:
        explicit Skeleton(int _armor);
        void take_damage(int amount) override;
        int attack() const override;
    private:
        int armor;
};

class Dragon : public Monstre {
    public:
        Dragon();
        void take_damage(int amount) override;
        int attack() const override;
    private:
        mutable int nb_atk;
};

#endif