#ifndef PERSONNAGE_HPP
#define PERSONNAGE_HPP

#include<string>
#include<cmath>
#include<memory>
#include "./Jauge.hpp"
#include "./Objet.hpp"
#include "./aleatoire.hpp"
#include "./Inventaire.hpp"

class Entity {
    public:
        Entity(const std::string& _nom, int _maxHealth, int _atk);
        virtual ~Entity() = default;
        bool is_alive() const;
        virtual void take_damage(int amount) = 0;
        virtual int attack() const = 0;
    private:
        std::string nom;
    protected:
        Jauge vie;
        int atk;
        bool alive = true;
};

class Heros : public Entity {
    public:
        Heros(const std::string& _nom, int _maxHealth, int _atk);
        void ramasser(std::unique_ptr<Objet> objet);
        std::string utiliser(std::size_t i);
        void soigner(int quantite);
        bool est_plein() const;
        bool est_vide() const;


        void equiperArme(int amount);
        void equiperArmure(int amount);
        //
        int BonusAtk() const;
        int BonusArmor() const;
        const Inventaire<std::unique_ptr<Objet>, 5>& inventaire() const;
    private:
        Inventaire<std::unique_ptr<Objet>, 5> sac;
        int atkBonus;
        int armorBonus;
};

class Paladin : public Heros {
    public:
        Paladin(int _armor);
        void take_damage(int amount) override;
        int attack() const override;
    private:
        int armor;
        int atk_subis;
};

class Magicien : public Heros {
    public:
        Magicien();
        void take_damage(int amount) override;
        int attack() const override;
    private:
        Jauge mana;
};

class Archer : public Heros {
    public:
        Archer(float _esquive, float _crit);
        void take_damage(int amount) override;
        int attack() const override;
    private:
        float esquive;
        float crit;
};

class Valkyrie : public Heros {
    public:
        Valkyrie(int _armor, float _crit);
        void take_damage(int amount) override;
        int attack() const override;
    private:
        int armor;
        float crit;
};

bool passif(int probabilite);

#endif