#ifndef OBJET_HPP
#define OBJET_HPP

#include<string>

class Heros;

class Objet {
    public:
        virtual ~Objet() = default;
        virtual std::string nom() const = 0;
        virtual void utiliser(Heros& heroe) const = 0;
};

class HealPotion : public Objet {
    public:
        explicit HealPotion(int _soin);
        std::string nom() const override;
        void utiliser(Heros& heroe) const override;
    private:
        int soin;
};

class Armor : public Objet {
    public:
        explicit Armor(int _armor);
        std::string nom() const override;
        void utiliser(Heros& heroe) const override;
    private:
        int armor;
};

class Weapon : public Objet {
    public:
        explicit Weapon(int _atk);
        std::string nom() const override;
        void utiliser(Heros& heroe) const override;
    private:
        int atk;
};

#endif