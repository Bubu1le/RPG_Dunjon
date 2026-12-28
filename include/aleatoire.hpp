#ifndef ALEATOIRE_HPP
#define ALEATOIRE_HPP

#include<random>

class Random {
    public:
        inline static std::mt19937 generateur{std::random_device{}()};
        static int entier(int min, int max) {
            std::uniform_int_distribution<int> distribution(min, max);
            return distribution(generateur);
        }

        static float reel(float min, float max) {
            std::uniform_real_distribution<float> distribution(min, max);
            return distribution(generateur);
        }
};

#endif