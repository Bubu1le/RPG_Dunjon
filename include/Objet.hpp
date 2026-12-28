#ifndef OBJET_HPP
#define OBJET_HPP

#include<string>

class Heros;

class Objet {
    private:
    public:
        virtual ~Objet() = default;
        virtual std::string nom() const = 0;
        virtual void utiliser(Heros& heroe) const = 0;
};

class HealPotion : public Objet {
    public:
        std::string nom() const;
        void utiliser(Heros& heroe) const override;
};

#endif