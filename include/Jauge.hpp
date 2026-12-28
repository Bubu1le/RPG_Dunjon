#ifndef JAUGE_HPP
#define JAUGE_HPP

#include<string>
#include<ostream>
#include<algorithm>
#include<stdexcept>

class Jauge {
    public:
        explicit Jauge(int maximum);
        void ajouter(int quantite);
        void retirer(int quantite);
        bool est_vide() const;
        int maximum() const;
        int valeur() const;
        friend std::ostream& operator<<(std::ostream& os, const Jauge& j);
    private:
        int maximum_;
        int valeur_;
};

#endif